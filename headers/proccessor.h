
#ifndef PROCESSOR_H
#define PROCESSOR_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_LINE_LEN 81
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
    int dc;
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

int first_passfirst_pass(char *am_file, SymbolTable *symbol_table, ProgramData *program_data);
/*todo: check if line type works here and change the name in preproccessor*/
/*Line_type macro_check_line_type();*/
/*todo: maybe to check in the type if its a command and those functione will use command type and returnt the commend itself*/
int is_a_command();
int is_an_entry();

#endif