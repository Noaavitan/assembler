#ifndef CHECK_INPUTS_H
#define CHECK_INPUTS_H

#include "proccessor.h"
#include "preproccessor.h"

/* input checking */
char *chek_label_name(DynString *label, SymbolTable *symbol_table, MacroTable *macro_table);
char *check_register(DynString *operand);
char *check_r_command(DynString **splited_line, int split_count, int command_indx_start);
char *check_i_command(DynString **splited_line, int split_count, int command_indx_start);
char *check_j_command(DynString **splited_line, int split_count, int command_indx_start);
char *check_data_directive(DynString **splited_line, int split_count, int command_indx_start, LineType line_type);
char *check_entry_extern(DynString **splited_line, int split_count, int command_indx_start);
char *check_asciz_directive(char *line);
#endif