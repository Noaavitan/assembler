#include "error_handle.h"

/*create empty error table*/
ErrorTable error_table_init()
{
    ErrorTable error_table;

    error_table.prows = NULL;
    error_table.size = 0;

    return error_table;
}

/*add new error to error table*/
int error_table_add(ErrorTable *error_table, int line_number, char *err_message)
{
    DynString *error_message;
    ErrorRow *new_rows;
    ErrorRow *old_rows;
    size_t i;

    /* check if the pointers are valid */
    if (error_table == NULL || err_message == NULL)
    {
        return -1;
    }

    /* create error message with dynstring*/
    error_message = string_init();

    if (error_message == NULL)
    {
        return -1;
    }

    /* save the error message */
    if (set_string(error_message, err_message)==-1)
    {
        free_string(error_message);
        return -1;
    }

    old_rows = error_table->prows;

    /* allocate a new array with the space for error */
    new_rows = malloc((error_table->size + 1) * sizeof(ErrorRow));

    if (new_rows == NULL)
    {
        free_string(error_message);
        return -1;
    }

    /* copy the old errors for the new array */
    for (i = 0; i < error_table->size; i++)
    {
        new_rows[i] = old_rows[i];
    }

    /* add the new error */
    new_rows[error_table->size].line_number = line_number;
    new_rows[error_table->size].error_msg = error_message;

    free(old_rows);
    error_table->prows = new_rows;
    error_table->size++;

    return 0;
}

/*print all of the errors in the error table*/
void error_table_print(ErrorTable *error_table)
{
    size_t i;

    if (error_table == NULL)
    {
        return;
    }

    for (i = 0; i < error_table->size; i++)
    {
        printf("error in line: %d the error is:", error_table->prows[i].line_number);
        print_string(error_table->prows[i].error_msg);
        printf("\n");
    }
}

/* free the error table memory*/
void error_table_free(ErrorTable *error_table)
{
    size_t i;

    if (error_table == NULL)
    {
        return;
    }

    for (i = 0; i < error_table->size; i++)
    {
        free_string(error_table->prows[i].error_msg);
    }

    free(error_table->prows);

    error_table->prows = NULL;
    error_table->size = 0;
}