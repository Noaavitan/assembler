#include "preproccessor.h"

/*1. קלט קובץ .as */
/*2. מבנה נתונים לשמור בו את המאקרואים - טבלה */
/*3.פונקציית חיפוש בתוך הטבלה הזו */
/*4. העיבוד קלטים מהמשתמש */
/*5. הבחנה בשגיאות - ארוך מידי או מאקרו הנחיה או הוראה */
/*6. החלפה של המאקרו הטקסטים שלהם */
/* קובץ פלט למעבר הראשון*/


int pre_process(char *file_path)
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
        pre_process_line(line);
    }
    fclose(fp);
    return 0;
}

int pre_process_line(char *line){
    return 0;
}
