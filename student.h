#ifndef STUDENT_H
#define STUDENT_H

#define NAME_LEN 50
#define DATA_FILE "student.dat"

typedef struct student {
    int rollno;
    char name[NAME_LEN];
    float percentage;
    struct student *next;
} Student;

extern Student *head;

void add_student(void);
void delete_student(void);
void show_students(void);
void modify_student(void);
void save_students(void);
void load_students(void);
void sort_students(void);
void delete_all_students(void);
void reverse_students(void);
void free_all_students(void);

#endif
