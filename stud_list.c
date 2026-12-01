#include <stdio.h>
#include <stdlib.h>
#include "student.h"

void delete_all_students(void)
{
    Student *p = head, *next;
    while (p) {
        next = p->next;
        free(p);
        p = next;
    }
    head = NULL;
    printf("All student records deleted from memory.\n");
}

void reverse_students(void)
{
    Student *previous = NULL, *current = head, *next;
    while (current) {
        next = current->next;
        current->next = previous;
        previous = current;
        current = next;
    }
    head = previous;
    printf("Student list reversed.\n");
}

void free_all_students(void)
{
    Student *p = head, *next;
    while (p) {
        next = p->next;
        free(p);
        p = next;
    }
    head = NULL;
}
