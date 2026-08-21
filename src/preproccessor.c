#include "preproccessor.h"
#include "error_handle.h"
/*todo: לוודא את הגודל תווית ואת הגודל שורה */
/*todo: לאסוף את כל השגיאות ולהדפיס אותן בסוף*/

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

void macro_table_add_row(MacroTable *table, MacroName name, char *macro_content)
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
        fprintf(stderr, "Macro name \"%s\" is too long. Maximum length is %d\n", name, MAX_NAME_LEN - 1);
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
    new_rows = realloc(table->prows, (curr_size + 1) * sizeof(*new_rows));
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

int macro_table_find_row(MacroTable *table, MacroName name)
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

    printf("(content length: %lu)\n\n", (unsigned long)get_string_length(row->macro_content));
    printf("mcro %s\n", row->name);

    if (row->macro_content == NULL)
    {
        printf("macro content null\n");
        return;
    }

    content = get_string_as_char_arr(row->macro_content);

    if (content != NULL)
    {
        printf("%s", content);
    }
    printf("\nmcroend\n");

    if (content == NULL || get_string_length(row->macro_content) == 0 || content[get_string_length(row->macro_content) - 1] != '\n')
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
                free_string(table->prows[i].macro_content);
                table->prows[i].macro_content = NULL;
            }
        }

        free(table->prows);
    }

    table->prows = NULL;
    table->size = 0;
}

Line_type macro_check_line_type(char *line, MacroRow *current_macro, MacroTable *macro_table, int *macro_index)
{
    MacroName first_word;
    int word_read;
    first_word[0] = '\0';
    *macro_index = -1;

    /* todo: check this 20 */
    word_read = sscanf(line, " %20s", first_word);

    /* empty line or line with spaces */
    if (word_read != 1)
    {
        return REGULAR_LINE;
    }

    /* inside macro  */
    if (current_macro != NULL)
    {
        if (strcmp(first_word, "mcroend") == 0)
        {
            return MACRO_END;
        }
        return MACRO_BODY;
    }

    /* check if we already have this macro */
    *macro_index = macro_table_find_row(macro_table, first_word);

    if (*macro_index != -1)
    {
        return MACRO_CALL;
    }

    /* start macro */
    if (strcmp(first_word, "mcro") == 0)
    {
        return MACRO_START;
    }
    return REGULAR_LINE;
}

char *validate_macro_name(char *line)
{
    char macro_name[25];
    char more_word[2];
    int i;

    char *bad_macro_name[] = {
        "add", "sub", "and", "or", "nor", "move", "mvhi", "mvlo", "addi", "subi", "andi", "ori", "nori",
        "bne", "beq", "blt", "bgt", "lb", "sb", "lw", "sw", "lh", "sh", "jmp", "la", "call", "hlt",
        "db", "dh", "dw", "asciz", "entry", "extern",
        "mcro", "mcroend"};

    int word_macro_line = sscanf(line, " %*s %24s %1s", macro_name, more_word);

    /*if the macro dont have name */

    if (word_macro_line <= 0)
    {
        return ERR_MISSING_MACRO_NAME;
    }

    if (strlen(macro_name) >= MAX_NAME_LEN)
    {
        return ERR_LONG_MACRO;
    }

    /*if the macro name have another word*/
    if (word_macro_line == 2)
    {
        return ERR_MACRO_EXTRA_TEXT;
    }

    /*if the macro name is a unvalid word*/
    word_macro_line = sizeof(bad_macro_name) / sizeof(bad_macro_name[0]);

    for (i = 0; i < word_macro_line; i++)
    {
        if (strcmp(macro_name, bad_macro_name[i]) == 0)
        {
            return ERR_MACRO_SAVED;
        }
    }

    /*if the macro name have unvalid char*/

    if (!isalpha(macro_name[0]))
    {
        return ERR_BAD_MACRO_NAME;
    }

    for (i = 1; macro_name[i] != '\0'; i++)
    {
        if (!isalnum(macro_name[i]) && macro_name[i] != '_')
        {
            return ERR_BAD_MACRO_NAME;
        }
    }

    return NULL;
}

char *validate_macro_end(char *line)
{

    int word_read;
    MacroName more_word;

    word_read = sscanf(line, " %*s %1s", more_word);

    if (word_read == 1)
    {
        return ERR__TEXT_AFTER_MACRO_END;
    }

    return NULL;
}

int macro_process_file(char *file_name)
{
    FILE *as_fp;
    FILE *am_fp;
    char *am_name;
    size_t name_len;
    int line_number = 0;

    ErrorTable errors = error_table_init();
    char *error_message;

    MacroTable macro_table = macro_table_init();
    MacroRow *current_macro = NULL;

    char line[100];
    Line_type line_type;
    int macro_index = -1;

    as_fp = fopen(file_name, "r");

    if (as_fp == NULL)
    {
        printf("Preproccessor error: couldnt open as file\n");
        return 0;
    }

    name_len = strlen(file_name);
    am_name = malloc(name_len + 1);

    if (am_name == NULL)
    {
        printf("Preprocessor error: malloc failed\n");
        fclose(as_fp);
        return 0;
    }

    strcpy(am_name, file_name);

    /*macro_test.as becomes macro_test.am*/

    am_name[name_len - 1] = 'm';
    am_fp = fopen(am_name, "w");
    if (am_fp == NULL)
    {
        printf("Preprocessor error: couldnt creating am file\n");
        fclose(as_fp);
        free(am_name);
        return 0;
    }

    /*read every line in the file a handle the line by its type */
    while (fgets(line, sizeof(line), as_fp) != NULL)
    {
        /*todo: chaeck it returns the right line*/
        line_number++;

        if (strlen(line) > MAX_LINE_LEN)
        {
            error_table_add(&errors, line_number, ERR_LONG_LINE);

            continue;
        }

        line_type = macro_check_line_type(line, current_macro, &macro_table, &macro_index);

        switch (line_type)
        {

        case MACRO_START:
        {
            MacroName macro_name;
            int word_read;

            /* validate macro name and handle errors */
            error_message = validate_macro_name(line);

            if (error_message != NULL)
            {
                error_table_add(&errors, line_number, error_message);
            }

            else
            {

                word_read = sscanf(line, " %*s %20s", macro_name);

                /* validate macro name and handle errors */

                if (word_read == 1)
                {
                    macro_table_add_row(&macro_table, macro_name, NULL);
                    current_macro = macro_table_get_last_row(&macro_table);
                }
                else
                {
                    error_table_add(&errors, line_number, "Preprccessor error: culdnt create macro\n");
                }
            }
            break;
        }

        case MACRO_END:

            error_message = validate_macro_end(line);

            if (error_message != NULL)
            {
                error_table_add(&errors, line_number, error_message);
            }

            current_macro = NULL;

            break;

        case MACRO_BODY:
            extend_row_content(current_macro, line);
            break;

        case MACRO_CALL:
        {
            char *macro_content;

            macro_content = get_string_as_char_arr(macro_table.prows[macro_index].macro_content);

            if (macro_content != NULL)
            {
                fputs(macro_content, am_fp);
            }

            break;
        }

        case REGULAR_LINE:
            fputs(line, am_fp);
            break;
        }
    }
    macro_table_print(&macro_table);

    fclose(as_fp);
    fclose(am_fp);

    macro_table_free(&macro_table);

    if (errors.size > 0)
    {
        error_table_print(&errors);
        error_table_free(&errors);

        remove(am_name);
        free(am_name);
        return 0;
    }

    error_table_free(&errors);
    free(am_name);

    return 1;
}