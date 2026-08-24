#ifndef PROGRAM_DATA_H
#define PROGRAM_DATA_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dynamic_string.h"
#include "preproccessor.h"

typedef int32_t commandData;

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
ProgramData program_data_init();
void print_prog_data(ProgramData *program_data);
void print_command_data(commandData *commands, size_t size);
void program_data_free(ProgramData *program_data);
void print_command_binary(commandData command);

#endif