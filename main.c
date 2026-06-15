#include <stdio.h>
#include <stdint.h>
#include "preproccessor.h"

typedef int32_t i32;

Table build_symbol_table(SymbolTableRow *prows)
{
}

int main(void)
{
    SymbolName symbol = "noa";
    Table table = table_init();
    print_table(&table);

    table_add_row(&table, symbol, 23, 4);
    print_table(&table);

    table_add_row(&table, "ofek", 16, 1);
    table_add_row(&table, "dudu", 5, 7);

    print_table(&table);
    free_table(&table);
    print_table(&table);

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

        print_prog_data(&pd);

        printf("%d\n", x);
        printf("%s\n", symbol);*/

        return 0;
}