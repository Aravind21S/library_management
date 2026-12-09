#include <stdio.h>
#include "common.h"

static void saveStudents(void)
{
    FILE *fp = fopen("students.txt", "w");
    int i;

    if (fp == NULL) {
        printf("Error: could not save students.txt\n");
        return;
    }

    for (i = 0; i < studentCount; i++) {
        fprintf(fp, "%d %49s %39s\n",
                students[i].id, students[i].name,
                students[i].department);
    }
    fclose(fp);
}

void loadStudents(void)
{
    FILE *fp = fopen("students.txt", "r");
    Student s;

    if (fp == NULL) return;

    while (studentCount < MAX_STUDENTS &&
           fscanf(fp, "%d %49s %39s",
                  &s.id, s.name, s.department) == 3) {
        students[studentCount++] = s;
    }
    fclose(fp);
}

int findStudentIndex(int studentID)
{
    int i;
    for (i = 0; i < studentCount; i++) {
        if (students[i].id == studentID) return i;
    }
    return -1;
}

void addStudent(void)
{
    Student *s;

    if (studentCount >= MAX_STUDENTS) {
        printf("Student storage is full.\n");
        return;
    }

    s = &students[studentCount];

    printf("Enter student ID: ");
    if (scanf("%d", &s->id) != 1) return;

    if (findStudentIndex(s->id) != -1) {
        printf("That student ID already exists.\n");
        return;
    }

    printf("Enter student name (one word): ");
    scanf("%49s", s->name);
    printf("Enter department (one word): ");
    scanf("%39s", s->department);

    studentCount++;
    saveStudents();
    printf("Student registered successfully.\n");
}

void displayStudents(void)
{
    int i;
    if (studentCount == 0) {
        printf("No students have been registered yet.\n");
        return;
    }

    printf("\n--- STUDENT LIST ---\n");
    for (i = 0; i < studentCount; i++) {
        printf("ID: %d | Name: %s | Department: %s\n",
               students[i].id, students[i].name,
               students[i].department);
    }
}

void searchStudent(void)
{
    int id, index;
    printf("Enter student ID: ");
    if (scanf("%d", &id) != 1) return;

    index = findStudentIndex(id);
    if (index == -1) {
        printf("Student not found.\n");
        return;
    }

    printf("Student found: %s | Department: %s\n",
           students[index].name, students[index].department);
}
