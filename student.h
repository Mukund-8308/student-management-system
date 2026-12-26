
#ifndef STUDENT_H
#define STUDENT_H

#define MAX 100

// Structure to store student details
struct Student {
    int rollNo;
    char name[50];
    char branch[20];
    float marks;
};

// Function declarations

void clearInputBuffer();

int isDuplicate(struct Student s[], int count, int roll);

void addStudent(struct Student s[], int *count);

void displayStudents(struct Student s[], int count);

void searchStudent(struct Student s[], int count);

void updateStudent(struct Student s[], int count);

void deleteStudent(struct Student s[], int *count);

void saveStudents(struct Student s[], int count);

int loadStudents(struct Student s[]);

void sortStudents(struct Student s[], int count);

void calculateAverage(struct Student s[], int count);

void showTopper(struct Student s[], int count);

void showLowestScorer(struct Student s[], int count);

void showBranchStatistics(struct Student s[], int count);

void generateReport(struct Student s[], int count);

#endif
