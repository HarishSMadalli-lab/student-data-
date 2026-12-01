#include <stdio.h>
#include "student.h"

void show_students(void)
{
    Student *p;
    if (!head) {
        printf("No student records available.\n");
        return;
    }
    printf("\n---------------------------------------------------------------\n");
    printf("%-10s %-30s %s\n", "Roll No.", "Name", "Percentage");
    printf("---------------------------------------------------------------\n");
    for (p = head; p; p = p->next)
        printf("%-10d %-30s %8.2f\n", p->rollno, p->name, p->percentage);
    printf("---------------------------------------------------------------\n");
}
