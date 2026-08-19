
#ifndef DYNAMIC_STRING_H
#define DYNAMIC_STRING_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    char *data;
    size_t length;
    size_t capacity;
} DynString;

DynString *string_init();

DynString *string_init_fron_char_arr(char *c);

void free_string(DynString *str);

void clear_string(DynString *str);

int reserve_string(DynString *str, size_t min_capacity);

int assign_string(DynString *str, char *text);

int append_string(DynString *str, char *text);

int append_char_to_string(DynString *str, char character);

char string_char_at(DynString *str, int i);

size_t get_string_length(DynString *str);

char *get_string_as_char_arr(DynString *str);

void print_string(DynString *str);

int compare_to_char_arr(DynString *str, const char *c);

void slice_string(DynString *str, int start, int end);

DynString **split_string(DynString *str, char *delimiters, int *count);

#endif