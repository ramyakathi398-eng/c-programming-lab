#include <stdio.h>
#include <string.h>

#define MAX 50

struct Student
{
    int roll;
    char name[50];
    float marks[3];
    float total;
    float average;
    char grade;
};

char findGrade(float avg)
{
    if (avg >= 90) return 'A';
    else if (avg >= 75) return 'B';
    else if (avg >= 60) return 'C';
    else if (avg >= 40) return 'D';
    return 'F';
}

void addStudent(struct Student s[], int *count)
{
    int i;

    if (*count >= MAX)
    {
        printf("\nRecord list is full!\n");
        return;
    }

    struct Student *p = &s[*count];

    printf("\nEnter Roll Number : ");
    scanf("%d", &p->roll);

    for (i = 0; i < *count; i++)
    {
        if (s[i].roll == p->roll)
        {
            printf("Roll number already exists!\n");
            return;
        }
    }

    printf("Enter Name         : ");
    scanf("%49s", p->name);

    p->total = 0;

    for (i = 0; i < 3; i++)
    {
        do
        {
            printf("Enter Mark %d (0-100): ", i + 1);
            scanf("%f", &p->marks[i]);

            if (p->marks[i] < 0 || p->marks[i] > 100)
                printf("Invalid mark! Try again.\n");

        } while (p->marks[i] < 0 || p->marks[i] > 100);

        p->total += p->marks[i];
    }

    p->average = p->total / 3;
    p->grade = findGrade(p->average);

    (*count)++;

    printf("Student added successfully!\n");
}

void displayStudents(struct Student s[], int count)
{
    int i;

    if (count == 0)
    {
        printf("\nNo records found!\n");
        return;
    }

    printf("\n%-8s%-16s%-10s%-10s%-6s\n",
           "Roll", "Name", "Total", "Average", "Grade");

    printf("------------------------------------------------------------\n");

    for (i = 0; i < count; i++)
    {
        printf("%-8d%-16s%-10.1f%-10.2f%-6c\n",
               s[i].roll, s[i].name,
               s[i].total, s[i].average, s[i].grade);
    }
}

void searchStudent(struct Student s[], int count)
{
    int roll, i;

    printf("\nEnter Roll Number to search: ");
    scanf("%d", &roll);

    for (i = 0; i < count; i++)
    {
        if (s[i].roll == roll)
        {
            printf("\nRecord Found!\n");
            printf("Name     : %s\n", s[i].name);

            printf("Marks    : %.1f, %.1f, %.1f\n",
                   s[i].marks[0],
                   s[i].marks[1],
                   s[i].marks[2]);

            printf("Total    : %.1f / 300\n", s[i].total);
            printf("Average  : %.2f\n", s[i].average);
            printf("Grade    : %c\n", s[i].grade);

            return;
        }
    }

    printf("Record not found!\n");
}

void deleteStudent(struct Student s[], int *count)
{
    int roll, i, j;

    printf("\nEnter Roll Number to delete: ");
    scanf("%d", &roll);

    for (i = 0; i < *count; i++)
    {
        if (s[i].roll == roll)
        {
            for (j = i; j < *count - 1; j++)
                s[j] = s[j + 1];

            (*count)--;

            printf("Record deleted successfully!\n");
            return;
        }
    }

    printf("Record not found!\n");
}

void showTopper(struct Student s[], int count)
{
    int i, top = 0;

    if (count == 0)
    {
        printf("\nNo records found!\n");
        return;
    }

    for (i = 1; i < count; i++)
    {
        if (s[i].total > s[top].total)
            top = i;
    }

    printf("\nTOPPER: %s (Roll %d) with %.1f marks, Grade %c\n",
           s[top].name, s[top].roll,
           s[top].total, s[top].grade);
}

void saveToFile(struct Student s[], int count)
{
    int i;

    FILE *fp = fopen("students.txt", "w");

    if (fp == NULL)
    {
        printf("Error: file saving failed!\n");
        return;
    }

    for (i = 0; i < count; i++)
    {
        fprintf(fp, "%d %s %.1f %.1f %.1f %.1f %.2f %c\n",
                s[i].roll, s[i].name,
                s[i].marks[0], s[i].marks[1],
                s[i].marks[2], s[i].total,
                s[i].average, s[i].grade);
    }

    fclose(fp);

    printf("Records saved to students.txt\n");
}

int main()
{
    struct Student s[MAX];
    int count = 0, choice;

    printf("==============================\n");
    printf("     STUDENT RECORD MANAGEMENT\n");
    printf("==============================\n");

    while (1)
    {
        printf("\n1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student\n");
        printf("4. Delete Student\n");
        printf("5. Show Topper\n");
        printf("6. Save and Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                addStudent(s, &count);
                break;

            case 2:
                displayStudents(s, count);
                break;

            case 3:
                searchStudent(s, count);
                break;

            case 4:
                deleteStudent(s, &count);
                break;

            case 5:
                showTopper(s, count);
                break;

            case 6:
                saveToFile(s, count);

                printf("\n================================\n");
                printf("     THANK YOU! GOODBYE!\n");
                printf("================================\n");

                return 0;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
