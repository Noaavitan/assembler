#include "program_data.h"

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
