#ifndef ERROR_HANDLE_H
#define ERROR_HANDLE_H

#include "dynamic_string.h"
/*common errors */
#define ERR_MISSING_MACRO_NAME "The macro name is missing"
#define ERR_MACRO_EXTRA_TEXT "There is extra text after macro name"
#define ERR_MACRO_SAVED "The macro is save word"
#define ERR_BAD_MACRO_NAME "The macro is unvalid"
#define ERR__TEXT_AFTER_MACRO_END "There is extra text after mcroend"
#define ERR_LONG_MACRO "The macro is too long"

#define ERR_SYMBOL_TABLE_MEM_ALLOC_FAIL "failed to allocate memory for symbol table"
#define ERR_LONG_LINE "The line is too long"
#define ERR_BAD_LABEL "The label is unvalid"
#define ERR_LABEL_EXIST "This label is exist, you can config label once"
#define ERR_SAVE_LABEL "This label is save word"
#define ERR_LONG_LABEL "The label is too long"
#define ERR_LABEL_SAVED "The label is save word"
#define ERR_BAD_STRING "The string is bad"
#define ERR_NUMBER_OUT_OF_RANGE "The number need to be 32 bits"

#define ERR_COMMAND_UNKNOWN "This command is unknown "
#define ERR_NOT_ENOUGH_OPEREND "There is not enough operands "
#define ERR_TOO_MUCH_OPERANDS "There is too much operands"
#define ERR_BAD_OPERAND "The operand is unvalid "
#define ERR_BAD_REGISTER "This register is unvalid "
#define ERR_BAD_NUMBER "This number is unvalid"
#define ERR_IMMED_OUT_OF_RANGE "This immediate value is out of range"
#define ERR_SYMBOL_MISSING "This symbol is missing"

#define ERR_BAD_COMMA "This comma is unvalid"

/* error table struct that hold all the errors until preproccessor/proccessor end*/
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

/*create empty error table*/
ErrorTable error_table_init();

/*add new error to error table*/
int error_table_add(ErrorTable *error_table, int line_number, char *error_msg);

/*print all of the errors in the error table*/
void error_table_print(ErrorTable *error_table);

/* free the error table memory*/
void error_table_free(ErrorTable *error_table);

#endif