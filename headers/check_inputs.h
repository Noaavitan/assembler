#ifndef CHECK_INPUTS_H
#define CHECK_INPUTS_H

#include "proccessor.h"
#include "preproccessor.h"

/* input checking functions */

/*check if label name is valid*/
char *chek_label_name(DynString *label, SymbolTable *symbol_table, MacroTable *macro_table);

/*check if operand is valid register*/
char *check_register(DynString *operand);

/*make sure R command have the correct operands number and they are valid registers*/
char *check_r_command(DynString **splited_line, int split_count, int command_indx_start);

/*make sure I command have the correct operands*/
char *check_i_command(DynString **splited_line, int split_count, int command_indx_start);

/*make sure J command have the correct operands*/
char *check_j_command(DynString **splited_line, int split_count, int command_indx_start);

/*make sure data directive got valid numbers */
char *check_data_directive(DynString **splited_line, int split_count, int command_indx_start, LineType line_type);

/*checks if entry or extern has one valid label*/
char *check_entry_extern(DynString **splited_line, int split_count, int command_indx_start);

/* checks if an .asciz  have valid string*/
char *check_asciz_directive(char *line);

/*check if the number of commas is correct*/
char *check_commas(char *line, int split_count, int command_index, LineType line_type);
#endif