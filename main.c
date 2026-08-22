#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "proccessor.h"
#include "preproccessor.h"
#include "dynamic_string.h"
/* todo:move this funcs to a new c file*/
char *create_file_extension(const char *file_name, const char *ext)
{
    int i;
    int point_index;
    size_t file_name_len;
    size_t ext_len;
    char *new_file_name;

    if (file_name == NULL || ext == NULL)
    {
        return NULL;
    }

    file_name_len = strlen(file_name);
    ext_len = strlen(ext);
    point_index = -1;

    /* find last '.' */
    for (i = 0; i < (int)file_name_len; i++)
    {
        if (file_name[i] == '.')
        {
            point_index = i;
        }
    }

    /* no extension */
    if (point_index == -1)
    {
        point_index = (int)file_name_len;
    }

    new_file_name = malloc((size_t)point_index + ext_len + 2);

    if (new_file_name == NULL)
    {
        return NULL;
    }

    /* copy file name without old extension */
    for (i = 0; i < point_index; i++)
    {
        new_file_name[i] = file_name[i];
    }

    new_file_name[point_index] = '.';

    strcpy(new_file_name + point_index + 1, ext);

    return new_file_name;
}

int create_object_file(char *file_name, ProgramData *program_data)
{
    FILE *fp;
    size_t i;
    size_t j;
    int address;
    uint32_t command;
    unsigned int byte;

    if (file_name == NULL || program_data == NULL)
    {
        return 0;
    }

    fp = fopen(file_name, "w");
    if (fp == NULL)
    {
        return 0;
    }

    fprintf(fp, "%d %d\n", program_data->codeSection.ic - 100, program_data->dataSection.dc);

    address = 100;

    for (i = 0; i < program_data->codeSection.size; i++)
    {
        command = (uint32_t)program_data->codeSection.commands[i];
        fprintf(fp, "%04d ", address);
        byte = command & 0xFF;
        fprintf(fp, "%02X ", byte);

        byte = (command >> 8) & 0xFF;
        fprintf(fp, "%02X ", byte);

        byte = (command >> 16) & 0xFF;
        fprintf(fp, "%02X ", byte);

        byte = (command >> 24) & 0xFF;
        fprintf(fp, "%02X\n", byte);

        address += 4;
    }

    i = 0;
    while (i < program_data->dataSection.size)
    {
        fprintf(fp, "%04d ", address);

        for (j = 0; j < 4 && i < program_data->dataSection.size; j++, i++)
        {
            byte = (unsigned int)program_data->dataSection.commands[i];

            byte = byte & 0xFF;

            fprintf(fp, "%02X", byte);

            if (j < 3 && i + 1 < program_data->dataSection.size)
            {
                fprintf(fp, " ");
            }

            address++;
        }
        fprintf(fp, "\n");
    }

    fclose(fp);

    return 1;
}
int create_extern_file(char *file_name, SymbolTable *symbol_table)
{
    FILE *fp;
    size_t i;
    int has_extern_usage = 0;

    if (file_name == NULL || symbol_table == NULL)
    {
        return 0;
    }

    if (symbol_table->prows == NULL)
    {
        return 1;
    }

    for (i = 0; i < symbol_table->size; i++)
    {
        if ((symbol_table->prows[i].attribute & EXTERN_ATTR) && symbol_table->prows[i].value != 0)
        {
            has_extern_usage = 1;
            break;
        }
    }

    if (!has_extern_usage)
    {
        return 1;
    }

    fp = fopen(file_name, "w");

    if (fp == NULL)
    {
        return 0;
    }

    for (i = 0; i < symbol_table->size; i++)
    {
        if ((symbol_table->prows[i].attribute & EXTERN_ATTR) && symbol_table->prows[i].value != 0)
        {
            fprintf(fp, "%s %04d\n", symbol_table->prows[i].name, symbol_table->prows[i].value);
        }
    }

    fclose(fp);
    return 1;
}
int create_entry_file(char *file_name, SymbolTable *symbol_table)
{
    FILE *fp;
    size_t i;
    int has_entry = 0;

    if (file_name == NULL || symbol_table == NULL)
    {
        return 0;
    }

    /*check for entry symbol*/
    for (i = 0; i < symbol_table->size; i++)
    {
        if (symbol_table->prows[i].attribute & ENTRY_ATTR)
        {
            has_entry = 1;
            break;
        }
    }

    /* don't create an entry file if the file have no enntry */
    if (!has_entry)
    {
        return 1;
    }

    fp = fopen(file_name, "w");
    if (fp == NULL)
    {
        return 0;
    }

    for (i = 0; i < symbol_table->size; i++)
    {
        if (symbol_table->prows[i].attribute & ENTRY_ATTR)
        {
            fprintf(fp, "%s %04d\n", symbol_table->prows[i].name, symbol_table->prows[i].value);
        }
    }
    fclose(fp);
    return 1;
}

int main(int argc, char *argv[])
{
    int i;
    int success = EXIT_SUCCESS;
    SymbolTable symbol_table;
    ProgramData pd = program_data_init();
    MacroTable macro_table = macro_table_init();

    if (argc < 2)
    {
        printf("no input files \n");
        return EXIT_FAILURE;
    }

    /* pre process macros */
    for (i = 1; i < argc; i++)
    {
        printf("processing file: %s\n", argv[i]);

        if (macro_process_file(argv[i], &macro_table) == 0)
        {
            printf("preprocessor failed for file: %s\n", argv[i]);
            macro_table_free(&macro_table);
            success = EXIT_FAILURE;
        }
    }

    if (success == EXIT_FAILURE)
    {
        return EXIT_FAILURE;
    }

    /* process to binary */
    /* process generated .am files */
    symbol_table = symbol_table_init();

    for (i = 1; i < argc; i++)
    {
        char *am_filename = create_file_extension(argv[i], "am");
        char *ext_filename = create_file_extension(argv[i], "ext");
        char *obj_filename = create_file_extension(argv[i], "obj");
        char *ent_filename = create_file_extension(argv[i], "ent");

        if (am_filename == NULL)
        {
            success = EXIT_FAILURE;
            continue;
        }

        printf("Processing AM file: %s\n", am_filename);
        if (first_pass(am_filename, &symbol_table, &pd ,&macro_table) != 0)
        {
            printf("Processing (first pass) failed for file: %s\n", am_filename);
            success = EXIT_FAILURE;
        }

        else if (second_pass(am_filename, &symbol_table, &pd) != 0)
        {
            printf("Processing (second pass) failed for file: %s\n", am_filename);
            success = EXIT_FAILURE;
        }

        create_extern_file(ext_filename, &symbol_table);
        create_object_file(obj_filename, &pd);
        create_entry_file(ent_filename, &symbol_table);

        print_prog_data(&pd);
        symbol_table_print(&symbol_table);
        symbol_table_free(&symbol_table);
        program_data_free(&pd);
        macro_table_free(&macro_table);
        free(am_filename);
        free(obj_filename);
        free(ext_filename);
        free(ent_filename);
    }

    return EXIT_SUCCESS;
}