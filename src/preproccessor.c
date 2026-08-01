#include "preproccessor.h"

typedef enum
{
    MACRO_CALL,
    MACRO_START,
    MACRO_END,
    MACRO_BODY,
    REGULAR_LINE
} Line_type;

MacroTable macro_table_init(void)
{
    MacroTable table;

    table.prows = NULL;
    table.size = 0;

    return table;
}

void extend_row_content(MacroRow *row, char *line)
{
    if (row == NULL)
    {
        fprintf(stderr, "extend_row_content: row is NULL\n");
        return;
    }

    if (row->macro_content == NULL)
    {
        fprintf(stderr, "extend_row_content: macro content is NULL\n");
        return;
    }

    if (line == NULL)
    {
        fprintf(stderr, "extend_row_content: line is NULL\n");
        return;
    }

    if (append_string(row->macro_content, line) == 0)
    {
        fprintf(stderr, "Failed to append line to macro content\n");
        exit(EXIT_FAILURE);
    }
}

void macro_table_add_row( MacroTable *table,MacroName name,char *macro_content)
{
    size_t curr_size;
    MacroRow *new_rows;
    DynString *new_content;
    MacroName name_copy;

    if (table == NULL)
    {
        fprintf(stderr, "macro_table_add_row: table is NULL\n");
        return;
    }

    if (name == NULL)
    {
        fprintf(stderr, "macro_table_add_row: macro name is NULL\n");
        return;
    }

    if (strlen(name) >= MAX_NAME_LEN)
    {
        fprintf(
            stderr,
            "Macro name \"%s\" is too long. Maximum length is %d\n",
            name,
            MAX_NAME_LEN - 1);

        return;
    }

    strcpy(name_copy, name);

    if (macro_content == NULL)
    {
        new_content = string_init();
    }
    else
    {
        new_content = string_init_fron_char_arr(macro_content);
    }

    if (new_content == NULL)
    {
        fprintf(stderr, "Failed to create macro content\n");
        exit(EXIT_FAILURE);
    }

    curr_size = table->size;

    new_rows = realloc(
        table->prows,
        (curr_size + 1) * sizeof(*new_rows));

    if (new_rows == NULL)
    {
        free_string(new_content);

        fprintf(stderr, "realloc failed in macro_table_add_row\n");
        exit(EXIT_FAILURE);
    }

    table->prows = new_rows;

    strcpy(table->prows[curr_size].name, name_copy);
    table->prows[curr_size].macro_content = new_content;

    table->size = curr_size + 1;
}

MacroRow *macro_table_get_last_row(MacroTable *table)
{
    if (table == NULL)
    {
        return NULL;
    }

    if (table->size == 0 || table->prows == NULL)
    {
        return NULL;
    }

    return &table->prows[table->size - 1];
}

int macro_table_find_row(
    MacroTable *table,
    MacroName name)
{
    size_t i;

    if (table == NULL || name == NULL)
    {
        return -1;
    }

    for (i = 0; i < table->size; i++)
    {
        if (strcmp(table->prows[i].name, name) == 0)
        {
            return (int)i;
        }
    }

    return -1;
}

void macro_table_print_row(MacroRow *row)
{
    char *content;

    if (row == NULL)
    {
        return;
    }

    printf(
        "(content length: %lu)\n\n",
        (unsigned long)get_string_length(row->macro_content));

    printf("mcro %s\n", row->name);

    if (row->macro_content == NULL)
    {
        printf("macro content: NULL\n");
        return;
    }

    content = get_string_as_char_arr(row->macro_content);

    if (content != NULL)
    {
        printf("%s", content);
    }
    printf("\nmcroend\n");

    if (
        content == NULL ||
        get_string_length(row->macro_content) == 0 ||
        content[get_string_length(row->macro_content) - 1] != '\n')
    {
        printf("\n");
    }
}

void macro_table_print(MacroTable *table)
{
    size_t i;

    if (table == NULL)
    {
        return;
    }

    printf("---------------macro table---------------\n");
    printf("size: (%lu)\n", (unsigned long)table->size);

    for (i = 0; i < table->size; i++)
    {
        printf("\n(index %lu)\n", (unsigned long)i);

        macro_table_print_row(
            &table->prows[i]);
    }

    printf("-----------------------------------------\n");
}

void macro_table_free(MacroTable *table)
{
    size_t i;

    if (table == NULL)
    {
        return;
    }

    if (table->prows != NULL)
    {

        for (i = 0; i < table->size; i++)
        {
            if (table->prows[i].macro_content != NULL)
            {
                free_string(
                    table->prows[i].macro_content);

                table->prows[i].macro_content = NULL;
            }
        }

        free(table->prows);
    }

    table->prows = NULL;
    table->size = 0;
}

int macro_process_file(char *file_name){
    FILE *as_fp;
    MacroTable macro_table;
    MacroRow *current_macro;


}