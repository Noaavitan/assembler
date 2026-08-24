#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dynamic_string.h"

#define CODE_ATTR 0x01
#define DATA_ATTR 0x02
#define EXTERN_ATTR 0x04
#define ENTRY_ATTR 0x08

#define MAX_SYMBOL_LEN 31

typedef char SymbolName[MAX_SYMBOL_LEN + 1];

typedef struct
{
    SymbolName name;
    int value;
    int attribute; /*todo: change to ENUM*/

} SymbolTableRow;

typedef struct
{
    SymbolTableRow *prows;
    size_t size;
} SymbolTable;

/* symbol table */
SymbolTable symbol_table_init(void);
int symbol_table_add_row(SymbolTable *table, SymbolName name, int value, int attribute);
void symbol_table_print_row(SymbolTableRow *row);
void symbol_table_print(SymbolTable *table);
void symbol_table_free(SymbolTable *table);
SymbolTableRow *symbol_table_find(SymbolTable *table, char *name);

#endif