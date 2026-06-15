#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SYMBOL_LEN 100
#define MAX_LINE_LEN 1024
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
} Table;

ProgramData *pre_process(char *file_path);
void pre_process_line(char *line);
void print_prog_data(ProgramData *program_data);
void print_command_data(commandData *commands, size_t size);
void print_table_row(SymbolTableRow *row);
void print_table(Table *table);

void table_add_row(Table *table, SymbolName name, int value, int attribute);
Table table_init();
void free_table(Table *table);
