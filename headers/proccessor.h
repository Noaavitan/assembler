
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

#define DB_DIRECTIVE_NAME "db"
#define DH_DIRECTIVE_NAME "dh"
#define DW_DIRECTIVE_NAME "dw"
#define ASCIZ_DIRECTIVE_NAME "asciz"

#define ENTRY_DIRECTIVE_NAME "entry"
#define EXTERN_DIRECTIVE_NAME "extern"

#define ADD_COMMAND_NAME "add"
#define SUB_COMMAND_NAME "sub"
#define AND_COMMAND_NAME "and"
#define OR_COMMAND_NAME "or"
#define NOR_COMMAND_NAME "nor"
#define MOVE_COMMAND_NAME "move"
#define MVHI_COMMAND_NAME "mvhi"
#define MVLO_COMMAND_NAME "mvlo"

#define ADDI_COMMAND_NAME "addi"
#define SUBI_COMMAND_NAME "subi"
#define ANDI_COMMAND_NAME "andi"
#define ORI_COMMAND_NAME "ori"
#define NORI_COMMAND_NAME "nori"

#define BNE_COMMAND_NAME "bne"
#define BEQ_COMMAND_NAME "beq"
#define BLT_COMMAND_NAME "blt"
#define BGT_COMMAND_NAME "bgt"

#define JMP_COMMAND_NAME "jmp"
#define LA_COMMAND_NAME "la"
#define CALL_COMMAND_NAME "call"
#define HLT_COMMAND_NAME "hlt"

#define LB_COMMAND_NAME "lb"
#define SB_COMMAND_NAME "sb"
#define LW_COMMAND_NAME "lw"
#define SW_COMMAND_NAME "sw"
#define LH_COMMAND_NAME "lh"
#define SH_COMMAND_NAME "sh"

#define R_COMMANDS_SIZE 8
#define I_COMMANDS_SIZE 15
#define J_COMMANDS_SIZE 4
#define DATA_DIRECTIVES_SIZE 4
#define SYMBOL_DIRECTIVES_SIZE 2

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

static const char *const data_directives[] = {
    DB_DIRECTIVE_NAME,
    DH_DIRECTIVE_NAME,
    DW_DIRECTIVE_NAME,
    ASCIZ_DIRECTIVE_NAME};

static const char *const symbol_directives[] = {
    ENTRY_DIRECTIVE_NAME,
    EXTERN_DIRECTIVE_NAME};

static const char *const r_commands[] = {
    ADD_COMMAND_NAME,
    SUB_COMMAND_NAME,
    AND_COMMAND_NAME,
    OR_COMMAND_NAME,
    NOR_COMMAND_NAME,
    MOVE_COMMAND_NAME,
    MVHI_COMMAND_NAME,
    MVLO_COMMAND_NAME};
static const int r_opcodes[] = {0, 0, 0, 0, 0, 1, 1, 1};
static const int r_functs[] = {1, 2, 3, 4, 5, 1, 2, 3};

static const char *const i_commands[] = {
    ADDI_COMMAND_NAME,
    SUBI_COMMAND_NAME,
    ANDI_COMMAND_NAME,
    ORI_COMMAND_NAME,
    NORI_COMMAND_NAME,
    BNE_COMMAND_NAME,
    BEQ_COMMAND_NAME,
    BLT_COMMAND_NAME,
    BGT_COMMAND_NAME,
    LB_COMMAND_NAME,
    SB_COMMAND_NAME,
    LW_COMMAND_NAME,
    SW_COMMAND_NAME,
    LH_COMMAND_NAME,
    SH_COMMAND_NAME};
static const int i_opcodes[] = {10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24};

/* J commands */
static const char *const j_commands[] = {
    JMP_COMMAND_NAME,
    LA_COMMAND_NAME,
    CALL_COMMAND_NAME,
    HLT_COMMAND_NAME};
static const int j_opcodes[] = {30, 31, 32, 63};

/* program data funcs */
ProgramData program_data_init();
void print_prog_data(ProgramData *program_data);
void print_command_data(commandData *commands, size_t size);
void program_data_free(ProgramData *program_data);
int expand_asciz_strings(DynString ***strings, int *count, char *line);

/* symbol table funcs */
SymbolTable symbol_table_init();
void symbol_table_print_row(SymbolTableRow *row);
void symbol_table_print(SymbolTable *table);
void symbol_table_add_row(SymbolTable *table, SymbolName name, int value, int attribute);
SymbolTableRow *symbol_table_find(SymbolTable *table, char *name);
void symbol_table_free(SymbolTable *table);

/* util funcs*/
void print_command_binary(commandData command);
void print_splitted_line(DynString **splited_line, int line_number, int split_count);
void free_splitted_line(DynString **splited_line, int split_count);
int is_a_command();
int is_an_entry();
DynString **split_parse_line_by_non_empty(char *line, int *count);
LineType get_line_type(char *line);

/* logic */
int first_pass(char *am_file, SymbolTable *symbol_table, ProgramData *program_data);
int second_pass(char *am_file, SymbolTable *symbol_table, ProgramData *program_data);

/*todo: check if line type works here and change the name in preproccessor*/
/*Line_type macro_check_line_type();*/
/*todo: maybe to check in the type if its a command and those functione will use command type and returnt the commend itself*/

#endif