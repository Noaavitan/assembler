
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

/*create an empty dynstring, return a pointer on success and null if fails*/
DynString *string_init();

/*check if the string have enough memory and if not it multiply it by 2 until it fits */
int reserve_string(DynString *str, size_t min_capacity);

/*replace the string in dynstring to a new string*/
int set_string(DynString *str, char *text);

/*creates a new dynstring from a given char array*/
DynString *string_init_fron_char_arr(char *c);

/*appending text to the end of a given dynstring */
int append_string(DynString *str, char *text);

/*appending one char to the end of a given dynstring */
int append_char_to_string(DynString *str, char character);

/* returns the character at index in the dynstring , hendle negative index from the end of the string */
char string_char_at(DynString *str, int i);

/*get the string length*/
size_t get_string_length(DynString *str);

/*return the dynstring string */
char *get_string_as_char_arr(DynString *str);

/*print the dynstring string */
void print_string(DynString *str);

/*compares a dynstring with a regular char array*/
int compare_to_char_arr(DynString *str, const char *c);

/* free the string memory*/
void free_string(DynString *str);

/* keeps only part of the dynstring from start to end index , if the end is negative it count from the end of the string */
void slice_string(DynString *str, int start, int end);

/*split the dynstring into separate strings according to chars_to_split*/
DynString **split_string(DynString *str, char *chars_to_split, int *count);
#endif