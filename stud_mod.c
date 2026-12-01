#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "student.h"

static void update_record(Student *p)
{
    char line[128], name[NAME_LEN];
    float value;
    char *end;

    printf("Current: Roll No: %d, Name: %s, Percentage: %.2f\n",
           p->rollno, p->name, p->percentage);
    printf("Enter updated name: ");
    if (!fgets(name, sizeof name, stdin)) return;
    name[strcspn(name, "\n")] = '\0';
    if (name[0] == '\0') { printf("Name cannot be empty.\n"); return; }
    printf("Enter updated percentage (0-100): ");
    if (!fgets(line, sizeof line, stdin)) return;
    value = strtof(line, &end);
    if (end == line || value < 0.0f || value > 100.0f) {
        printf("Invalid percentage.\n"); return;
    }
    strcpy(p->name, name);
    p->percentage = value;
    printf("Record modified successfully.\n");
}

void modify_student(void)
{
    char choice[20], line[128], name[NAME_LEN];
    int roll, matches = 0;
    float percentage;
    char *end;
    Student *p, *selected = NULL;

    if (!head) { printf("No records to modify.\n"); return; }
    printf("Enter which record to search for modification\n");
    printf("R/r : Search by roll number\nN/n : Search by name\nP/p : Search by percentage\nChoice: ");
    if (!fgets(choice, sizeof choice, stdin)) return;

    switch (tolower((unsigned char)choice[0])) {
        case 'r':
            printf("Enter roll number: ");
            if (!fgets(line, sizeof line, stdin)) return;
            roll = atoi(line);
            for (p = head; p; p = p->next)
                if (p->rollno == roll) { selected = p; break; }
            break;
        case 'n':
            printf("Enter name: ");
            if (!fgets(name, sizeof name, stdin)) return;
            name[strcspn(name, "\n")] = '\0';
            for (p = head; p; p = p->next)
                if (strcmp(p->name, name) == 0) {
                    printf("Roll No: %d  Name: %s  Percentage: %.2f\n",
                           p->rollno, p->name, p->percentage);
                    matches++;
                }
            if (matches == 1) {
                for (p = head; p; p = p->next)
                    if (strcmp(p->name, name) == 0) { selected = p; break; }
            } else if (matches > 1) {
                printf("Enter roll number of the record to modify: ");
                if (!fgets(line, sizeof line, stdin)) return;
                roll = atoi(line);
                for (p = head; p; p = p->next)
                    if (p->rollno == roll && strcmp(p->name, name) == 0)
                        selected = p;
            }
            break;
        case 'p':
            printf("Enter percentage: ");
            if (!fgets(line, sizeof line, stdin)) return;
            percentage = strtof(line, &end);
            if (end == line) { printf("Invalid percentage.\n"); return; }
            for (p = head; p; p = p->next)
                if (p->percentage == percentage) {
                    printf("Roll No: %d  Name: %s  Percentage: %.2f\n",
                           p->rollno, p->name, p->percentage);
                    matches++;
                }
            if (matches == 1) {
                for (p = head; p; p = p->next)
                    if (p->percentage == percentage) { selected = p; break; }
            } else if (matches > 1) {
                printf("Enter roll number of the record to modify: ");
                if (!fgets(line, sizeof line, stdin)) return;
                roll = atoi(line);
                for (p = head; p; p = p->next)
                    if (p->rollno == roll && p->percentage == percentage)
                        selected = p;
            }
            break;
        default: printf("Invalid choice.\n"); return;
    }

    if (selected) update_record(selected);
    else printf("Requested record not found.\n");
}
