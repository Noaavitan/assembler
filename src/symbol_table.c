#include "symbol_table.h"

/*create empty symbol table*/
SymbolTable symbol_table_init()
{
    SymbolTable table;
    table.size = 0;
    table.prows = NULL;
    return table;
}

/*adds  new row to the symbol table*/
int symbol_table_add_row(SymbolTable *table, SymbolName name, int value, int attribute)
{
    size_t i;
    size_t curr_size;
    SymbolTableRow *new_rows;
    SymbolTableRow *old_rows;

    curr_size = table->size;
    old_rows = table->prows;

    /* create a new space for one more symbol */
    new_rows = malloc((curr_size + 1) * sizeof(*new_rows));

    if (new_rows == NULL)
    {
        /* todo: handle*/
        return -1;
    }

    /* copy the old rows */
    for (i = 0; i < curr_size; i++)
    {
        strcpy(new_rows[i].name, old_rows[i].name);
        new_rows[i].value = old_rows[i].value;
        new_rows[i].attribute = old_rows[i].attribute;
    }

    /* add the new symbol */
    strcpy(new_rows[curr_size].name, name);
    new_rows[curr_size].value = value;
    new_rows[curr_size].attribute = attribute;

    /* replace the old array with the new one */
    free(old_rows);

    table->prows = new_rows;
    table->size = curr_size + 1;
    return 0;
}

/*print one row from symbol table*/
void symbol_table_print_row(SymbolTableRow *row)
{

    printf("|%8s|%8d|", row->name, row->value);

    if (row->attribute & CODE_ATTR)
    {
        printf(" code");
    }
    if (row->attribute & DATA_ATTR)
    {
        printf(" data");
    }
    if (row->attribute & EXTERN_ATTR)
    {
        printf(" extern");
    }
    if (row->attribute & ENTRY_ATTR)
    {
        printf(" entry");
    }

    printf(" (%d)|\n", row->attribute);
}

/*print  symbol table*/
void symbol_table_print(SymbolTable *table)
{
    int i;
    printf("-----------symbol table-----------\n");
    printf("size: (%ld)\n", table->size);
    printf("|    name|   value|   attribute|\n");
    printf("--------------------------------\n");
    for (i = 0; i < table->size; i++)
    {
        symbol_table_print_row(&table->prows[i]);
    }
    printf("\n---------------------------------\n");
}

/*free symbol table memmory*/
void symbol_table_free(SymbolTable *table)
{
    if (table->prows != NULL)
    {
        free(table->prows);
    }
    table->prows = NULL;
    table->size = 0;
}

/*finds  symbol symbol table by name*/
SymbolTableRow *symbol_table_find(SymbolTable *table, char *name)
{
    size_t i;

    /* check if the pointers are valid */
    if (table == NULL || name == NULL)
    {
        return NULL;
    }

    /* search for the symbol in the table */
    for (i = 0; i < table->size; i++)
    {
        if (strcmp(table->prows[i].name, name) == 0)
        {
            return &table->prows[i];
        }
    }

    return NULL;
}
