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

int split_parse_line_by_non_empty(char *line, DynString **splitted_res)
{
    int i;
    int len;
    int split_indx;
    DynString *curr_str;

    len = strlen(line);
    split_indx = 0;
    curr_str = string_init();

    for (i = 0; i < len; i++)
    {
        if (line[i] != ' ' && line[i] != '\t')
        {
            append_char_to_string(curr_str, line[i]);
        }
        else if (get_string_length(curr_str) > 0)
        {
            splitted_res[split_indx] = curr_str;
            split_indx++;
            curr_str = string_init();
        }
    }

    /* Add final token */
    if (get_string_length(curr_str) > 0)
    {
        splitted_res[split_indx] = curr_str;
        split_indx++;
    }
    else
    {
        free_string(curr_str);
    }

    return split_indx;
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
    DynString *splited_line[MAX_SPLITED_LINE_LEN] = {NULL};
    int i, count;
    int symbol_flag = CODE_ATTR;
    int symbol_value = 0;

    fp = fopen(am_file, "r");

    if (am_file == NULL || symbol_table == NULL || program_data == NULL || fp == NULL)
    {
        printf("first pass error \n");
        return 0;
    }

    program_data->dataSection.dc = -4;
    program_data->codeSection.ic = 100;

    while (fgets(line, MAX_LINE_LEN, fp) != NULL)
    {
        program_data->codeSection.ic += 4;
        curr_str_index = 0;
        line_number++;

        if (empty_or_comment(line) == -1)
        {
            continue;
        }
        count = split_parse_line_by_non_empty(line, splited_line);
        printf("(%d parts) ", count);
        printf("%3d| ", line_number);
        for (i = 0; i < count; i++)
        {
            printf(", ");
            print_string(splited_line[i]);
        }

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
                symbol_value = program_data->codeSection.ic;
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

        /**/
        /* cleanup */
        /* free_string(curr_word); */
        for (i = 0; i < count; i++)
        {
            if (splited_line[i] != NULL)
            {
                free_string(splited_line[i]);
                splited_line[i] = NULL;
            }
        }
    }
    return 0;
}