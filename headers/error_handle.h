#include <stdint.h>
#include "dynamic_string.h"

typedef struct
{
    int line_number;
    DynString *error_msg;
} ErrorRow;

typedef struct
{
    ErrorRow *prows;
    size_t size;
} ErrorTable;

ErrorTable error_table_init();
int error_table_add(ErrorTable *error_table, int line_number, char *error_msg);
void error_table_print(ErrorTable *error_table);
void error_table_free(ErrorTable *error_table);