
#ifndef PREPROCESSOR_H
#define PREPROCESSOR_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "dynamic_string.h"

#define MAX_LINE_LEN 81
#define MAX_NAME_LEN 21
typedef char MacroName[MAX_NAME_LEN];

/*macro and its content is in oe row inside mcrotable*/
typedef struct
{
    MacroName name;
    DynString *macro_content;
} MacroRow;

typedef struct
{
    MacroRow *prows;
    size_t size;
} MacroTable;

typedef struct
{
    MacroTable *macro_table;
} PreProgramData;

typedef enum
{
    MACRO_CALL,
    MACRO_START,
    MACRO_END,
    MACRO_BODY,
    REGULAR_LINE
} MacroLineType;

/*table functions */
/* creates empty macro table*/
MacroTable macro_table_init(void);

/* add line to the content of a macro row*/
void extend_row_content(MacroRow *row, char *line);

/*add new macro to macro table*/
void macro_table_add_row(MacroTable *table, MacroName name, char *macro_content);

/*get the last row of the macro table*/
MacroRow *macro_table_get_last_row(MacroTable *table);

/*find a row on the macro table*/
int macro_table_find_row(MacroTable *table, MacroName name);

/*print a row on the macro table*/
void macro_table_print_row(MacroRow *row);

/*print all the macro table*/
void macro_table_print(MacroTable *table);

/*free the memmory of the macro table*/
void macro_table_free(MacroTable *table);

/*macro handling functions*/
/* check and return the line type to handle each line of the as file*/
MacroLineType macro_check_line_type(char *line, MacroRow *current_macro, MacroTable *macro_table, int *macro_index);

/* validation for the macro name*/
char *chek_macro_name(char *line);

/* validation for the macroend */
char *validate_macro_end(char *line);

/*the main function for the preproccessor */
/* processes the .as file and create the .am file after handling all the macros and adding them to macro table*/
int macro_process_file(char *file_name, MacroTable *macro_table);
#endif