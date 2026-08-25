#ifndef PROGRAM_DATA_H
#define PROGRAM_DATA_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dynamic_string.h"
#include "preproccessor.h"

typedef int32_t commandData;
/* strucאs that hold program code and data */
typedef struct
{
    int ic;
    commandData *commands;
    size_t size;
} CodeSection;

typedef struct
{
    int dc;
    commandData *commands;
    size_t size;
} DataSection;

typedef struct
{
    DataSection dataSection;
    CodeSection codeSection;
} ProgramData;

/* program data functions */
/* create empty program data*/
ProgramData program_data_init();

/* print the program data*/
void print_prog_data(ProgramData *program_data);

/* print the commands  in binary*/
void print_command_data(commandData *commands, size_t size);

/*frees the memory used by program data*/
void program_data_free(ProgramData *program_data);

/*prints  command in binary */
void print_command_binary(commandData command);

#endif