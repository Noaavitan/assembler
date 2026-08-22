
#ifndef PREPROCESSOR_H
#define PREPROCESSOR_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "dynamic_string.h"

#define MAX_LINE_LEN 82
#define MAX_NAME_LEN 21
typedef char MacroName[MAX_NAME_LEN];
typedef struct
{
    MacroName name;
    DynString *macro_content; /* TODO: לבדוק מה מספר השורות שאפשר ומה אורך שורה מקסימלי */
} MacroRow;

typedef struct
{
    MacroRow *prows;
    size_t size;
} MacroTable;

/*מה זה לבדוק */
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
} Line_type;

/*table functions */
MacroTable macro_table_init(void);
void extend_row_content(MacroRow *row, char *line);
void macro_table_add_row(MacroTable *table, MacroName name, char *macro_content);
MacroRow *macro_table_get_last_row(MacroTable *table);
int macro_table_find_row(MacroTable *table, MacroName name);
void macro_table_print_row(MacroRow *row);
void macro_table_print(MacroTable *table);
void macro_table_free(MacroTable *table);

/*macro functions */
Line_type macro_check_line_type(char *line, MacroRow *current_macro, MacroTable *macro_table, int *macro_index);
char *chek_macro_name(char *line);
char *validate_macro_end(char *line);
int macro_process_file(char *file_name, MacroTable *macro_table);
#endif