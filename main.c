#include <stdio.h>
#include <stdint.h>
#include "preproccessor.h"

typedef int32_t i32;

Table build_symbol_table(SymbolTableRow *prows) {

}

int main(void)
{
    Table table;
    table.size = 0;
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