
#include <stdio.h>
#include "student.h"

int main() {

    struct Student students[MAX];

    int count = loadStudents(students);
    int choice;
    printf("\n%d Students records loaded\n", count);
    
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
    printf("7. Calculate Average Marks\n");
    printf("8. Show Topper\n");
    printf("9. Show Lowest Scorer\n");
    printf("10. Branch Statistics\n");
    printf("11. Generate Student Report\n");
    printf("12. Exit\n"); 
   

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
            calculateAverage(students, count);
            break;

        case 8:
            showTopper(students, count);
            break;

        case 9:
            showLowestScorer(students, count);
            break;

        case 10:
            showBranchStatistics(students, count);
            break;

        case 11:
         generateReport(students, count);
            break;

        case 12:
            saveStudents(students, count);
            printf("Exiting...\n");
            break;

        default:
            printf("\nInvalid choice! Try again.\n");
    }

} while (choice != 12);

    return 0;
}
