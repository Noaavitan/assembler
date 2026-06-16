#include "preproccessor.h"

ProgramData *pre_process(char *file_path)
{
    FILE *fp = fopen("input.txt", "r");
    char line[MAX_LINE_LEN];

    if (fp == NULL)
    {
        printf("cannot open file\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LEN, fp) != NULL)
    {
        pre_process_line(fp);
    }
    fclose(fp);
}

void pre_process_line(char *line){
    
}
