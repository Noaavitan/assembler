#include <stdio.h>
#include <stdint.h>
#include "proccessor.h"
#include "preproccessor.h"
#include "dynamic_string.h"

typedef int32_t i32;

void symbol_table_example()
{
    SymbolName symbol = "noa";
    SymbolTable table = symbol_table_init();
    symbol_table_print(&table);

    symbol_table_add_row(&table, symbol, 23, 4);
    symbol_table_print(&table);

    symbol_table_add_row(&table, "ofek", 16, 1);
    symbol_table_add_row(&table, "dudu", 5, 7);

    symbol_table_print(&table);
    symbol_table_free(&table);
    symbol_table_print(&table);
}

void dyn_str_example()
{
    DynString *a;
    a = string_init_fron_char_arr("1. this is the first part");
    print_string(a);
    printf("\n-------------\n\n");
    append_string(a, "\n2. this is the second part\n123");
    print_string(a);
    printf("\n-------------\n\n");
    slice_string(a, 11, -1);
    print_string(a);
    free_string(a);
}

void macro_table_example()
{
    MacroTable table = macro_table_init();
    MacroRow *r;
    macro_table_add_row(&table, "GEN_MAC_2", "jmp START\njne 4, 6\nmov bx, 48");
    macro_table_add_row(&table, "GEN_MAC", "mov 4, 7");
    macro_table_print(&table);

    r = macro_table_get_last_row(&table);
    extend_row_content(r, "\njmp END");
    macro_table_print(&table);
    macro_table_free(&table);
}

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

    DataSection ds;
    CodeSection cs;
    ProgramData pd;

    ds.dc = 0;
    ds.size = 0;
    cs.ic = 100;
    cs.size = 0;
    pd.codeSection = cs;
    pd.dataSection = ds;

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
        symbol_table_print_prog_data(&pd);
        symbol_table_print(&symbol_table);
        free(am_filename);
    }

    return EXIT_SUCCESS;

    /*commandData data[] = {1, 2, 3};
    i32 x = 42;
    SymbolName symbol = "noa";
    DataSection ds;
    CodeSection cs;
    ProgramData pd;

    ds.commands = data;
    ds.ic = 0;

    cs.ic = 0;
    cs.commands = data;
    cs.size = sizeof(data) / sizeof(commandData);

    pd.codeSection = cs;
    pd.dataSection = ds;

    symbol_table_print_prog_data(&pd);

    printf("%d\n", x);
    printf("%s\n", symbol);*/
}