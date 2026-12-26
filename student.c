#include <stdio.h>
#include <string.h>
#include "student.h"

void clearInputBuffer() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}
int isDuplicate(struct Student s[], int count, int roll) {

    for (int i = 0; i < count; i++) {

        if (s[i].rollNo == roll) {
            return 1;
        }
    }

    return 0;
}
// Function to add students
void addStudent(struct Student s[], int *count) {

    int roll;

    if (*count >= MAX) {
        printf("\nStudent limit reached!\n");
        return;
    }

    // Validate roll number
    printf("\nEnter Roll Number: ");

    if (scanf("%d", &roll) != 1) {
        printf("\nInvalid roll number!\n");
        clearInputBuffer();
        return;
    }

    clearInputBuffer();

    if (roll <= 0) {
        printf("\nRoll number must be positive!\n");
        return;
    }

    // Check duplicate roll number
    if (isDuplicate(s, *count, roll)) {
        printf("\nRoll number already exists!\n");
        return;
    }

    s[*count].rollNo = roll;

    // Validate name
    do {
        printf("Enter Name: ");

        fgets(s[*count].name, 50, stdin);

        s[*count].name[strcspn(s[*count].name, "\n")] = '\0';

        if (strlen(s[*count].name) == 0) {
            printf("Name cannot be empty!\n");
        }

    } while (strlen(s[*count].name) == 0);

    // Validate branch
    do {
        printf("Enter Branch: ");

        fgets(s[*count].branch, 20, stdin);

        s[*count].branch[strcspn(s[*count].branch, "\n")] = '\0';

        if (strlen(s[*count].branch) == 0) {
            printf("Branch cannot be empty!\n");
        }

    } while (strlen(s[*count].branch) == 0);

    // Validate marks
    while (1) {

        printf("Enter Marks (0-100): ");

        if (scanf("%f", &s[*count].marks) != 1) {
            printf("Invalid input! Enter a number.\n");
            clearInputBuffer();
            continue;
        }

        clearInputBuffer();

        if (s[*count].marks < 0 || s[*count].marks > 100) {
            printf("Marks must be between 0 and 100!\n");
            continue;
        }

        break;
    }

    (*count)++;

    printf("\nStudent added successfully!\n");
}

// Function to display students
void displayStudents(struct Student s[], int count) {

    if (count == 0) {
        printf("\nNo student records found!\n");
        return;
    }

    printf("\n========== STUDENT RECORDS ==========\n");

    for (int i = 0; i < count; i++) {

        printf("\nStudent %d\n", i + 1);
        printf("Roll Number: %d\n", s[i].rollNo);
        printf("Name: %s\n", s[i].name);
        printf("Branch: %s\n", s[i].branch);
        printf("Marks: %.2f\n", s[i].marks);

    }
}

// Function to search students
void searchStudent(struct Student s[], int count) {

    int roll, found = 0;

    printf("\nEnter Roll Number to Search: ");
    scanf("%d", &roll);

    for (int i = 0; i < count; i++) {

        if (s[i].rollNo == roll) {

            printf("\nStudent Found!\n");

            printf("Roll Number: %d\n", s[i].rollNo);
            printf("Name: %s\n", s[i].name);
            printf("Branch: %s\n", s[i].branch);
            printf("Marks: %.2f\n", s[i].marks);

            found = 1;
            break;
        }
    }

    if (found == 0) {
        printf("\nStudent not found!\n");
    }
}

// Function to update students info
void updateStudent(struct Student s[], int count) {

    int roll, found = 0;

    printf("\nEnter Roll Number to Update: ");
    scanf("%d", &roll);

    for (int i = 0; i < count; i++) {

        if (s[i].rollNo == roll) {

            printf("\nStudent Found!\n");

            printf("Enter New Name: ");
            getchar();
            fgets(s[i].name, 50, stdin);
            s[i].name[strcspn(s[i].name, "\n")] = '\0';

            printf("Enter New Branch: ");
            fgets(s[i].branch, 20, stdin);
            s[i].branch[strcspn(s[i].branch, "\n")] = '\0';

            
            while (1) {

             printf("Enter New Marks (0-100): ");

             if (scanf("%f", &s[i].marks) != 1) {
             printf("Invalid input! Enter a number.\n");
             clearInputBuffer();
             continue;
             }

             clearInputBuffer();

             if (s[i].marks < 0 || s[i].marks > 100) {
             printf("Marks must be between 0 and 100!\n");
             continue;
             }

             break;
            }
            printf("\nStudent Updated Successfully!\n");

            found = 1;
            break;
        }
    }

    if (found == 0) {
        printf("\nStudent not found!\n");
    }
}

// Function to delete students info
void deleteStudent(struct Student s[], int *count) {

    int roll, found = 0;

    printf("\nEnter Roll Number to Delete: ");
    scanf("%d", &roll);

    for (int i = 0; i < *count; i++) {

        if (s[i].rollNo == roll) {

            for (int j = i; j < *count - 1; j++) {
                s[j] = s[j + 1];
            }

            (*count)--;

            printf("\nStudent Deleted Successfully!\n");

            found = 1;
            break;
        }
    }

    if (found == 0) {
        printf("\nStudent not found!\n");
    }
}

void sortStudents(struct Student s[], int count) {

    struct Student temp;

    for (int i = 0; i < count - 1; i++) {

        for (int j = 0; j < count - i - 1; j++) {

            if (s[j].rollNo > s[j + 1].rollNo) {

                temp = s[j];

                s[j] = s[j + 1];

                s[j + 1] = temp;
            }
        }
    }

    printf("\nStudents sorted successfully!\n");
}

 void saveStudents(struct Student s[], int count){
    FILE*fp;
    fp = fopen("students.data", "wb");
    if(fp==NULL){
        printf("\nError saving students records\n");
        return;
    }
    fwrite(s, sizeof(struct Student), count, fp);
    fclose(fp);
    printf("\nRecords saved successfully!\n");
 }

int loadStudents(struct Student s[]) {

    FILE *fp;

    int count = 0;

    fp = fopen("students.data", "rb");

    if (fp == NULL) {
        return 0;
    }

    while (count < MAX &&
           fread(&s[count], sizeof(struct Student), 1, fp) == 1) {

        count++;
    }

    fclose(fp);

    return count;
}

//Calculate average Marks 
void calculateAverage(struct Student s[], int count)
{
    if (count == 0)
    {
        printf("No students available!\n");
        return;
    }

    float total = 0;

    for (int i = 0; i < count; i++)
    {
        total += s[i].marks;
    }

    printf("Average Marks: %.2f\n", total / count);
}

//to find topper
void showTopper(struct Student s[], int count)
{
    if (count == 0)
    {
        printf("No students available!\n");
        return;
    }

    int highest = 0;

    for (int i = 1; i < count; i++)
    {
        if (s[i].marks > s[highest].marks)
        {
            highest = i;
        }
    }

    printf("\nTopper Details\n");
    printf("Name: %s\n", s[highest].name);
    printf("Roll Number: %d\n", s[highest].rollNo);
    printf("Marks: %.2f\n", s[highest].marks);
}

//to find lowest scorer
void showLowestScorer(struct Student s[], int count)
{
    if (count == 0)
    {
        printf("No students available!\n");
        return;
    }

    int lowest = 0;

    for (int i = 1; i < count; i++)
    {
        if (s[i].marks < s[lowest].marks)
        {
            lowest = i;
        }
    }

    printf("\nLowest Scorer Details\n");
    printf("Name: %s\n", s[lowest].name);
    printf("Roll Number: %d\n", s[lowest].rollNo);
    printf("Marks: %.2f\n", s[lowest].marks);
}

//to find branch statistics
void showBranchStatistics(struct Student s[], int count)
{
    if (count == 0)
    {
        printf("No students available!\n");
        return;
    }

    printf("\nBranch Statistics\n");

    for (int i = 0; i < count; i++)
    {
        int alreadyCounted = 0;

        for (int j = 0; j < i; j++)
        {
            if (strcmp(s[i].branch, s[j].branch) == 0)
            {
                alreadyCounted = 1;
                break;
            }
        }

        if (!alreadyCounted)
        {
            int branchCount = 0;

            for (int j = 0; j < count; j++)
            {
                if (strcmp(s[i].branch, s[j].branch) == 0)
                {
                    branchCount++;
                }
            }

            printf("%s: %d students\n",
                   s[i].branch, branchCount);
        }
    }
}

//Generate Individual Performance Report
void generateReport(struct Student s[], int count)
{
    if (count == 0)
    {
        printf("No students available!\n");
        return;
    }

    int roll, found = 0;

    printf("Enter Roll Number: ");
    scanf("%d", &roll);

    for (int i = 0; i < count; i++)
    {
        if (s[i].rollNo == roll)
        {
            printf("\n--- Student Report ---\n");
            printf("Name: %s\n", s[i].name);
            printf("Roll Number: %d\n", s[i].rollNo);
            printf("Branch: %s\n", s[i].branch);
            printf("Marks: %.2f\n", s[i].marks);

            if (s[i].marks >= 40)
                printf("Performance: Pass\n");
            else
                printf("Performance: Needs Improvement\n");

            found = 1;
            break;
        }
    }

    if (!found)
        printf("Student not found!\n");
}