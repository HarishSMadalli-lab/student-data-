#include <stdio.h>
#include <stdlib.h>
#include "student.h"

typedef struct {
    int rollno;
    char name[NAME_LEN];
    float percentage;
} StudentDisk;

void save_students(void)
{
    FILE *fp = fopen(DATA_FILE, "wb");
    Student *p;
    StudentDisk record;
    if (!fp) { perror("Unable to open student.dat for saving"); return; }

    for (p = head; p; p = p->next) {
        record.rollno = p->rollno;
        snprintf(record.name, sizeof record.name, "%s", p->name);
        record.percentage = p->percentage;
        if (fwrite(&record, sizeof record, 1, fp) != 1) {
            printf("Error while writing student records.\n");
            fclose(fp);
            return;
        }
    }
    fclose(fp);
    printf("Records saved successfully to %s.\n", DATA_FILE);
}

void load_students(void)
{
    FILE *fp = fopen(DATA_FILE, "rb");
    StudentDisk record;
    Student *node, *tail = NULL;
    if (!fp) return;

    while (fread(&record, sizeof record, 1, fp) == 1) {
        if (record.rollno <= 0 || record.name[0] == '\0' ||
            record.percentage < 0.0f || record.percentage > 100.0f)
            continue;
        node = (Student *)malloc(sizeof(Student));
        if (!node) {
            printf("Memory allocation failed while loading records.\n");
            break;
        }
        node->rollno = record.rollno;
        record.name[NAME_LEN - 1] = '\0';
        snprintf(node->name, sizeof node->name, "%s", record.name);
        node->percentage = record.percentage;
        node->next = NULL;
        if (!head) head = node;
        else tail->next = node;
        tail = node;
    }
    fclose(fp);
}
