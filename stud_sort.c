#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "student.h"

void sort_students(void)
{
    char choice[20];
    Student *i, *j;
    int swapped;
    if (!head || !head->next) {
        printf("Not enough records to sort.\n");
        return;
    }
    printf("N/n : Sort with name\nP/p : Sort with percentage\nChoice: ");
    if (!fgets(choice, sizeof choice, stdin)) return;
    if (tolower((unsigned char)choice[0]) != 'n' &&
        tolower((unsigned char)choice[0]) != 'p') {
        printf("Invalid choice.\n"); return;
    }

    /* Bubble-sort the node data; the linked-list order is updated. */
    do {
        swapped = 0;
        for (i = head; i->next; i = i->next) {
            j = i->next;
            int out_of_order;
            if (tolower((unsigned char)choice[0]) == 'n')
                out_of_order = strcmp(i->name, j->name) > 0;
            else
                out_of_order = i->percentage < j->percentage;
            if (out_of_order) {
                int r = i->rollno;
                char n[NAME_LEN];
                float v = i->percentage;
                strcpy(n, i->name);
                i->rollno = j->rollno;
                strcpy(i->name, j->name);
                i->percentage = j->percentage;
                j->rollno = r;
                strcpy(j->name, n);
                j->percentage = v;
                swapped = 1;
            }
        }
    } while (swapped);
    printf("Records sorted successfully.\n");
}
