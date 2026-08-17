#include <stdio.h>
#include <stdint.h>
#include "proccessor.h"
#include "preproccessor.h"
#include "dynamic_string.h"

char *make_am_filename(const char *filename)
{
    int len;
    char *result;

    len = strlen(filename);

    if (len < 3)
        return NULL;

    result = malloc(len + 1);

    if (result == NULL)
        return NULL;

    strcpy(result, filename);

    result[len - 2] = 'a';
    result[len - 1] = 'm';

    return result;
}

int main(int argc, char *argv[])
{
    int i;
    int success = EXIT_SUCCESS;
    SymbolTable symbol_table;

    ProgramData pd = program_data_init();

    if (argc < 2)
    {
        printf("no input files \n");
        return EXIT_FAILURE;
    }

    /* pre process macros */
    for (i = 1; i < argc; i++)
    {
        printf("Processing file: %s\n", argv[i]);

        if (macro_process_file(argv[i]) == 0)
        {
            printf("Preprocessor failed for file: %s\n", argv[i]);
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
        char *am_filename;

        am_filename = make_am_filename(argv[i]);

        if (am_filename == NULL)
        {
            success = EXIT_FAILURE;
            continue;
        }

        printf("Processing AM file: %s\n", am_filename);

        if (first_pass(am_filename, &symbol_table, &pd) != 0)
        {
            printf("Processing failed for file: %s\n", am_filename);
            success = EXIT_FAILURE;
        }
        print_prog_data(&pd);
        symbol_table_print(&symbol_table);
        symbol_table_free(&symbol_table);
        free(am_filename);
    }

    return EXIT_SUCCESS;
}