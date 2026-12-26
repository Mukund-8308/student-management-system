
#include <stdio.h>
#include <string.h>

#define MAX 100

// Structure to store student details
struct Student {
    int rollNo;
    char name[50];
    char branch[20];
    float marks;
};

int isDuplicate(struct Student s[], int count, int roll) {

    for (int i = 0; i < count; i++) {

        if (s[i].rollNo == roll) {
            return 1;
        }
    }

    return 0;
}
// Function to add students

void clearInputBuffer() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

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

int main() {

    struct Student students[MAX];

    int count = loadStudents(students);
    printf("\n%dStudents records loaded\n", count);
    int choice;

    
do {

    printf("\n================================\n");
    printf("   STUDENT MANAGEMENT SYSTEM\n");
    printf("================================\n");

    printf("1. Add Student\n");
    printf("2. Display Students\n");
    printf("3. Search Student\n");
    printf("4. Update Student\n");
    printf("5. Delete Student\n");
    printf("6. Sort Students by Roll Number\n");
    printf("7. Exit\n");

    printf("\nEnter your choice: ");
    if (scanf("%d", &choice) != 1) {
     printf("\nInvalid input! Enter a number.\n");
     clearInputBuffer();
     choice = 0;
    }

    switch (choice) {

        case 1:
            addStudent(students, &count);
            saveStudents(students, count);
            break;

        case 2:
            displayStudents(students, count);
            break;

        case 3:
            searchStudent(students, count);
            break;

        case 4:
            updateStudent(students, count);
            saveStudents(students, count);
            break;

        case 5:
            deleteStudent(students, &count);
            saveStudents(students, count);
            break;

        case 6:
            sortStudents(students, count);
            saveStudents(students, count);
            break;

        case 7:
            printf("\nExiting program...\n");
            break;

        default:
            printf("\nInvalid choice! Try again.\n");
    }

} while (choice != 7);

    return 0;
}
