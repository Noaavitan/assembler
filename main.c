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
    printf("\n\n");
    append_string(a, "\n2. this is the second part\n");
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

int main(int argc, char *argv[])
{
    int i;
    int success = 1;

    /*symbol_table_example();*/
    /*dyn_str_example();*/

    /* macro_table_example();*/

    if (argc < 2)
    {
        printf("no input files \n");
        return 1;
    }
    for (i = 1; i < argc; i++)
    {
        printf("Processing file: %s\n", argv[i]);

        if (macro_process_file(argv[i]) == 0)
        {
            printf("Preprocessor failed for file: %s\n", argv[i]);
            success = 0;
        }
    }

    if (success == 0)
    {
        return 1;
    }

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

    return 0;
}