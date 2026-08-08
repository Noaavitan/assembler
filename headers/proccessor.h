
#ifndef PROCESSOR_H
#define PROCESSOR_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SYMBOL_LEN 100
typedef int32_t commandData;
typedef char SymbolName[MAX_SYMBOL_LEN];

typedef struct
{
    int ic;
    commandData *commands;
    size_t size;
} CodeSection;

typedef struct
{
    int ic;
    commandData *commands;
} DataSection;

typedef struct
{
    DataSection dataSection;
    CodeSection codeSection;
} ProgramData;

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

void symbol_table_print_prog_data(ProgramData *program_data);
void symbol_table_print_command_data(commandData *commands, size_t size);
void symbol_table_print_row(SymbolTableRow *row);
void symbol_table_print(SymbolTable *table);

void symbol_table_add_row(SymbolTable *table, SymbolName name, int value, int attribute);
SymbolTable symbol_table_init();
void symbol_table_free(SymbolTable *table);

int first_passfirst_pass( char *am_file, SymbolTable *symbol_table,ProgramData *program_data);
int is_a_command();



#endif