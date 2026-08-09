#include "proccessor.h"

void symbol_table_print_prog_data(ProgramData *program_data)
{
    commandData *ds_data = program_data->dataSection.commands;
    commandData *cs_data = program_data->codeSection.commands;
    printf("---------prog data----------\n");
    printf("data section:\n");
    printf(" -ic %d\n", program_data->dataSection.ic);
    printf(" -commands ");
    symbol_table_print_command_data(ds_data, 3);

    printf("\ncode section:\n");
    printf(" -ic %d\n", program_data->codeSection.ic);
    printf(" -size %ld\n", program_data->codeSection.size);
    printf(" -commands ");
    symbol_table_print_command_data(cs_data, program_data->codeSection.size);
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
    printf("   %s   |   %d   |   %d   |\n", row->name, row->attribute, row->value);
}
void symbol_table_print(SymbolTable *table)
{
    int i;
    printf("---------------symbol table---------------\n");
    printf("size: (%ld)\n", table->size);
    printf("|   name   |   attribute   |   value   |\n");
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

int first_pass(char *am_file, SymbolTable *symbol_table, ProgramData *program_data)
{
    FILE *fp;
    char line[MAX_LINE_LEN];
    int line_number = 0;
    fp = fopen(am_file, "r");

    if (am_file == NULL || symbol_table == NULL || program_data == NULL || fp == NULL)
    {
        printf("first pass error\n");
        return 0;
    }

    program_data->dataSection.ic = 0;
    program_data->codeSection.ic = 100;


    while (fgets(line, MAX_LINE_LEN, fp) != NULL)
    {
        line_number++;

        
    }


}