#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "student.h"

static void delete_by_roll(int roll)
{
    Student *p = head, *prev = NULL;
    while (p && p->rollno != roll) { prev = p; p = p->next; }
    if (!p) { printf("Record with roll number %d not found.\n", roll); return; }
    if (prev) prev->next = p->next;
    else head = p->next;
    free(p);
    printf("Record deleted successfully.\n");
}

void delete_student(void)
{
    char choice[20], line[128], name[NAME_LEN];
    int roll, matches = 0;
    Student *p;

    if (!head) { printf("No records to delete.\n"); return; }
    printf("R/r : Delete by roll number\nN/n : Delete by name\nChoice: ");
    if (!fgets(choice, sizeof choice, stdin)) return;

    if (tolower((unsigned char)choice[0]) == 'r') {
        printf("Enter roll number: ");
        if (!fgets(line, sizeof line, stdin)) return;
        roll = atoi(line);
        if (roll <= 0) { printf("Roll number must be positive.\n"); return; }
        delete_by_roll(roll);
    } else if (tolower((unsigned char)choice[0]) == 'n') {
        printf("Enter name: ");
        if (!fgets(name, sizeof name, stdin)) return;
        name[strcspn(name, "\n")] = '\0';
        for (p = head; p; p = p->next)
            if (strcmp(p->name, name) == 0) {
                printf("Roll No: %d  Name: %s\n", p->rollno, p->name);
                matches++;
            }
        if (!matches) { printf("No matching name found.\n"); return; }
        printf("Enter roll number of the record to delete: ");
        if (!fgets(line, sizeof line, stdin)) return;
        roll = atoi(line);
        p = head;
        while (p && !(p->rollno == roll && strcmp(p->name, name) == 0))
            p = p->next;
        if (p) delete_by_roll(roll);
        else printf("Selected record does not match the entered name.\n");
    } else printf("Invalid choice.\n");
}
