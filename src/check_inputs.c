#include "error_handle.h" 
#include "preproccessor.h"
#include "proccessor.h"
#include "check_inputs.h"


char *chek_label_name(DynString *label, SymbolTable *symbol_table, MacroTable *macro_table)
{
    char label_name[MAX_SYMBOL_LEN + 1];
    char *bad_label_name[] = {
        "add", "sub", "and", "or", "nor", "move", "mvhi", "mvlo", "addi", "subi", "andi", "ori", "nori",
        "bne", "beq", "blt", "bgt", "lb", "sb", "lw", "sw", "lh", "sh", "jmp", "la", "call", "hlt",
        "db", "dh", "dw", "asciz", "entry", "extern",
        "mcro", "mcroend"};

    int i;
    int safe_count;
    int label_len;

    label_len = (int)get_string_length(label) - 1;

    /*check if the label is too long */
    if (label_len > MAX_SYMBOL_LEN)
    {
        return ERR_LONG_LABEL;
    }

    /* check if the label start with a letter */
    if (!isalpha(string_char_at(label, 0)))
    {
        return ERR_BAD_LABEL;
    }

    /* check if the label rest is only letters or digits */
    for (i = 1; i < label_len; i++)
    {
        if (!isalnum(string_char_at(label, i)))
        {
            return ERR_BAD_LABEL;
        }
    }

    /* copy label without ':' */
    for (i = 0; i < label_len; i++)
    {
        label_name[i] = string_char_at(label, i);
    }

    label_name[label_len] = '\0';

    /* check reserved words */
    safe_count = sizeof(bad_label_name) / sizeof(bad_label_name[0]);

    for (i = 0; i < safe_count; i++)
    {
        if (strcmp(label_name, bad_label_name[i]) == 0)
        {
            return ERR_LABEL_SAVED;
        }
    }

    /* check if label already exists */
    if (symbol_table_find(symbol_table, label_name) != NULL)
    {
        return ERR_LABEL_EXIST;
    }

    if (macro_table_find_row(macro_table, label_name) != -1)
    {
        return "the label is a macro name";
    }

    return NULL;
}


char *check_register(DynString *operand)
{
    int i;
    int reg_num;
    int operand_length;

    if (operand == NULL)
    {
        return ERR_BAD_REGISTER;
    }

    operand_length = (int)get_string_length(operand);

    /* must contain '$' and at least one digit */
    if (operand_length < 2)
    {
        return ERR_BAD_REGISTER;
    }

    /* register must start with '$' */
    if (string_char_at(operand, 0) != '$')
    {
        return ERR_BAD_REGISTER;
    }

    reg_num = atoi(operand->data + 1);

    if (reg_num < 0 || reg_num > 31)
    {
        return ERR_BAD_REGISTER;
    }

    for (i = 1; i < operand_length; i++)
    {
        if (!isdigit(string_char_at(operand, i)))
        {
            return ERR_BAD_REGISTER;
        }
    }

    return NULL;
}

char *check_r_command(DynString **splited_line, int split_count, int command_indx_start)
{
    int cmd_index;
    int operand_count;
    int expected_operands;
    int i;
    char *error_message;

    cmd_index = -1;

    for (i = 0; i < R_COMMANDS_SIZE; i++)
    {
        if (!compare_to_char_arr(splited_line[command_indx_start], r_commands[i]))
        {
            cmd_index = i;
            break;
        }
    }

    expected_operands = (cmd_index < 5) ? 3 : 2;

    operand_count = split_count - command_indx_start - 1;

    if (operand_count < expected_operands)
    {
        return ERR_NOT_ENOUGH_OPEREND;
    }

    if (operand_count > expected_operands)
    {
        return ERR_TOO_MUCH_OPERANDS;
    }

    for (i = 1; i <= expected_operands; i++)
    {
        error_message = check_register(splited_line[command_indx_start + i]);

        if (error_message != NULL)
        {
            return error_message;
        }
    }

    return NULL;
}

char *check_i_command(DynString **splited_line, int split_count, int command_indx_start)
{
    int i;
    int cmd_index = -1;
    DynString *operand;
    int operand_count;
    int num;
    int len;
    int start = 0;
    char *error_message;

    /* find the command index */
    for (i = 0; i < I_COMMANDS_SIZE; i++)
    {
        if (!compare_to_char_arr(splited_line[command_indx_start], i_commands[i]))
        {
            cmd_index = i;
            break;
        }
    }

    /* all I commands have 3 operands */
    operand_count = split_count - command_indx_start - 1;

    if (operand_count < 3)
    {
        return ERR_NOT_ENOUGH_OPEREND;
    }

    if (operand_count > 3)
    {
        return ERR_TOO_MUCH_OPERANDS;
    }

    /* bne, beq, blt, bgt */
    if (cmd_index >= 5 && cmd_index <= 8)
    {
        error_message = check_register(splited_line[command_indx_start + 1]);

        if (error_message != NULL)
        {
            return error_message;
        }

        error_message = check_register(splited_line[command_indx_start + 2]);

        if (error_message != NULL)
        {
            return error_message;
        }

        /* check label name */
        operand = splited_line[command_indx_start + 3];
        len = (int)get_string_length(operand);

        if (len > MAX_SYMBOL_LEN)
        {
            return ERR_LONG_LABEL;
        }

        if (!isalpha(string_char_at(operand, 0)))
        {
            return ERR_BAD_LABEL;
        }

        for (i = 1; i < len; i++)
        {
            if (!isalnum(string_char_at(operand, i)))
            {
                return ERR_BAD_LABEL;
            }
        }
    }

    /* all other I commands */
    else
    {
        /* first operand must be register */
        error_message = check_register(splited_line[command_indx_start + 1]);

        if (error_message != NULL)
        {
            return error_message;
        }

        /* second operand must be a number */
        operand = splited_line[command_indx_start + 2];
        len = (int)get_string_length(operand);
        start = (string_char_at(operand, 0) == '-' || string_char_at(operand, 0) == '+') ? 1 : 0;

        if (start == len)
        {
            return ERR_BAD_NUMBER;
        }

        for (i = start; i < len; i++)
        {
            if (!isdigit(string_char_at(operand, i)))
            {
                return ERR_BAD_NUMBER;
            }
        }
        num = atoi(operand->data);

        if (num < -32768 || num > 32767)
        {
            return ERR_NUMBER_OUT_OF_RANGE;
        }

        /* third operand must be register */
        error_message = check_register(splited_line[command_indx_start + 3]);

        if (error_message != NULL)
        {
            return error_message;
        }
    }

    return NULL;
}

char *check_j_command(DynString **splited_line, int split_count, int command_indx_start)
{
    int i;
    int cmd_index = -1;
    int operand_count;
    int len;
    DynString *operand;
    char *error_message;

    /* find command index */
    for (i = 0; i < J_COMMANDS_SIZE; i++)
    {
        if (!compare_to_char_arr(splited_line[command_indx_start], j_commands[i]))
        {
            cmd_index = i;
            break;
        }
    }

    operand_count = split_count - command_indx_start - 1;

    /* hlt has no operands */
    if (cmd_index == 3)
    {
        if (operand_count > 0)
        {
            return ERR_TOO_MUCH_OPERANDS;
        }

        return NULL;
    }

    /* jmp, la, call must have one operand */
    if (operand_count < 1)
    {
        return ERR_NOT_ENOUGH_OPEREND;
    }

    if (operand_count > 1)
    {
        return ERR_TOO_MUCH_OPERANDS;
    }

    operand = splited_line[command_indx_start + 1];

    /* jmp can receive a register */
    if (cmd_index == 0 && string_char_at(operand, 0) == '$')
    {
        error_message = check_register(operand);

        if (error_message != NULL)
        {
            return error_message;
        }

        return NULL;
    }

    /* otherwise operand must be a label */
    len = (int)get_string_length(operand);

    if (len > MAX_SYMBOL_LEN)
    {
        return ERR_LONG_LABEL;
    }

    if (!isalpha(string_char_at(operand, 0)))
    {
        return ERR_BAD_LABEL;
    }

    for (i = 1; i < len; i++)
    {
        if (!isalnum(string_char_at(operand, i)))
        {
            return ERR_BAD_LABEL;
        }
    }

    return NULL;
}

char *check_data_directive(DynString **splited_line, int split_count, int command_indx_start, LineType line_type)
{
    int i;
    int j;
    int len;
    int start;
    long num;
    DynString *operand;

    if (split_count - command_indx_start - 1 < 1)
    {
        return ERR_NOT_ENOUGH_OPEREND;
    }

    for (i = command_indx_start + 1; i < split_count; i++)
    {
        operand = splited_line[i];
        len = (int)get_string_length(operand);

        start = (string_char_at(operand, 0) == '-' || string_char_at(operand, 0) == '+') ? 1 : 0;

        if (start == len)
        {
            return ERR_BAD_NUMBER;
        }

        for (j = start; j < len; j++)
        {
            if (!isdigit(string_char_at(operand, j)))
            {
                return ERR_BAD_NUMBER;
            }
        }

        num = strtol(operand->data, NULL, 10);

        if (line_type == DB_DIRECTIVE)
        {
            if (num < -128 || num > 127)
            {
                return ERR_NUMBER_OUT_OF_RANGE;
            }
        }
        else if (line_type == DH_DIRECTIVE)
        {
            if (num < -32768 || num > 32767)
            {
                return ERR_NUMBER_OUT_OF_RANGE;
            }
        }
        else if (line_type == DW_DIRECTIVE)
        {
            if (num < -2147483648L || num > 2147483647L)
            {
                return ERR_NUMBER_OUT_OF_RANGE;
            }
        }
    }

    return NULL;
}

char *check_entry_extern(DynString **splited_line, int split_count, int command_indx_start)
{
    int i;
    int len;
    int operand_count;
    int safe_count;
    DynString *operand;

    char *bad_label_name[] = {
        "add", "sub", "and", "or", "nor", "move", "mvhi", "mvlo",
        "addi", "subi", "andi", "ori", "nori",
        "bne", "beq", "blt", "bgt",
        "lb", "sb", "lw", "sw", "lh", "sh",
        "jmp", "la", "call", "hlt",
        "db", "dh", "dw", "asciz", "entry", "extern",
        "mcro", "mcroend"};

    operand_count = split_count - command_indx_start - 1;

    if (operand_count < 1)
    {
        return ERR_NOT_ENOUGH_OPEREND;
    }

    if (operand_count > 1)
    {
        return ERR_TOO_MUCH_OPERANDS;
    }

    operand = splited_line[command_indx_start + 1];
    len = (int)get_string_length(operand);

    if (len > MAX_SYMBOL_LEN)
    {
        return ERR_LONG_LABEL;
    }

    if (!isalpha(string_char_at(operand, 0)))
    {
        return ERR_BAD_LABEL;
    }

    for (i = 1; i < len; i++)
    {
        if (!isalnum(string_char_at(operand, i)))
        {
            return ERR_BAD_LABEL;
        }
    }

    /* check reserved words */
    safe_count = sizeof(bad_label_name) / sizeof(bad_label_name[0]);

    for (i = 0; i < safe_count; i++)
    {
        if (strcmp(operand->data, bad_label_name[i]) == 0)
        {
            return ERR_LABEL_SAVED;
        }
    }

    return NULL;
}

char *check_asciz_directive(char *line)
{
    char *start;
    char *end;
    char *p;

    start = strstr(line, ".asciz");

    if (start == NULL)
    {
        return ERR_BAD_STRING;
    }

    start += strlen(".asciz");

    /* skip spaces */
    while (*start == ' ' || *start == '\t')
    {
        start++;
    }

    /* string must start with " */
    if (*start != '"')
    {
        return ERR_BAD_STRING;
    }

    start++;

    /* find closing " */
    end = strchr(start, '"');

    if (end == NULL)
    {
        return ERR_BAD_STRING;
    }

    for (p = start; p < end; p++)
    {
        if (!isprint((unsigned char)*p))
        {
            return ERR_BAD_STRING;
        }
    }
    end++;

    /* only spaces are allowed after the string */
    while (*end == ' ' || *end == '\t')
    {
        end++;
    }

    if (*end != '\n' && *end != '\0')
    {
        return ERR_TOO_MUCH_OPERANDS;
    }

    return NULL;
}
