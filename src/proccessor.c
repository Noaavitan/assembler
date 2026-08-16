#include "proccessor.h"

void symbol_table_print_prog_data(ProgramData *program_data)
{
    commandData *ds_data = program_data->dataSection.commands;
    size_t *ds_data_size = program_data->dataSection.size;
    commandData *cs_data = program_data->codeSection.commands;
    size_t *cs_data_size = program_data->codeSection.size;
    printf("---------prog data----------\n");
    printf("data section:\n");
    printf(" -dc %d\n", program_data->dataSection.dc);
    printf(" -commands ");
    symbol_table_print_command_data(ds_data, ds_data_size);

    printf("\ncode section:\n");
    printf(" -ic %d\n", program_data->codeSection.ic);
    printf(" -size %ld\n", program_data->codeSection.size);
    printf(" -commands ");
    symbol_table_print_command_data(cs_data, cs_data_size);
    printf("-----------------------------\n");
}

void symbol_table_print_command_data(commandData *commands, size_t size)
{
    int i;
    printf("(%ld)[", size);
    for (i = 0; i < size; i++)
    {
        printf("%d, ", commands[i]);
    }
    printf("]\n");
}

SymbolTable symbol_table_init()
{
    SymbolTable table;
    table.size = 0;
    table.prows = NULL;
    return table;
}

void symbol_table_add_row(SymbolTable *table, SymbolName name, int value, int attribute)
{
    size_t i;
    size_t curr_size;
    SymbolTableRow *new_rows;
    SymbolTableRow *old_rows;

    curr_size = table->size;
    old_rows = table->prows;

    new_rows = malloc((curr_size + 1) * sizeof(*new_rows));

    if (new_rows == NULL)
    {
        fprintf(stderr, "malloc failed\n");
        exit(1);
    }

    for (i = 0; i < curr_size; i++)
    {
        strcpy(new_rows[i].name, old_rows[i].name);
        new_rows[i].value = old_rows[i].value;
        new_rows[i].attribute = old_rows[i].attribute;
    }

    strcpy(new_rows[curr_size].name, name);
    new_rows[curr_size].value = value;
    new_rows[curr_size].attribute = attribute;

    free(old_rows);

    table->prows = new_rows;
    table->size = curr_size + 1;
}

void symbol_table_print_row(SymbolTableRow *row)
{
    int not_first = 0;
    printf("|%8s|%8d|", row->name, row->value);
    if (row->attribute & CODE_ATTR)
    {
        printf(" code");
    }
    if (row->attribute & DATA_ATTR)
    {
        printf(" data");
    }
    if (row->attribute & EXTERN_ATTR)
    {
        printf(" extern");
    }
    if (row->attribute & ENTRY_ATTR)
    {
        printf(" entry");
    }
    printf(" (%d)|\n", row->attribute);
}

void symbol_table_print(SymbolTable *table)
{
    int i;
    printf("---------------symbol table---------------\n");
    printf("size: (%ld)\n", table->size);
    printf("|    name|   value|   attribute|\n--------------------------------\n");
    for (i = 0; i < table->size; i++)
    {
        symbol_table_print_row(&table->prows[i]);
    }
    printf("\n-----------------------------------------\n");
}

void symbol_table_free(SymbolTable *table)
{
    if (table->prows != NULL)
    {
        free(table->prows);
    }
    table->prows = NULL;
    table->size = 0;
}

int empty_or_comment(char *line)
{
    int i = 0;
    /*if the line is empty*/
    if (line == NULL)
    {
        return -1;
    }
    /*if the line has spaces until comment or null*/
    while (line[i] == ' ' || line[i] == '\t')
    {
        i++;
    }

    /*if the line is empty or comment */
    if (line[i] == '\n' || line[i] == '\0' || line[i] == ';')
    {
        return -1;
    }

    return 0;
}

int expand_asciz_strings(DynString ***strings, int *count)
{
    DynString **splitted;
    DynString **new_array;
    DynString *string_to_split;
    DynString *new_string;
    int i, j;
    int char_count;
    int new_count;
    size_t len;

    if (strings == NULL || *strings == NULL || count == NULL)
    {
        return 0;
    }
    splitted = *strings;

    /* find .asciz */
    for (i = 0; i < *count; i++)
    {
        if (!compare_to_char_arr(splitted[i], ".asciz"))
        {
            break;
        }
    }
    if (i == *count)
    {
        return 1;
    }
    if (i + 1 != *count - 1)
    {
        return 0;
    }
    string_to_split = splitted[i + 1];
    len = get_string_length(string_to_split);
    if (len < 2 || string_to_split->data[0] != '"' || string_to_split->data[len - 1] != '"')
    {
        return 0;
    }
    char_count = (int)len - 2;
    new_count = *count - 1 + char_count;
    /* empty string "" */
    if (char_count == 0)
    {
        free_string(string_to_split);
        *count = new_count;
        new_array = realloc(splitted, new_count * sizeof(*splitted));
        if (new_array != NULL)
        {
            *strings = new_array;
        }
        return 1;
    }
    /* resize array */
    new_array = realloc(
        splitted,
        new_count * sizeof(*splitted));

    if (new_array == NULL)
    {
        return 0;
    }

    splitted = new_array;
    *strings = new_array;

    for (j = 0; j < char_count; j++)
    {
        DynString *new_string;

        new_string = string_init();

        if (new_string == NULL)
        {
            return 0;
        }

        if (!append_char_to_string(
                new_string,
                string_to_split->data[j + 1]))
        {
            free_string(new_string);
            return 0;
        }

        splitted[i + 1 + j] = new_string;
    }

    free_string(string_to_split);

    /* THIS IS IMPORTANT */
    *count = new_count;

    return 1;
}

DynString **split_parse_line_by_non_empty(char *line, int *count)
{
    DynString *dyn_line = string_init_fron_char_arr(line);
    DynString **splitted = split_string(dyn_line, " \t,\n", count);
    free_string(dyn_line);
    expand_asciz_strings(&splitted, count);
    return splitted;
}

LineType get_line_type(char *line)
{
    int i = 0;
    if (line[0] == '.')
    {
        if (strcmp(line, ".db") == 0)
        {
            return DB_DIRECTIVE;
        }
        else if (strcmp(line, ".dh") == 0)
        {
            return DH_DIRECTIVE;
        }
        else if (strcmp(line, ".dw") == 0)
        {
            return DW_DIRECTIVE;
        }
        else if (strcmp(line, ".asciz") == 0)
        {
            return ASCIZ_DIRECTIVE;
        }
        else if (strcmp(line, ".entry") == 0)
        {
            return ENTRY_DIRECTIVE;
        }
        else if (strcmp(line, ".extern") == 0)
        {
            return EXTERN_DIRECTIVE;
        }

        return INVALID_LINE;
    }

    for (i = 0; i < sizeof(r_commands) / sizeof(r_commands[0]); i++)
    {
        if (strcmp(line, r_commands[i]) == 0)
        {
            return R_COMMAND;
        }
    }

    for (i = 0; i < sizeof(i_commands) / sizeof(i_commands[0]); i++)
    {
        if (strcmp(line, i_commands[i]) == 0)
        {
            return I_COMMAND;
        }
    }

    for (i = 0; i < sizeof(j_commands) / sizeof(j_commands[0]); i++)
    {
        if (strcmp(line, j_commands[i]) == 0)
        {
            return J_COMMAND;
        }
    }

    return INVALID_LINE;
}
void update_counter(ProgramData *program_data,
                    LineType line_type,
                    int split_count,
                    int curr_str_index)
{
    int number_of_values;

    if (line_type == DB_DIRECTIVE ||
        line_type == DH_DIRECTIVE ||
        line_type == DW_DIRECTIVE)
    {
        number_of_values = split_count - (curr_str_index + 1);

        if (line_type == DB_DIRECTIVE)
        {
            program_data->dataSection.dc += number_of_values;
        }
        else if (line_type == DH_DIRECTIVE)
        {
            program_data->dataSection.dc += number_of_values * 2;
        }
        else
        {
            program_data->dataSection.dc += number_of_values * 4;
        }
    }
    else if (line_type == ASCIZ_DIRECTIVE)
    {
        number_of_values = split_count - (curr_str_index + 1);
        program_data->dataSection.dc += number_of_values + 1;
    }
    else if (line_type == R_COMMAND ||
             line_type == I_COMMAND ||
             line_type == J_COMMAND)
    {
        program_data->codeSection.ic += 4;
    }
}

int first_pass(char *am_file, SymbolTable *symbol_table, ProgramData *program_data)
{
    FILE *fp;
    char line[MAX_LINE_LEN];
    int line_number = 0;
    Label_type label_status;
    LineType line_type;
    char *rest_of_line;
    int curr_str_index = 0;
    /*creating max line size possebale*/
    DynString *curr_word;
    DynString **splited_line;
    int i, split_count;
    int symbol_flag = CODE_ATTR;
    int symbol_value = 0;

    fp = fopen(am_file, "r");

    if (am_file == NULL || symbol_table == NULL || program_data == NULL || fp == NULL)
    {
        printf("first pass error \n");
        return 0;
    }

    program_data->dataSection.dc = 0;
    program_data->codeSection.ic = 100;

    while (fgets(line, MAX_LINE_LEN, fp) != NULL)
    {
    
        curr_str_index = 0;
        line_number++;

        if (empty_or_comment(line) == -1)
        {
            continue;
        }
        splited_line = split_parse_line_by_non_empty(line, &split_count);
        printf("(%d parts) ", split_count);
        printf("%3d| ", line_number);
        for (i = 0; i < split_count; i++)
        {
            printf(", ");
            print_string(splited_line[i]);
        }
        printf("\n");

        /*first, check if label exists, and if so if its valid*/
        label_status = NO_LABEL;
        curr_word = splited_line[curr_str_index];
        if (curr_word->data[get_string_length(curr_word) - 1] == ':')
        {
            if (get_string_length(splited_line[0]) > MAX_SYMBOL_LEN)
            {
                /*bad label*/
                /*todo: handle error*/
                continue;
            }
            /* todo:if label is save word or a macro name*/
            /* todo: already a label*/
            /* todo: the letters is valid chars*/

            label_status = GOOD_LABEL;
        }

        /*check line type*/
        /*check if command*/
        if (label_status == NO_LABEL)
        {
            curr_str_index = 0;
        }
        else
        {
            curr_str_index = 1;
        }
        curr_word = splited_line[curr_str_index];
        line_type = get_line_type((char *)curr_word->data);

        if (line_type == INVALID_LINE)
        {
            /*todo: handle errors*/
            continue;
        }
        if (label_status == GOOD_LABEL)
        {

            if (line_type == DB_DIRECTIVE || line_type == DH_DIRECTIVE || line_type == DW_DIRECTIVE || line_type == ASCIZ_DIRECTIVE)
            {
                symbol_flag = DATA_ATTR;
                symbol_value = program_data->dataSection.dc;
            }
            else if (line_type == EXTERN_DIRECTIVE)
            {
                symbol_flag = EXTERN_ATTR;
                symbol_value = 0;
            }
            else if (line_type == ENTRY_DIRECTIVE)
            {
                /*todo: enter some value for entry*/
                symbol_flag = ENTRY_ATTR;
            }
            else
            {
                symbol_flag = CODE_ATTR;
                symbol_value = program_data->codeSection.ic;
                
            }
            /*remove :*/

            slice_string(splited_line[0], 0, -1);
            symbol_table_add_row(symbol_table, splited_line[0]->data, symbol_value, symbol_flag);
        }

        update_counter(program_data, line_type, split_count, curr_str_index);

        /**/
        /* cleanup */
        /* free_string(curr_word); */
        for (i = 0; i < split_count; i++)
        {
            free_string(splited_line[i]);
        }
        free(splited_line);
    }
    return 0;
}