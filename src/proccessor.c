#include "proccessor.h"
#include "preproccessor.h"
#include "check_inputs.h"
#include "error_handle.h"

/* create empty program data*/
ProgramData program_data_init()
{
    DataSection ds;
    CodeSection cs;
    ProgramData pd;

    /* initialize data  and code section */
    ds.dc = 0;
    ds.size = 0;
    ds.commands = NULL;
    cs.ic = 100;
    cs.size = 0;
    cs.commands = NULL;

    pd.codeSection = cs;
    pd.dataSection = ds;
    return pd;
}

/* print the program data*/
void print_prog_data(ProgramData *program_data)
{

    commandData *ds_data = program_data->dataSection.commands;
    size_t ds_data_size = program_data->dataSection.size;
    commandData *cs_data = program_data->codeSection.commands;
    size_t cs_data_size = program_data->codeSection.size;

    printf("---------prog data----------\n");
    printf("data section:\n");
    printf(" -dc %d\n", program_data->dataSection.dc);
    printf(" -commands ");
    print_command_data(ds_data, ds_data_size);

    printf("\ncode section:\n");
    printf(" -ic %d\n", program_data->codeSection.ic);
    printf(" -size %ld\n", program_data->codeSection.size);
    printf(" -commands ");
    print_command_data(cs_data, cs_data_size);
    printf("-----------------------------\n");
}

/* print the commands  in binary*/
void print_command_data(commandData *commands, size_t size)
{
    int i;
    printf("(%ld)\n", size);
    for (i = 0; i < size; i++)
    {
        printf("  | ");

        print_command_binary(commands[i]);
        printf("|\n");
    }
    printf("\n");
}

/*frees the memory used by program data*/
void program_data_free(ProgramData *program_data)
{
    /* check if the pointer is valid */
    if (program_data == NULL)
    {
        return;
    }

    /* free  data section */
    free(program_data->dataSection.commands);
    program_data->dataSection.commands = NULL;
    program_data->dataSection.size = 0;
    program_data->dataSection.dc = 0;

    /* free code section */
    free(program_data->codeSection.commands);
    program_data->codeSection.commands = NULL;
    program_data->codeSection.size = 0;
    program_data->codeSection.ic = 100;
}

/*create empty symbol table*/
SymbolTable symbol_table_init()
{
    SymbolTable table;
    table.size = 0;
    table.prows = NULL;
    return table;
}

/*adds  new row to the symbol table*/
int symbol_table_add_row(SymbolTable *table, SymbolName name, int value, int attribute)
{
    size_t i;
    size_t curr_size;
    SymbolTableRow *new_rows;
    SymbolTableRow *old_rows;

    curr_size = table->size;
    old_rows = table->prows;

    /* create a new space for one more symbol */
    new_rows = malloc((curr_size + 1) * sizeof(*new_rows));

    if (new_rows == NULL)
    {
        /* todo: handle*/
        return -1;
    }

    /* copy the old rows */
    for (i = 0; i < curr_size; i++)
    {
        strcpy(new_rows[i].name, old_rows[i].name);
        new_rows[i].value = old_rows[i].value;
        new_rows[i].attribute = old_rows[i].attribute;
    }

    /* add the new symbol */
    strcpy(new_rows[curr_size].name, name);
    new_rows[curr_size].value = value;
    new_rows[curr_size].attribute = attribute;

    /* replace the old array with the new one */
    free(old_rows);

    table->prows = new_rows;
    table->size = curr_size + 1;
    return 0;
}

/*print one row from symbol table*/
void symbol_table_print_row(SymbolTableRow *row)
{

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

/*print  symbol table*/
void symbol_table_print(SymbolTable *table)
{
    int i;
    printf("-----------symbol table-----------\n");
    printf("size: (%ld)\n", table->size);
    printf("|    name|   value|   attribute|\n");
    printf("--------------------------------\n");
    for (i = 0; i < table->size; i++)
    {
        symbol_table_print_row(&table->prows[i]);
    }
    printf("\n---------------------------------\n");
}

/*free symbol table memmory*/
void symbol_table_free(SymbolTable *table)
{
    if (table->prows != NULL)
    {
        free(table->prows);
    }
    table->prows = NULL;
    table->size = 0;
}

/*checks if the line is empty or a comment*/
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

/*splits the characters in .asciz string to separate DynStrings*/
int split_asciz_string(DynString ***strings, int *count, char *line)
{
    DynString **splitted;
    DynString **new_array;
    DynString *new_string;

    char *asciz_position;
    char *start_quote;
    char *end_quote;

    int i, j, k;
    int old_count, char_count, new_count;

    /* check if the pointers are valid */
    if (strings == NULL || *strings == NULL || count == NULL || line == NULL)
    {
        return 0;
    }

    /* save the old array with his size */
    splitted = *strings;
    old_count = *count;

    /* search .asciz in the splitted line */
    for (i = 0; i < old_count; i++)
    {
        if (!compare_to_char_arr(splitted[i], ".asciz"))
        {
            break;
        }
    }

    /* if its not asciz */
    if (i == old_count)
    {
        return 1;
    }

    /* find .asciz in the original line */
    asciz_position = strstr(line, ".asciz");

    if (asciz_position == NULL)
    {
        return 1;
    }

    /* find the open and close quote */
    start_quote = strchr(asciz_position, '"');

    if (start_quote == NULL)
    {
        return 1;
    }

    end_quote = strchr(start_quote + 1, '"');
    if (end_quote == NULL)
    {
        return 1;
    }

    /* how much chrecters inside the quotes */

    char_count = (int)(end_quote - start_quote - 1);

    new_count = i + 1 + char_count;

    new_array = malloc(new_count * sizeof(*new_array));
    if (new_array == NULL)
    {
        return 0;
    }

    /* keep label if it exists */
    for (j = 0; j <= i; j++)
    {
        new_array[j] = splitted[j];
    }

    /* make dyntring to every character */
    for (j = 0; j < char_count; j++)
    {
        new_string = string_init();

        if (new_string == NULL)
        {
            for (k = 0; k < j; k++)
            {
                free_string(new_array[i + 1 + k]);
            }

            free(new_array);
            return 0;
        }

        if (!append_char_to_string(new_string, start_quote[j + 1]))
        {
            free_string(new_string);

            for (k = 0; k < j; k++)
            {
                free_string(new_array[i + 1 + k]);
            }

            free(new_array);
            return 0;
        }

        new_array[i + 1 + j] = new_string;
    }

    /*free the old string after asciz */
    for (j = i + 1; j < old_count; j++)
    {
        free_string(splitted[j]);
    }

    /* free the old array  and replace it with the new one*/
    free(splitted);

    *strings = new_array;
    *count = new_count;

    return 1;
}

/*split line into non empty parts and handle .asciz strings separately*/
DynString **split_parse_line_by_non_empty(char *line, int *count)
{

    /* create a DynString from the given line */
    DynString *dyn_line = string_init_fron_char_arr(line);
    /* split the line by spaces, tabs, commas and new line */
    DynString **splitted = split_string(dyn_line, " \t,\n", count);

    free_string(dyn_line);
    /* handle .asciz string characters separately */
    split_asciz_string(&splitted, count, line);
    return splitted;
}

/*checks the type of a command or directive*/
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

    for (i = 0; i < R_COMMANDS_SIZE; i++)
    {
        if (strcmp(line, r_commands[i]) == 0)
        {
            return R_COMMAND;
        }
    }

    for (i = 0; i < I_COMMANDS_SIZE; i++)
    {
        if (strcmp(line, i_commands[i]) == 0)
        {
            return I_COMMAND;
        }
    }

    for (i = 0; i < J_COMMANDS_SIZE; i++)
    {
        if (strcmp(line, j_commands[i]) == 0)
        {
            return J_COMMAND;
        }
    }

    return INVALID_LINE;
}

/* update  ic and dc counters by the line type*/
void update_counter(ProgramData *program_data, LineType line_type, int split_count, int start_of_command_index)
{
    int number_of_values;

    /* every command is 4 bytes */
    if (line_type == R_COMMAND || line_type == I_COMMAND || line_type == J_COMMAND)
    {
        program_data->codeSection.ic += 4;
    }

    /* update dc for the data directive type */
    if (line_type == DB_DIRECTIVE || line_type == DH_DIRECTIVE || line_type == DW_DIRECTIVE)
    {
        /* calculate how many values */
        number_of_values = split_count - (start_of_command_index + 1);
        if (line_type == DB_DIRECTIVE)
        {
            program_data->dataSection.dc += number_of_values;
        }
        else if (line_type == DH_DIRECTIVE)
        {
            program_data->dataSection.dc += (number_of_values * 2);
        }
        else
        {
            program_data->dataSection.dc += (number_of_values * 4);
        }
    }
    /* asciz take 1 byte for each character and \0 */
    if (line_type == ASCIZ_DIRECTIVE)
    {
        number_of_values = split_count - (start_of_command_index + 1);
        program_data->dataSection.dc += number_of_values + 1;
    }
}

/* encodes r command into commandata */
commandData encode_r_command(DynString **splited_line, int start_of_command_index)
{
    int i;
    int rs, rt, rd;
    commandData command = 0;

    /* find command in r commands array */
    for (i = 0; i < R_COMMANDS_SIZE; i++)
    {
        if (!compare_to_char_arr(splited_line[start_of_command_index], r_commands[i]))
        {
            break;
        }
    }

    /* command not found */
    if (i == R_COMMANDS_SIZE)
    {
        return 0;
    }

    /* add ,sub, and, or, nor (3 registers) */
    if (i < 5)
    {
        rs = atoi(splited_line[start_of_command_index + 1]->data + 1);
        rt = atoi(splited_line[start_of_command_index + 2]->data + 1);
        rd = atoi(splited_line[start_of_command_index + 3]->data + 1);
    }

    /* move, mvhi, mvlo (2 registers) */
    else
    {
        rt = 0;
        rs = atoi(splited_line[start_of_command_index + 1]->data + 1);
        rd = atoi(splited_line[start_of_command_index + 2]->data + 1);
    }

    /* add command values to their binary place */
    command |= r_opcodes[i] << 26;
    command |= rs << 21;
    command |= rt << 16;
    command |= rd << 11;

    command |= r_functs[i] << 6;

    return command;
}

/* encodes i command into commandata */
commandData encode_i_command(DynString **splited_line, int start_of_command_index)
{
    int i;
    int rs, rt, immed;
    commandData command = 0;

    /* find command in i commands array */
    for (i = 0; i < I_COMMANDS_SIZE; i++)
    {
        if (!compare_to_char_arr(splited_line[start_of_command_index], i_commands[i]))
        {
            break;
        }
    }

    /* command not found */
    if (i == I_COMMANDS_SIZE)
    {
        return 0;
    }

    /* bne, beq, blt, bgt  have 2 registers and label */
    if (i >= 5 && i <= 8)
    {
        rs = atoi(splited_line[start_of_command_index + 1]->data + 1);
        rt = atoi(splited_line[start_of_command_index + 2]->data + 1);

        /* label calculated in secondpass  */
        immed = 0;
    }

    else
    {
        /* the other i commands got register immediate register */
        rs = atoi(splited_line[start_of_command_index + 1]->data + 1);

        immed = atoi(splited_line[start_of_command_index + 2]->data);

        rt = atoi(splited_line[start_of_command_index + 3]->data + 1);
    }

    /* add command values to their binary place */
    command |= i_opcodes[i] << 26;
    command |= rs << 21;
    command |= rt << 16;
    command |= immed & 0xFFFF;

    return command;
}

/* encodes j command into commandata */
commandData encode_j_command(DynString **splited_line, int start_of_command_index)
{
    int i;
    int reg = 0;
    int address = 0;
    uint32_t command = 0;

    /* find command in j commands array */
    for (i = 0; i < J_COMMANDS_SIZE; i++)
    {
        if (!compare_to_char_arr(splited_line[start_of_command_index], j_commands[i]))
        {
            break;
        }
    }

    /* command not found */
    if (i == J_COMMANDS_SIZE)
    {
        return 0;
    }

    /* jmp get register or label */
    if (i == 0)
    {
        if (string_char_at(splited_line[start_of_command_index + 1], 0) == '$')
        {
            reg = 1;
            address = atoi(splited_line[start_of_command_index + 1]->data + 1);
        }
        else
        {
            reg = 0;
            address = 0;
        }
    }

    else if (i == 1 || i == 2)
    {
        reg = 0;
        address = 0;
    }
    else
    {
        reg = 0;
        address = 0;
    }

    /* add command values to their binary place */
    command |= ((uint32_t)j_opcodes[i]) << 26;
    command |= ((uint32_t)reg) << 25;
    command |= ((uint32_t)address) & 0x1FFFFFF;

    return (commandData)command;
}

/*add command to code section */
int add_command_to_code_section(CodeSection *code_section, commandData command)
{
    commandData *commands;

    /* make space to more command */
    commands = realloc(code_section->commands, (code_section->size + 1) * sizeof(commandData));

    if (commands == NULL)
    {
        return 0;
    }

    /* add the new command */
    code_section->commands = commands;
    code_section->commands[code_section->size] = command;

    code_section->size++;

    return 1;
}

/*prints  command in binary */
void print_command_binary(commandData command)
{
    int i;
    /* print 32 bits left to right */
    for (i = 31; i >= 0; i--)
    {
        printf("%u", ((uint32_t)command >> i) & 1);

        /* add space after every byte */
        if (i % 8 == 0)
        {
            printf(" ");
        }
    }
}

/* add value to the data section*/
int add_byte_to_data_section(DataSection *data_section, commandData value)
{
    commandData *temp;

    /* make space to more command */
    temp = realloc(data_section->commands, (data_section->size + 1) * sizeof(commandData));

    if (temp == NULL)
    {
        return 0;
    }

    /* add the new value */
    data_section->commands = temp;
    data_section->commands[data_section->size] = value;
    data_section->size++;

    return 1;
}

/*encodes data directive and add their bytes to data section*/
int encode_data(DynString **splited_line, int curr_str_index, int split_count, DataSection *data_section, LineType line_type)
{
    int i;
    int value;
    uint32_t uvalue;
    int status = 0;

    /* encode db values- 1 byte for each value */
    if (line_type == DB_DIRECTIVE)
    {
        for (i = curr_str_index + 1; i < split_count; i++)
        {
            value = atoi(splited_line[i]->data);
            if (!add_byte_to_data_section(data_section, value & 0xFF))
            {

                return 0;
            }
        }
    }

    /* encode dh values - 2 bytes for each value */
    else if (line_type == DH_DIRECTIVE)
    {
        for (i = curr_str_index + 1; i < split_count; i++)
        {
            value = atoi(splited_line[i]->data);
            uvalue = (uint32_t)value;
            status = 1;

            status &= add_byte_to_data_section(data_section, uvalue & 0xFF);
            status &= add_byte_to_data_section(data_section, (uvalue >> 8) & 0xFF);

            if (!status)
            {
                return 0;
            }
        }
    }

    /* encode dw values - 4 bytes for each value */
    else if (line_type == DW_DIRECTIVE)
    {
        for (i = curr_str_index + 1; i < split_count; i++)
        {
            value = atoi(splited_line[i]->data);
            uvalue = (uint32_t)value;
            status = 1;

            status &= add_byte_to_data_section(data_section, uvalue & 0xFF);
            status &= add_byte_to_data_section(data_section, (uvalue >> 8) & 0xFF);
            status &= add_byte_to_data_section(data_section, (uvalue >> 16) & 0xFF);
            status &= add_byte_to_data_section(data_section, (uvalue >> 24) & 0xFF);

            if (!status)
            {
                return 0;
            }
        }
    }

    /* encode asciz chars and add '\0'  */
    else if (line_type == ASCIZ_DIRECTIVE)
    {
        for (i = curr_str_index + 1; i < split_count; i++)
        {
            if (!add_byte_to_data_section(data_section, (unsigned char)splited_line[i]->data[0]))
            {
                return 0;
            }
        }
        if (!add_byte_to_data_section(data_section, 0))
        {
            return 0;
        }
    }

    return 1;
}

/*finds  symbol symbol table by name*/
SymbolTableRow *symbol_table_find(SymbolTable *table, char *name)
{
    size_t i;

    /* check if the pointers are valid */
    if (table == NULL || name == NULL)
    {
        return NULL;
    }

    /* search for the symbol in the table */
    for (i = 0; i < table->size; i++)
    {
        if (strcmp(table->prows[i].name, name) == 0)
        {
            return &table->prows[i];
        }
    }

    return NULL;
}

/*print the splitted line with its line number*/
void print_splitted_line(DynString **splited_line, int line_number, int split_count)
{
    int i;
    int spaces = 25;

    printf("%3d |", line_number);

    for (i = 0; i < split_count; i++)
    {

        print_string(splited_line[i]);
        printf(" ");
        spaces -= get_string_length(splited_line[i]) + 1;
    }

    for (i = 0; i < spaces; i++)
    {
        printf(" ");
    }

    printf(" -> (%d parts) [", split_count);
    for (i = 0; i < split_count; i++)
    {
        if (i != 0)
        {
            printf(", ");
        }
        printf("\"");
        print_string(splited_line[i]);
        printf("\"");
    }
    printf("]\n");
}

/*frees the memory used by a splitted line*/
void free_splitted_line(DynString **splited_line, int split_count)
{
    int i;

    /* check if the pointer is valid */
    if (splited_line == NULL)
    {
        return;
    }

    /* free every DynString in the array */
    for (i = 0; i < split_count; i++)
    {
        free_string(splited_line[i]);
    }

    free(splited_line);
}

/* the first pass on the .am file*/
/* for every line it checks the line the symbols and updates ic and dc*/
int first_pass(char *am_file, SymbolTable *symbol_table, ProgramData *program_data, MacroTable *macro_table)
{
    FILE *fp;
    char line[MAX_LINE_LEN];
    int line_number = 0;
    Label_type label_status;
    LineType line_type;
    int start_of_command_index = 0;
    DynString *curr_word;
    DynString **splited_line;
    int i, split_count;
    int symbol_flag = CODE_ATTR;
    int symbol_value = 0;
    ErrorTable errors = error_table_init();
    char *error_message;

    /* open .am file  and validate it*/
    fp = fopen(am_file, "r");

    if (am_file == NULL || symbol_table == NULL || program_data == NULL || fp == NULL)
    {
        printf("first pass error - invalid pointers \n");
        error_table_free(&errors);
        return 0;
    }

    /* initialize ic and dc  */
    program_data->dataSection.dc = 0;
    program_data->codeSection.ic = 100;

    /* read every line from the file */
    while (fgets(line, MAX_LINE_LEN, fp) != NULL)
    {
        start_of_command_index = 0;
        line_number++;

        /* skip empty lines and comments */
        if (empty_or_comment(line) == -1)
        {
            continue;
        }

        /* split the line to separate parts */
        splited_line = split_parse_line_by_non_empty(line, &split_count);

        /*first, check if label exists, and if so if its valid*/
        label_status = NO_LABEL;
        curr_word = splited_line[0];

        if (string_char_at(curr_word, -1) == ':')
        {
            label_status = GOOD_LABEL;
        }

        /* command starts after the label if one exists */
        start_of_command_index = (label_status == NO_LABEL) ? 0 : 1;

        if (start_of_command_index >= split_count)
        {
            error_table_add(&errors, line_number, ERR_COMMAND_UNKNOWN);
            free_splitted_line(splited_line, split_count);
            continue;
        }

        /* get command/ directive type */
        curr_word = splited_line[start_of_command_index];
        line_type = get_line_type((char *)curr_word->data);

        if (line_type == INVALID_LINE)
        {
            error_table_add(&errors, line_number, ERR_COMMAND_UNKNOWN);
            free_splitted_line(splited_line, split_count);
            continue;
        }
        /* validate and add label to the symbol table */
        if (label_status == GOOD_LABEL && line_type != ENTRY_DIRECTIVE && line_type != EXTERN_DIRECTIVE)
        {
            error_message = chek_label_name(splited_line[0], symbol_table, macro_table);

            if (error_message != NULL)
            {
                error_table_add(&errors, line_number, error_message);
                free_splitted_line(splited_line, split_count);
                continue;
            }

            /* data labels get the current dc */
            if (line_type == DB_DIRECTIVE || line_type == DH_DIRECTIVE || line_type == DW_DIRECTIVE || line_type == ASCIZ_DIRECTIVE)
            {
                symbol_flag = DATA_ATTR;
                symbol_value = program_data->dataSection.dc;
            }
            /* command labels get the current IC */
            else
            {
                symbol_flag = CODE_ATTR;
                symbol_value = program_data->codeSection.ic;
            }

            /* delete : from the label */
            slice_string(splited_line[0], 0, -1);

            if(symbol_table_add_row(symbol_table, splited_line[0]->data, symbol_value, symbol_flag) == -1) {
                error_table_add(&errors, line_number, ERR_SYMBOL_TABLE_MEM_ALLOC_FAIL);
                free_splitted_line(splited_line, split_count);
                error_table_print(&errors);
                error_table_free(&errors);
                return 0;
            }
        }
        /* handle r command */
        if (line_type == R_COMMAND)
        {
            commandData command;

            error_message = check_r_command(splited_line, split_count, start_of_command_index);

            if (error_message != NULL)
            {
                error_table_add(&errors, line_number, error_message);

                free_splitted_line(splited_line, split_count);

                continue;
            }

            command = encode_r_command(splited_line, start_of_command_index);

            if (!add_command_to_code_section(&program_data->codeSection, command))
            {
                error_table_add(&errors, line_number, "failed to add r command to code section");
                error_table_print(&errors);
                error_table_free(&errors);
                return 0;
            }
        }
        /* handle i command */
        else if (line_type == I_COMMAND)
        {
            commandData command;

            error_message = check_i_command(splited_line, split_count, start_of_command_index);

            if (error_message != NULL)
            {
                error_table_add(&errors, line_number, error_message);

                free_splitted_line(splited_line, split_count);

                continue;
            }

            command = encode_i_command(splited_line, start_of_command_index);

            if (!add_command_to_code_section(&program_data->codeSection, command))
            {
                error_table_add(&errors, line_number, "failed to add i command to code section");
                error_table_print(&errors);
                error_table_free(&errors);
                return 0;
            }
        }
        /* handle j command */
        else if (line_type == J_COMMAND)
        {
            commandData command;

            error_message = check_j_command(splited_line, split_count, start_of_command_index);

            if (error_message != NULL)
            {
                error_table_add(&errors, line_number, error_message);

                free_splitted_line(splited_line, split_count);

                continue;
            }

            command = encode_j_command(splited_line, start_of_command_index);

            if (!add_command_to_code_section(&program_data->codeSection, command))
            {
                error_table_add(&errors, line_number, "failed to add j command to code section");
                error_table_print(&errors);
                error_table_free(&errors);
                return 0;
            }
        }
        /* checks entry and extern */
        if (line_type == EXTERN_DIRECTIVE || line_type == ENTRY_DIRECTIVE)
        {
            error_message = check_entry_extern(splited_line, split_count, start_of_command_index);

            if (error_message != NULL)
            {
                error_table_add(&errors, line_number, error_message);
                free_splitted_line(splited_line, split_count);
                continue;
            }
        }

        /* handle db dh dw */
        if (line_type == DB_DIRECTIVE || line_type == DH_DIRECTIVE || line_type == DW_DIRECTIVE)
        {
            error_message = check_data_directive(splited_line, split_count, start_of_command_index, line_type);

            if (error_message != NULL)
            {
                error_table_add(&errors, line_number, error_message);

                free_splitted_line(splited_line, split_count);
                continue;
            }

            if (!encode_data(splited_line, start_of_command_index, split_count, &program_data->dataSection, line_type))
            {
                error_table_add(&errors, line_number, "failed to encode data to data section");
                error_table_print(&errors);
                error_table_free(&errors);
                return 0;
            }
        }

        /* handle asciz directive */
        if (line_type == ASCIZ_DIRECTIVE)
        {
            error_message = check_asciz_directive(line);

            if (error_message != NULL)
            {
                error_table_add(&errors, line_number, error_message);

                free_splitted_line(splited_line, split_count);
                continue;
            }

            if (!encode_data(splited_line, start_of_command_index, split_count, &program_data->dataSection, line_type))
            {
                error_table_add(&errors, line_number, "failed to encode asciz data to data section");
                error_table_print(&errors);
                error_table_free(&errors);
                return 0;
            }
        }
        /* add the extern symbol to symbol table */
        if (line_type == EXTERN_DIRECTIVE)
        {
            SymbolTableRow *existing_symbol;

            existing_symbol = symbol_table_find(symbol_table, splited_line[start_of_command_index + 1]->data);

            if (existing_symbol == NULL)
            {
                symbol_table_add_row(symbol_table, splited_line[start_of_command_index + 1]->data, 0, EXTERN_ATTR);
            }
            else if (!(existing_symbol->attribute & EXTERN_ATTR))
            {
                error_table_add(&errors, line_number, "this symbol already exist");
            }
        }

        update_counter(program_data, line_type, split_count, start_of_command_index);

        /* cleanup */
        free_splitted_line(splited_line, split_count);
    }

    fclose(fp);

    /* add the final ic value to all data symbols */
    for (i = 0; i < symbol_table->size; i++)
    {
        if (symbol_table->prows[i].attribute & DATA_ATTR)
        {
            symbol_table->prows[i].value += program_data->codeSection.ic;
        }
    }

    /* print errors if any were found */
    if (errors.size > 0)
    {
        error_table_print(&errors);
        error_table_free(&errors);

        return 0;
    }

    error_table_free(&errors);
    return 1;
}

/* the second pass on the .am file*/
int second_pass(char *am_file, SymbolTable *symbol_table, ProgramData *program_data)
{
    FILE *fp;
    char line[MAX_LINE_LEN];
    int i, split_count, start_of_command_index, cur_address;
    DynString **splited_line;
    DynString *curr_word;
    DynString *operand;
    SymbolTableRow *symbol;
    int line_number = 0;
    int code_index = 0;
    int command_index;
    int distance;
    ErrorTable errors = error_table_init();

    LineType line_type;
    uint32_t command;
    uint32_t value_bits;

    /*open the first pass outpot*/
    fp = fopen(am_file, "r");
    /**/
    /* check that the data for the second pass is valid */
    if (am_file == NULL || symbol_table == NULL || program_data == NULL || fp == NULL)
    {
        printf("second pass error- null data\n");
        error_table_free(&errors);
        return 0;
    }

    /*handle each line */
    while (fgets(line, MAX_LINE_LEN, fp) != NULL)
    {
        line_number++;

        /* skip empty lines and comments */
        if (empty_or_comment(line) == -1)
        {
            continue;
        }

        /* split line into words */
        splited_line = split_parse_line_by_non_empty(line, &split_count);
        if (splited_line == NULL)
        {
            fclose(fp);
            error_table_add(&errors, line_number, "splited line is null");
            error_table_print(&errors);
            error_table_free(&errors);
            return 0;
        }

        /* skip the label in the line  */
        start_of_command_index = 0;

        if (string_char_at(splited_line[0], -1) == ':')
        {
            start_of_command_index = 1;
        }

        if (start_of_command_index >= split_count)
        {
            error_table_add(&errors, line_number, ERR_COMMAND_UNKNOWN);

            free_splitted_line(splited_line, split_count);
            continue;
        }

        /* get the line type and handle each type */
        curr_word = splited_line[start_of_command_index];

        line_type = get_line_type(curr_word->data);

        /* handle entry line */
        if (line_type == ENTRY_DIRECTIVE)
        {
            symbol = symbol_table_find(symbol_table, splited_line[start_of_command_index + 1]->data);

            if (symbol != NULL)
            {
                /*check if the external symbol is also an entry*/
                if (symbol->attribute & EXTERN_ATTR)
                {
                    error_table_add(&errors, line_number, "symbol cant be entry and extern");
                }
                else
                {
                    symbol->attribute |= ENTRY_ATTR;
                }
            }
            else
            {
                error_table_add(&errors, line_number, "error symbol not found");
            }
        }
        /*i commands - if the command uses a label  we find the address  and calculate the distance from the command */
        else if (line_type == I_COMMAND)
        {
            command_index = -1;

            for (i = 0; i < I_COMMANDS_SIZE; i++)
            {
                if (!compare_to_char_arr(curr_word, i_commands[i]))
                {
                    command_index = i;
                    break;
                }
            }

            /* bne, beq, blt, bgt use a label */
            if (command_index >= 5 && command_index <= 8)
            {
                operand = splited_line[start_of_command_index + 3];

                symbol = symbol_table_find(symbol_table, operand->data);

                if (symbol != NULL)
                {
                    if (symbol->attribute & EXTERN_ATTR)
                    {
                        error_table_add(&errors, line_number, "external label cannot be used in this command");
                    }
                    else
                    {
                        cur_address = 100 + code_index * 4;
                        distance = symbol->value - cur_address;

                        if (distance < -32768 || distance > 32767)
                        {
                            error_table_add(&errors, line_number, ERR_NUMBER_OUT_OF_RANGE);
                        }
                        else
                        {
                            command = (uint32_t)program_data->codeSection.commands[code_index];
                            command &= 0xFFFF0000u;

                            value_bits = (uint32_t)distance & 0xFFFFu;
                            command |= value_bits;

                            program_data->codeSection.commands[code_index] = (commandData)command;
                        }
                    }
                }
                else
                {
                    error_table_add(&errors, line_number, "symbol not found ");
                }
            }
            code_index++;
        }

        /*j command */
        else if (line_type == J_COMMAND)
        {
            command_index = -1;

            for (i = 0; i < J_COMMANDS_SIZE; i++)
            {
                if (!compare_to_char_arr(curr_word, j_commands[i]))
                {
                    command_index = i;
                    break;
                }
            }
            if (command_index != 3)
            {
                operand = splited_line[start_of_command_index + 1];

                if (!(command_index == 0 && string_char_at(operand, 0) == '$'))
                {
                    symbol = symbol_table_find(symbol_table, operand->data);

                    if (symbol != NULL)
                    {
                        cur_address = 100 + code_index * 4;
                        if (symbol->attribute & EXTERN_ATTR)
                        {
                            symbol_table_add_row(symbol_table, operand->data, cur_address, EXTERN_ATTR);
                        }
                        else
                        {
                            command = (uint32_t)program_data->codeSection.commands[code_index];
                            command &= ~0x1FFFFFFu;
                            value_bits = (uint32_t)symbol->value & 0x1FFFFFFu;
                            command |= value_bits;

                            program_data->codeSection.commands[code_index] = (commandData)command;
                        }
                    }
                    else
                    {
                        error_table_add(&errors, line_number, "symbol not found");
                    }
                }
            }

            code_index++;
        }

        /* r command handeled in the first pass */
        else if (line_type == R_COMMAND)
        {
            code_index++;
        }

        free_splitted_line(splited_line, split_count);
    }
    fclose(fp);

    if (errors.size > 0)
    {
        error_table_print(&errors);
        error_table_free(&errors);
        return 0;
    }

    error_table_free(&errors);
    return 1;
}
