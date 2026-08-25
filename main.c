#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "proccessor.h"
#include "preproccessor.h"
#include "dynamic_string.h"
#include "file_handeling.h"

int main(int argc, char *argv[])
{
    int i;
    int success = EXIT_SUCCESS;

    char *am_filename;
    char *ext_filename;
    char *ob_filename;
    char *ent_filename;

    SymbolTable symbol_table;
    ProgramData pd;
    MacroTable macro_table;

    if (argc < 2)
    {
        printf("no input files\n");
        return EXIT_FAILURE;
    }
    /*for each .as file - proccess the preproccessor and the proccessor*/
    for (i = 1; i < argc; i++)
    {
        symbol_table = symbol_table_init();
        pd = program_data_init();
        macro_table = macro_table_init();

        printf("processing file: %s\n", argv[i]);

        if (macro_process_file(argv[i], &macro_table) == -1)
        {
            printf("preprocessor failed for file: %s\n", argv[i]);
            success = EXIT_FAILURE;

            macro_table_free(&macro_table);
            symbol_table_free(&symbol_table);
            program_data_free(&pd);

            continue;
        }
        /*you can activate those line to see the macro table val*/
        /*printf("\n macro table for %s: \n", argv[i]);*/
        /*macro_table_print(&macro_table);*/

        am_filename = create_file_extension(argv[i], "am");
        ext_filename = create_file_extension(argv[i], "ext");
        ob_filename = create_file_extension(argv[i], "ob");
        ent_filename = create_file_extension(argv[i], "ent");

        if (am_filename == NULL || ext_filename == NULL || ob_filename == NULL || ent_filename == NULL)
        {

            success = EXIT_FAILURE;
        }
        else if (first_pass(am_filename, &symbol_table, &pd, &macro_table) == -1)
        {
            printf("Processing (first pass) failed for file: %s\n", am_filename);
            success = EXIT_FAILURE;
        }
        else if (second_pass(am_filename, &symbol_table, &pd) == -1)
        {
            printf("Processing (second pass) failed for file: %s\n", am_filename);
            success = EXIT_FAILURE;
        }
        else
        {
            /*you can activate those line to see the symbol table*/
            /* printf("\nFinal symbol table:\n");
             symbol_table_print(&symbol_table);*/

            create_extern_file(ext_filename, &symbol_table);
            create_object_file(ob_filename, &pd);
            create_entry_file(ent_filename, &symbol_table);
            printf("  finished processing successfully\n");
        }

        macro_table_free(&macro_table);
        symbol_table_free(&symbol_table);
        program_data_free(&pd);

        free(am_filename);
        free(ext_filename);
        free(ob_filename);
        free(ent_filename);
        printf("\n");
    }

    return success;
}