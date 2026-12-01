#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include "student.h"

Student *head = NULL;

int main(void)
{
    char choice[20], exit_choice[20];

    load_students();
    printf("Student Record Management System\n");

    for (;;) {
        printf("\n******** STUDENT RECORD MENU ********\n");
        printf("a/A : Add new record\n");
        printf("d/D : Delete a record\n");
        printf("s/S : Show the list\n");
        printf("m/M : Modify a record\n");
        printf("v/V : Save records\n");
        printf("e/E : Exit\n");
        printf("t/T : Sort the list\n");
        printf("l/L : Delete all records\n");
        printf("r/R : Reverse the list\n");
        printf("Enter your choice: ");

        if (!fgets(choice, sizeof choice, stdin)) break;
        switch (tolower((unsigned char)choice[0])) {
            case 'a': add_student(); break;
            case 'd': delete_student(); break;
            case 's': show_students(); break;
            case 'm': modify_student(); break;
            case 'v': save_students(); break;
            case 't': sort_students(); break;
            case 'l': delete_all_students(); break;
            case 'r': reverse_students(); break;
            case 'e':
                printf("S/s : Save and exit\nE/e : Exit without saving\nChoice: ");
                if (fgets(exit_choice, sizeof exit_choice, stdin)) {
                    if (tolower((unsigned char)exit_choice[0]) == 's')
                        save_students();
                    else if (tolower((unsigned char)exit_choice[0]) != 'e')
                        printf("Invalid choice. Exiting without saving.\n");
                }
                free_all_students();
                printf("Program terminated.\n");
                return 0;
            default: printf("Invalid menu choice. Please try again.\n");
        }
    }

    free_all_students();
    return 0;
}
