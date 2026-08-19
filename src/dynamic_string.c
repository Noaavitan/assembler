#include "dynamic_string.h"

#include <stdlib.h>
#include <string.h>

#define INITIAL_STRING_SIZE 16

DynString *string_init()
{
    DynString *str;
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

    str->data[0] = '\0';
    str->length = 0;
    str->capacity = INITIAL_STRING_SIZE;

    return str;
}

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

    if (!assign_string(str, c))
    {
        free_string(str);
        return NULL;
    }

    return str;
}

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

void clear_string(DynString *str)
{
    if (str == NULL || str->data == NULL)
    {
        return;
    }

    str->length = 0;
    str->data[0] = '\0';
}

int reserve_string(DynString *str, size_t min_capacity)
{
    size_t new_capacity;
    char *new_data;

    if (str == NULL)
    {
        return 0;
    }

    if (min_capacity <= str->capacity)
    {
        return 1;
    }

    new_capacity = str->capacity;

    if (new_capacity == 0)
    {
        new_capacity = INITIAL_STRING_SIZE;
    }

    while (new_capacity < min_capacity)
    {
        if (new_capacity > (size_t)-1 / 2)
        {
            new_capacity = min_capacity;
            break;
        }

        new_capacity *= 2;
    }

    new_data = realloc(str->data, new_capacity);

    if (new_data == NULL)
    {
        return 0;
    }

    str->data = new_data;
    str->capacity = new_capacity;

    return 1;
}

int assign_string(DynString *str, char *text)
{
    size_t text_length;

    if (str == NULL || text == NULL)
    {
        return 0;
    }

    if (text == str->data)
    {
        return 1;
    }

    text_length = strlen(text);

    if (!reserve_string(str, text_length + 1))
    {
        return 0;
    }

    memcpy(str->data, text, text_length + 1);
    str->length = text_length;

    return 1;
}

int append_string(DynString *str, char *text)
{
    size_t text_length;
    size_t required_capacity;
    char *temporary_copy;

    if (str == NULL || text == NULL)
    {
        return 0;
    }

    if (text[0] == '\0')
    {
        return 1;
    }

    temporary_copy = NULL;
    text_length = strlen(text);

    if (text == str->data)
    {
        temporary_copy = malloc(text_length + 1);

        if (temporary_copy == NULL)
        {
            return 0;
        }

        memcpy(temporary_copy, text, text_length + 1);
        text = temporary_copy;
    }

    if (text_length > (size_t)-1 - str->length - 1)
    {
        free(temporary_copy);
        return 0;
    }

    required_capacity = str->length + text_length + 1;

    if (!reserve_string(str, required_capacity))
    {
        free(temporary_copy);
        return 0;
    }

    memcpy(
        str->data + str->length,
        text,
        text_length + 1);

    str->length += text_length;

    free(temporary_copy);

    return 1;
}

int append_char_to_string(DynString *str, char character)
{
    size_t required_capacity;

    if (str == NULL)
    {
        return 0;
    }

    if (str->length > (size_t)-1 - 2)
    {
        return 0;
    }

    required_capacity = str->length + 2;

    if (!reserve_string(str, required_capacity))
    {
        return 0;
    }

    str->data[str->length] = character;
    str->length++;

    str->data[str->length] = '\0';

    return 1;
}

char string_char_at(DynString *str, int i)
{
    int index;

    if (str == NULL || str->data == NULL)
    {
        return '\0';
    }

    if (i < 0)
    {
        index = (int)str->length + i;
    }
    else
    {
        index = i;
    }

    if (index < 0 || index >= (int)str->length)
    {
        return '\0';
    }

    return str->data[index];
}

size_t get_string_length(DynString *str)
{
    if (str == NULL)
    {
        return 0;
    }

    return str->length;
}

char *get_string_as_char_arr(DynString *str)
{
    if (str == NULL || str->data == NULL)
    {
        return "";
    }

    return str->data;
}

void print_string(DynString *str)
{
    if (str == NULL || str->data == NULL)
    {
        return;
    }

    printf("%s", str->data);
}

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

void slice_string(DynString *str, int start, int end)
{
    int length;
    int new_size;
    int i;
    length = get_string_length(str);

    if (end < 0)
    {
        end = length + end;
    }

    if (start < 0 || start > length || end < start || end > length)
    {
        return;
    }

    new_size = end - start;

    for (i = 0; i < new_size; i++)
    {
        str->data[i] = str->data[start + i];
    }
    str->data[new_size] = '\0';
    str->length = new_size;
}

DynString **split_string(DynString *str, char *delimiters, int *count)
{
    DynString **result;
    DynString *curr_str;
    int word_count, word_index, in_word, i, j;

    if (str->data == NULL || delimiters == NULL || count == NULL)
    {
        return NULL;
    }

    *count = 0;

    /* First pass: count elements */
    word_count = 0;
    in_word = 0;

    for (i = 0; str->data[i] != '\0'; i++)
    {
        if (strchr(delimiters, str->data[i]) == NULL)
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

    result = calloc(word_count, sizeof(*result));

    if (result == NULL)
    {
        return NULL;
    }

    /* Second pass: build elements */
    word_index = 0;
    curr_str = NULL;

    for (i = 0; str->data[i] != '\0'; i++)
    {
        if (strchr(delimiters, str->data[i]) == NULL)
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

            if (!append_char_to_string(curr_str, str->data[i]))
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