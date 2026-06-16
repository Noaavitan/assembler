#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 1024

ProgramData *pre_process(char *file_path);
void pre_process_line(char *line);