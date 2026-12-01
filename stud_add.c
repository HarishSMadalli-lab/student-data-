#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "student.h"

static int roll_exists(int roll)
{
    Student *p;
    for (p = head; p; p = p->next)
        if (p->rollno == roll) return 1;
    return 0;
}

void add_student(void)
{
    Student *node, *p;
    char line[128], name[NAME_LEN];
    int roll = 1;
    float percentage;
    char *end;

    while (roll_exists(roll)) roll++;
    node = (Student *)malloc(sizeof(Student));
    if (!node) {
        printf("Memory allocation failed.\n");
        return;
    }

    printf("Enter student name: ");
    if (!fgets(name, sizeof name, stdin)) { free(node); return; }
    name[strcspn(name, "\n")] = '\0';
    if (name[0] == '\0') {
        printf("Name cannot be empty.\n");
        free(node);
        return;
    }

    printf("Enter percentage (0-100): ");
    if (!fgets(line, sizeof line, stdin)) { free(node); return; }
    percentage = strtof(line, &end);
    if (end == line || percentage < 0.0f || percentage > 100.0f) {
        printf("Invalid percentage. Enter a value from 0 to 100.\n");
        free(node);
        return;
    }

    node->rollno = roll;
    strcpy(node->name, name);
    node->percentage = percentage;
    node->next = NULL;

    if (!head) head = node;
    else {
        for (p = head; p->next; p = p->next) {}
        p->next = node;
    }
    printf("Student record added successfully. Assigned roll number: %d\n", roll);
}
