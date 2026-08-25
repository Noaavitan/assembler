#include "dynamic_string.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_STRING_SIZE 16

/*create an empty dynstring, return a pointer on success and null if fails*/
DynString *string_init()
{
    DynString *str;

    /* allocate memory to the DynString struct */
    str = malloc(sizeof(*str));

    if (str == NULL)
    {
        return NULL;
    }
    str->data = malloc(INITIAL_STRING_SIZE);
    if (str->data == NULL)
    {
        free(str);
        return NULL;
    }

    /* initiate string as an empty string */
    str->data[0] = '\0';
    str->length = 0;
    str->capacity = INITIAL_STRING_SIZE;

    return str;
}

/*check if the string have enough memory and if not it multiply it by 2 until it fits */
int reserve_string(DynString *str, size_t min_capacity)
{
    size_t new_capacity;
    char *new_str_data;

    if (str == NULL)
    {
        return -1;
    }
    new_capacity = str->capacity;

    if (min_capacity <= str->capacity)
    {
        return 0;
    }

    while (new_capacity < min_capacity)
    {
        new_capacity *= 2;
    }

    new_str_data = realloc(str->data, new_capacity);
    if (new_str_data == NULL)
    {
        return -1;
    }

    str->data = new_str_data;
    str->capacity = new_capacity;

    return 0;
}

/*replace the string in dynstring to a new string*/
int set_string(DynString *str, char *text)
{
    size_t text_len;

    if (str == NULL || text == NULL)
    {
        return -1;
    }

    text_len = strlen(text);

    /* check if there is enough memory */
    if (reserve_string(str, text_len + 1) == -1)
    {
        return -1;
    }

    /* copy the new text and update the length  into the dynstring struct*/
    strcpy(str->data, text);
    str->length = text_len;

    return 0;
}

/*creates a new dynstring from a given char array*/
DynString *string_init_fron_char_arr(char *c)
{
    DynString *str;

    if (c == NULL)
    {
        return NULL;
    }

    str = string_init();
    if (str == NULL)
    {
        return NULL;
    }

    /* put the input text inside dyntring*/
    if (set_string(str, c) == -1)
    {
        free_string(str);
        return NULL;
    }

    return str;
}

/*appending text to the end of a given dynstring */
int append_string(DynString *str, char *text)
{
    size_t text_len;
    size_t new_text_len;

    if (str == NULL || text == NULL)
    {
        return -1;
    }

    text_len = strlen(text);
    new_text_len = str->length + text_len;

    if (reserve_string(str, new_text_len + 1) == -1)
    {
        return -1;
    }

    /*adding the text and length to dynstring */
    strcpy(str->data + str->length, text);
    str->length = new_text_len;

    return 0;
}

/*appending one char to the end of a given dynstring */
int append_char_to_string(DynString *str, char character)
{
    size_t new_size;

    if (str == NULL)
    {
        return -1;
    }

    /* calculate the space needed for new character and \0 */
    new_size = str->length + 2;

    /* check if  there is enough memory */
    if (reserve_string(str, new_size) == -1)
    {
        return -1;
    }

    /* add the character to the end of the string */
    str->data[str->length] = character;

    str->length++;
    str->data[str->length] = '\0';

    return 0;
}

/* returns the character at index in the dynstring , hendle negative index from the end of the string */
char string_char_at(DynString *str, int i)
{
    int index;

    if (str == NULL || str->data == NULL)
    {
        return '\0';
    }

    /* if the index is negative count from the end */

    index = (i < 0) ? (int)str->length + i : i;

    /* check if the index is inside the string */
    if (index < 0 || index >= (int)str->length)
    {
        return '\0';
    }

    return str->data[index];
}

/*get the string length*/
size_t get_string_length(DynString *str)
{
    if (str == NULL)
    {
        return 0;
    }

    return str->length;
}

/*return the dynstring string */
char *get_string_as_char_arr(DynString *str)
{
    if (str == NULL || str->data == NULL)
    {
        return "";
    }

    return str->data;
}

/*print the dynstring string */
void print_string(DynString *str)
{
    if (str == NULL || str->data == NULL)
    {
        return;
    }

    printf("%s", str->data);
}

/*compares a dynstring with a regular char arr*/
int compare_to_char_arr(DynString *str, const char *c)
{
    if (str == NULL || str->data == NULL)
    {
        return c == NULL ? 0 : -1;
    }

    if (c == NULL)
    {
        return 1;
    }

    return strcmp(str->data, c);
}

/* free the string memory*/
void free_string(DynString *str)
{
    if (str == NULL)
    {
        return;
    }

    free(str->data);
    str->data = NULL;

    free(str);
}

/* keeps only part of the dynstring from start  to end index, if the end is negative it count from the end of the string */
void slice_string(DynString *str, int start, int end)
{
    int length;
    int new_size;
    int i;
    length = get_string_length(str);

    if (str == NULL || str->data == NULL)
    {
        return;
    }

    /* if end is negative it count it from the end */
    if (end < 0)
    {
        end = length + end;
    }

    /* check if the indexs are valid */
    if (start < 0 || start > length || end < start || end > length)
    {
        return;
    }

    new_size = end - start;

    /* move the wanted character to start */
    for (i = 0; i < new_size; i++)
    {
        str->data[i] = str->data[start + i];
    }

    str->data[new_size] = '\0';
    str->length = new_size;
}

/*split  the dynstring into separate strings according to chars_to_split*/
DynString **split_string(DynString *str, char *chars_to_split, int *count)
{
    DynString **result;
    DynString *curr_str;
    int word_count, word_index, in_word, i, j;

    if (str == NULL ||str->data == NULL || chars_to_split == NULL || count == NULL)
    {
        return NULL;
    }

    *count = 0;

    /* count words between chars_to_split */

    word_count = 0;
    in_word = 0;

    for (i = 0; str->data[i] != '\0'; i++)
    {
        if (strchr(chars_to_split, str->data[i]) == NULL)
        {
            if (!in_word)
            {
                word_count++;
                in_word = 1;
            }
        }
        else
        {
            in_word = 0;
        }
    }

    if (word_count == 0)
    {
        return NULL;
    }

    /* allocate an array for all the words */
    result = calloc(word_count, sizeof(*result));

    if (result == NULL)
    {
        return NULL;
    }

    /* build elements */
    word_index = 0;
    curr_str = NULL;

    for (i = 0; str->data[i] != '\0'; i++)
    {
        if (strchr(chars_to_split, str->data[i]) == NULL)
        {
            if (curr_str == NULL)
            {
                curr_str = string_init();

                if (curr_str == NULL)
                {
                    for (j = 0; j < word_index; j++)
                    {
                        free_string(result[j]);
                    }

                    free(result);
                    return NULL;
                }
            }

            /* try to add the current char to the word */
            if (append_char_to_string(curr_str, str->data[i]) == -1)
            {
                free_string(curr_str);

                for (j = 0; j < word_index; j++)
                {
                    free_string(result[j]);
                }

                free(result);
                return NULL;
            }
        }
        else if (curr_str != NULL)
        {
            /* end of the word */
            result[word_index] = curr_str;
            word_index++;
            curr_str = NULL;
        }
    }

    /* add final element */
    if (curr_str != NULL)
    {
        result[word_index] = curr_str;
        word_index++;
    }

    *count = word_index;

    return result;
}