#include "preproccessor.h"
#include "error_handle.h"
#include <ctype.h>

/* creates empty macro table*/
MacroTable macro_table_init(void)
{
    MacroTable table;

    table.prows = NULL;
    table.size = 0;
    return table;
}

/* add line to the content of a macro row*/
void extend_row_content(MacroRow *row, char *line)
{
    /* check if the pointers are valid */
    if (row == NULL || row->macro_content == NULL || line == NULL)
    {
        printf("extend_row_content: row is NULL\n");
        return;
    }

    /* add the line to the macro content */
    if (append_string(row->macro_content, line) == -1)
    {
        printf("Failed to append line to macro content\n");
        return;
    }
}

/*add new macro to macro table*/
void macro_table_add_row(MacroTable *table, MacroName name, char *macro_content)
{
    size_t curr_size;
    MacroRow *new_rows;
    DynString *new_content;
    MacroName name_copy;

    /* check if the pointers is valid */
    if (table == NULL || name == NULL)
    {
        return;
    }

    if (strlen(name) >= MAX_NAME_LEN)
    {
        return;
    }

    strcpy(name_copy, name);
    /* create the macro content */
    new_content = (macro_content == NULL) ? string_init() : string_init_fron_char_arr(macro_content);

    if (new_content == NULL)
    {
        return;
    }

    curr_size = table->size;

    /* make space for another macro */
    new_rows = realloc(table->prows, (curr_size + 1) * sizeof(*new_rows));

    if (new_rows == NULL)
    {
        free_string(new_content);
        printf("realloc failed in macro_table_add_row\n");
        return;
    }

    table->prows = new_rows;

    /* add new macro to table */
    strcpy(table->prows[curr_size].name, name_copy);
    table->prows[curr_size].macro_content = new_content;

    table->size = curr_size + 1;
}

/*get the last row of the macro table*/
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

/*find a row on the macro table*/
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

/*print a row on the macro table*/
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

/*print all the macro table*/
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

/*free the memmory of the macro table*/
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

/* check and return the line type to handle each line of the as file*/
MacroLineType macro_check_line_type(char *line, MacroRow *current_macro, MacroTable *macro_table, int *macro_index)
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

/* validation for the macro name*/
char *chek_macro_name(char *line)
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

/* validation for the macroend */
char *validate_macro_end(char *line)
{

    int word_read;
    MacroName more_word;

    /* check that after macroend dont have charecters*/
    word_read = sscanf(line, " %*s %1s", more_word);

    if (word_read == 1)
    {
        return ERR__TEXT_AFTER_MACRO_END;
    }

    return NULL;
}

/*the main function for the preproccessor */
/* processes the .as file and create the .am file after handling all the macros and adding them to macro table*/
int macro_process_file(char *file_name, MacroTable *macro_table)
{
    FILE *as_fp;
    FILE *am_fp;
    char *am_name;
    size_t name_len;
    int line_number = 0;

    ErrorTable errors = error_table_init();
    char *error_message;
    MacroRow *current_macro = NULL;

    char line[100];
    MacroLineType line_type;
    int macro_index = -1;

    as_fp = fopen(file_name, "r");

    if (as_fp == NULL)
    {
        error_table_free(&errors);
        fclose(as_fp);
        return -1;
    }

    /* create the .am file and open it */
    name_len = strlen(file_name);
    am_name = malloc(name_len + 1);

    if (am_name == NULL)
    {
        error_table_free(&errors);
        fclose(as_fp);
        free(am_name);
        return -1;
    }

    strcpy(am_name, file_name);

    /*macro_test.as becomes macro_test.am*/
    am_name[name_len - 1] = 'm';
    am_fp = fopen(am_name, "w");

    if (am_fp == NULL)
    {
        error_table_free(&errors);
        fclose(as_fp);
        free(am_name);
        return -1;
    }

    /*read every line in the file a handle the line by its type */
    while (fgets(line, sizeof(line), as_fp) != NULL)
    {

        line_number++;

        /* check if the line is too long */
        if (strlen(line) > MAX_LINE_LEN)
        {
            error_table_add(&errors, line_number, ERR_LONG_LINE);

            continue;
        }

        /* check the line type */
        line_type = macro_check_line_type(line, current_macro, macro_table, &macro_index);

        /*based on the line type we handlr every line defrently*/
        switch (line_type)
        {

        case MACRO_START:
        {
            MacroName macro_name;
            int word_read;

            /* check if the macro name is valid and handle it */
            error_message = chek_macro_name(line);

            if (error_message != NULL)
            {
                error_table_add(&errors, line_number, error_message);
            }

            else
            {
                /* read the macro name */
                word_read = sscanf(line, " %*s %20s", macro_name);

                if (word_read == 1)
                {
                    macro_table_add_row(macro_table, macro_name, NULL);
                    current_macro = macro_table_get_last_row(macro_table);
                }
                else
                {
                    error_table_add(&errors, line_number, "Preprccessor error: culdnt create macro\n");
                }
            }
            break;
        }

        case MACRO_END:

            /* check if mcroend line is valid */
            error_message = validate_macro_end(line);

            if (error_message != NULL)
            {
                error_table_add(&errors, line_number, error_message);
            }

            current_macro = NULL;

            break;

        case MACRO_BODY:
            /* add  line to the current macro */
            extend_row_content(current_macro, line);
            break;

        case MACRO_CALL:
        {
            char *macro_content;

            /* get macro content */
            macro_content = get_string_as_char_arr(macro_table->prows[macro_index].macro_content);

            /* write macro content to .am file */
            if (macro_content != NULL)
            {
                fputs(macro_content, am_fp);
            }

            break;
        }

        case REGULAR_LINE:
            /* write regular line to the .am file as is  */
            fputs(line, am_fp);
            break;
        }
    }
    fclose(as_fp);
    fclose(am_fp);

    /* if found errors, print them and delete the .am file */
    if (errors.size > 0)
    {
        error_table_print(&errors);
        error_table_free(&errors);

        remove(am_name);
        free(am_name);
        return -1;
    }

    /* free memory */
    error_table_free(&errors);
    free(am_name);

    return 0;
}