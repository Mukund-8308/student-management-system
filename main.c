#include<stdio.h>
//student structure
struct Student
{
   int rollNo;
   char name[50];
   char branch[10];
   float marks;
};
int main()
{
    struct Student s1;
    printf("Enter the roll number\n");
    scanf("%d", &s1.rollNo);
    printf("Enter the name\n");
    scanf("%49s", s1.name);
    printf("Enter Branch: \n");
    scanf("%19s", s1.branch);
    printf("Enter Marks: \n");
    scanf("%f", &s1.marks);
    printf("\n--- Student Details ---\n");
    printf("Roll Number: %d\n", s1.rollNo);
    printf("Name: %s\n", s1.name);
    printf("Branch: %s\n", s1.branch);
    printf("Marks: %.2f\n", s1.marks);

    return 0;
}
