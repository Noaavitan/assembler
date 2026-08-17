
#ifndef PROCESSOR_H
#define PROCESSOR_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dynamic_string.h"

#define MAX_LINE_LEN 81
#define MAX_SYMBOL_LEN 31

#define CODE_ATTR 0x01
#define DATA_ATTR 0x02
#define EXTERN_ATTR 0x04
#define ENTRY_ATTR 0x08

typedef int32_t commandData;
typedef char SymbolName[MAX_SYMBOL_LEN + 1];

typedef enum
{
    NO_LABEL,
    GOOD_LABEL
} Label_type;

typedef enum
{
    EMPTY_LINE,
    COMMENT_LINE,

    DB_DIRECTIVE,
    DH_DIRECTIVE,
    DW_DIRECTIVE,
    ASCIZ_DIRECTIVE,

    ENTRY_DIRECTIVE,
    EXTERN_DIRECTIVE,

    R_COMMAND,
    I_COMMAND,
    J_COMMAND,

    INVALID_LINE
} LineType;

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
    size_t size;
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

/* Data directives */

static const char *const data_directives[] = {
    "db",
    "dh",
    "dw",
    "asciz"};

/* Symbol directives */
static const char *const symbol_directives[] = {
    "entry",
    "extern"};

/* R commands */
static const char *const r_commands[] = {
    "add",
    "sub",
    "and",
    "or",
    "nor",
    "move",
    "mvhi",
    "mvlo"};

static const int r_opcodes[] = {0, 0, 0, 0, 0, 1, 1, 1};

static const int r_functs[] = {1, 2, 3, 4, 5, 1, 2, 3};

/* I commands */
static const char *const i_commands[] = {
    "addi",
    "subi",
    "andi",
    "ori",
    "nori",
    "bne",
    "beq",
    "blt",
    "bgt",
    "lb",
    "sb",
    "lw",
    "sw",
    "lh",
    "sh"
};

static const int i_opcodes[] = {10, 11, 12, 13, 14,15, 16, 17, 18, 19, 20, 21, 22, 23, 24};

/* J commands */
static const char *const j_commands[] = {
    "jmp",
    "la",
    "call",
    "hlt"};

static const int j_opcodes[] = { 30, 31, 32, 63};

ProgramData program_data_init();
void print_prog_data(ProgramData *program_data);
void print_command_data(commandData *commands, size_t size);
void symbol_table_print_row(SymbolTableRow *row);
void symbol_table_print(SymbolTable *table);

void symbol_table_add_row(SymbolTable *table, SymbolName name, int value, int attribute);
SymbolTable symbol_table_init();
void symbol_table_free(SymbolTable *table);
void print_command_binary(commandData command);
void print_splitted_line(DynString** splited_line, int line_number, int split_count);
int first_pass(char *am_file, SymbolTable *symbol_table, ProgramData *program_data);
/*todo: check if line type works here and change the name in preproccessor*/
/*Line_type macro_check_line_type();*/
/*todo: maybe to check in the type if its a command and those functione will use command type and returnt the commend itself*/
int is_a_command();
int is_an_entry();
DynString **split_parse_line_by_non_empty(char *line, int *count);
LineType get_line_type(char *line);
#endif