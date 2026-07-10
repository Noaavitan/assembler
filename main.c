#include <stdio.h>
#include <stdint.h>
#include "proccessor.h"
#include "dynamic_string.h"

typedef int32_t i32;

int main(void)
{
    DynString *my_name;
    char *my_name_c;
    DynString *symbols;
    
    printf("about to init from char");
    my_name = string_init_fron_char_arr("noa avitan");
    printf("init from char success");
    if (my_name == NULL)
    {
        printf("the name is NULL");
    }
    else
    {
        my_name_c = get_string_as_char_arr(my_name);
        printf("%s", my_name_c);
    }
    free_string(my_name);
    free_string(symbols);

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