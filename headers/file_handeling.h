#ifndef FILE_HANDELING_H
#define FILE_HANDELING_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "proccessor.h"
#include "preproccessor.h"
#include "dynamic_string.h"


/* creates a new file name with the given extension */
char *create_file_extension(const char *file_name, const char *ext);

/* creates the object file */
int create_object_file(char *file_name, ProgramData *program_data);

/* creates the extern file if external symbols were used */
int create_extern_file(char *file_name, SymbolTable *symbol_table);

/* creates the entry file if entry symbols exist */
int create_entry_file(char *file_name, SymbolTable *symbol_table);

#endif