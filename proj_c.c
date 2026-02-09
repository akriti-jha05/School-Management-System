#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student
{
    int rollNo;
    int admission_number;
    char name[50];
    char className[10];
    int age;
    char grade[5];
};

/* ---------- FUNCTION DECLARATIONS ---------- */
int isDuplicate(int roll, int admission, char className[]);
void addStudent();
void displayStudents();
void searchStudent();
void deleteStudent();
void updateStudent();

/* ---------- MAIN FUNCTION ---------- */
int main()
{
    int choice;

    while (1)
    {
        printf("\n====== School Management System ======\n");
        printf("1. Add student\n");
        printf("2. Display all students\n");
        printf("3. Search student \n");
        printf("4. Delete student \n");
        printf("5. Update student \n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1: addStudent(); break;
        case 2: displayStudents(); break;
        case 3: searchStudent(); break;
        case 4: deleteStudent(); break;
        case 5: updateStudent(); break;
        case 6: exit(0);
        default: printf("Invalid choice!\n");
        }
    }
}

// DUPLICATE CHECK  
int isDuplicate(int roll, int admission, char className[])
{
    FILE *fp;
    struct Student s;

    fp = fopen("students.dat", "rb");
    if (fp == NULL)
        return 0;

    while (fread(&s, sizeof(s), 1, fp))
    {
        if (s.admission_number == admission)
        {
            fclose(fp);
            return 1;   // admission duplicate
        }

        if (s.rollNo == roll && strcmp(s.className, className) == 0)
        {
            fclose(fp);
            return 2;   // roll duplicate in same class
        }
    }

    fclose(fp);
    return 0;
}

// ADD STUDENT 
void addStudent()
{
    FILE *fp;
    struct Student s;
    int result;

    printf("Enter Admission Number: ");
    scanf("%d", &s.admission_number);

    printf("Enter Class: ");
    scanf("%s", s.className);

    printf("Enter Roll Number: ");
    scanf("%d", &s.rollNo);

    result = isDuplicate(s.rollNo, s.admission_number, s.className);

    if (result == 1)
    {
        printf(" Admission number already exists!\n");
        return;
    }
    if (result == 2)
    {
        printf(" Roll number already exists in this class!\n");
        return;
    }

    printf("Enter Name: ");
    getchar();
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = '\0';

    printf("Enter Age: ");
    scanf("%d", &s.age);

    printf("Enter Grade: ");
    scanf("%s", s.grade);

    fp = fopen("students.dat", "ab");
    fwrite(&s, sizeof(s), 1, fp);
    fclose(fp);

    printf("✅ Student added successfully!\n");
}

//DISPLAY STUDENTS 
void displayStudents()
{
    FILE *fp;
    struct Student s;

    fp = fopen("students.dat", "rb");
    if (fp == NULL)
    {
        printf("No records found!\n");
        return;
    }

    printf("\n------ Student Records ------\n");
    while (fread(&s, sizeof(s), 1, fp))
    {
        printf("Admission No : %d\n", s.admission_number);
        printf("Class        : %s\n", s.className);
        printf("Roll No      : %d\n", s.rollNo);
        printf("Name         : %s\n", s.name);
        printf("Age          : %d\n", s.age);
        printf("Grade        : %s\n", s.grade);
        printf("------------------------------\n");
    }
    fclose(fp);
}

// SEARCH STUDENT 
void searchStudent()
{
    FILE *fp;
    struct Student s;
    char className[10];
    int roll, found = 0;

    fp = fopen("students.dat", "rb");
    if (fp == NULL)
    {
        printf("No records found!\n");
        return;
    }

    printf("Enter Class: ");
    scanf("%s", className);

    printf("Enter Roll Number: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(s), 1, fp))
    {
        if (s.rollNo == roll && strcmp(s.className, className) == 0)
        {
            printf("\nStudent Found:\n");
            printf("Admission No : %d\n", s.admission_number);
            printf("Name         : %s\n", s.name);
            printf("Age          : %d\n", s.age);
            printf("Grade        : %s\n", s.grade);
            found = 1;
            break;
        }
    }

    fclose(fp);

    if (!found)
        printf("Student not found!\n");
}

//DELETE STUDENT 
void deleteStudent()
{
    FILE *fp, *temp;
    struct Student s;
    char className[10];
    int roll, found = 0;
    char confirm;

    fp = fopen("students.dat", "rb");
    if (fp == NULL)
    {
        printf("No records found!\n");
        return;
    }

    printf("Enter Class: ");
    scanf("%s", className);

    printf("Enter Roll Number: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(s), 1, fp))
    {
        if (s.rollNo == roll && strcmp(s.className, className) == 0)
        {
            printf("\nStudent Found:\n");
            printf("Admission No : %d\n", s.admission_number);
            printf("Name         : %s\n", s.name);
            printf("Age          : %d\n", s.age);
            printf("Grade        : %s\n", s.grade);
            found = 1;
            break;
        }
    }

    if (!found)
    {
        printf("Student not found!\n");
        fclose(fp);
        return;
    }

    printf("\nConfirm delete? (Y/N): ");
    scanf(" %c", &confirm);

    if (confirm != 'Y' && confirm != 'y')
    {
        printf(" Deletion cancelled.\n");
        fclose(fp);
        return;
    }

    rewind(fp);
    temp = fopen("temp.dat", "wb");

    while (fread(&s, sizeof(s), 1, fp))
    {
        if (!(s.rollNo == roll && strcmp(s.className, className) == 0))
        {
            fwrite(&s, sizeof(s), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("students.dat");
    rename("temp.dat", "students.dat");

    printf("Student deleted successfully!\n");
}

//- UPDATE STUDENT 
void updateStudent()
{
    FILE *fp;
    struct Student s;
    char className[10];
    int roll, found = 0, choice;

    fp = fopen("students.dat", "rb+");
    if (fp == NULL)
    {
        printf("No records found!\n");
        return;
    }

    printf("Enter Class: ");
    scanf("%s", className);

    printf("Enter Roll Number: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(s), 1, fp))
    {
        if (s.rollNo == roll && strcmp(s.className, className) == 0)
        {
            found = 1;

            printf("\nStudent Found:\n");
            printf("1. Update Name\n");
            printf("2. Update Age\n");
            printf("3. Update Grade\n");
            printf("4. Update All\n");
            printf("Enter your choice: ");
            scanf("%d", &choice);

            getchar(); // clear buffer

            switch (choice)
            {
            case 1:
                printf("Enter New Name: ");
                fgets(s.name, sizeof(s.name), stdin);
                s.name[strcspn(s.name, "\n")] = '\0';
                break;

            case 2:
                printf("Enter New Age: ");
                scanf("%d", &s.age);
                break;

            case 3:
                printf("Enter New Grade: ");
                scanf("%s", s.grade);
                break;

            case 4:
                printf("Enter New Name: ");
                fgets(s.name, sizeof(s.name), stdin);
                s.name[strcspn(s.name, "\n")] = '\0';

                printf("Enter New Age: ");
                scanf("%d", &s.age);

                printf("Enter New Grade: ");
                scanf("%s", s.grade);
                break;

            default:
                printf("Invalid choice!\n");
                fclose(fp);
                return;
            }

            fseek(fp, -sizeof(s), SEEK_CUR);
            fwrite(&s, sizeof(s), 1, fp);
            printf("✅ Student updated successfully!\n");
            break;
        }
    }

    fclose(fp);

    if (!found)
        printf("Student not found!\n");
}

