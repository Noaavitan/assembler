#include "preproccessor.h"

ProgramData *pre_process(ProgramData *program_data)
{
    /*todo page 43*/
}
void print_prog_data(ProgramData *program_data)
{
    commandData *ds_data = program_data->dataSection.commands;
    commandData *cs_data = program_data->codeSection.commands;
    printf("---------prog data----------\n");
    printf("data section:\n");
    printf(" -ic %d\n", program_data->dataSection.ic);
    printf(" -commands ");
    print_command_data(ds_data, 3);

    printf("\ncode section:\n");
    printf(" -ic %d\n", program_data->codeSection.ic);
    printf(" -size %ld\n", program_data->codeSection.size);
    printf(" -commands ");
    print_command_data(cs_data, program_data->codeSection.size);
    printf("-----------------------------\n");
}

void print_command_data(commandData *commands, size_t size)
{
    int i;
    printf("(%ld)[", size);
    for (i = 0; i < size; i++)
    {
        printf("%d, ", commands[i]);
    }
    printf("]\n");
}

void table_add_row(Table *table, SymbolName *name, int value, int attribute)
{
    int i;
    size_t curr_size = table->size;
    SymbolTableRow *new_rows;
    SymbolTableRow *old_rows = table->prows;

    /* malloc new_rows*/
    new_rows = malloc((curr_size + 1) * sizeof(SymbolTableRow));

    /*move elements from ols_rows to new_rows (including the new row at the end)*/
    for (i = 0; i < curr_size; i++)
    {
        new_rows[i].name = old_rows[i].name;
        new_rows[i].attribute = old_rows[i].attribute;
        new_rows[i].value = old_rows[i].value;
    }
    new_rows[curr_size].name = name;
    new_rows[curr_size].value = value;
    new_rows[curr_size].attribute = attribute;
    /*update size*/
    table->size +=1;

    /*delete old_rows*/
    free_table(table);
    table->prows = new_rows;
}

void print_table_row(SymbolTableRow *row)
{
    printf("   %s   |   %d   |   %d   |\n", row->name, row->attribute, row->value);
}
void print_table(Table *table)
{
    int i;
    printf("---------------symbol table---------------\n");
    printf("size: (%ld)\n", table->size);
    printf("|   name   |   attribute   |   value   |\n");
    for (i = 0; i < table->size; i++)
    {
        print_table_row(&table->prows[i]);
    }
    printf("\n-----------------------------------------\n");


}

void free_table(Table *table){
    free(table->prows);
    table->prows = NULL;
}
