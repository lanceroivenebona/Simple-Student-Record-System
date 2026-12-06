/* GROUP OAT BSIT 1.10
Group Members : Louis Zam Makinano, Jhulia Prigo, Lance Roiven Eboña,
                 Janscille Maunes, Jaizell Carl Trinidad*/

#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 100
#define MAX_NAME_LEN 64
#define MAX_COURSE_LEN 32
#define MAX_STATUS_LEN 16

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    int age;
    char course[MAX_COURSE_LEN];
    char attendance[MAX_STATUS_LEN];
} Student;

/* Function Prototypes */
void clearInputBuffer(void);
void trimNewline(char *str);
int findStudentIndexById(const Student students[], int count, int id);
void addStudent(Student students[], int *count);
void viewStudents(const Student students[], int count);
void searchStudent(const Student students[], int count);
void gradeCalculator(void);
void attendanceChecker(Student students[], int count);

int main(void) {
    Student students[MAX_STUDENTS];
    int studentCount = 0;
    int choice = 0;

    while (1) {
        printf("\n==\n");
        printf("STUDENT RECORD SYSTEM\n");
        printf("1. Add Student\n");
        printf("2. View Students\n");
        printf("3. Search Student\n");
        printf("4. Grade Calculator\n");
        printf("5. Attendance Checker\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number between 1 and 6.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1:
                addStudent(students, &studentCount);
                break;
            case 2:
                viewStudents(students, studentCount);
                break;
            case 3:
                searchStudent(students, studentCount);
                break;
            case 4:
                gradeCalculator();
                break;
            case 5:
                attendanceChecker(students, studentCount);
                break;
            case 6:
                printf("Exiting Student Record System. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice. Please select an option from 1 to 6.\n");
                break;
        }
    }

    return 0;
}

/* Flushes leftover characters from stdin up to newline or EOF */
void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* discard */
    }
}

/* Strips trailing newline character left by fgets */
void trimNewline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

/* Returns array index of matching student ID, or -1 if not found */
int findStudentIndexById(const Student students[], int count, int id) {
    for (int i = 0; i < count; i++) {
        if (students[i].id == id) {
            return i;
        }
    }
    return -1;
}

/* Option 1: Add Student */
void addStudent(Student students[], int *count) {
    if (*count >= MAX_STUDENTS) {
        printf("Error: Maximum student record capacity (%d) reached.\n", MAX_STUDENTS);
        return;
    }

    Student newStudent;

    printf("Enter Student ID: ");
    if (scanf("%d", &newStudent.id) != 1) {
        printf("Invalid Student ID. Operation cancelled.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    if (findStudentIndexById(students, *count, newStudent.id) != -1) {
        printf("Error: Student ID %d already exists.\n", newStudent.id);
        return;
    }

    printf("Enter Name: ");
    if (fgets(newStudent.name, MAX_NAME_LEN, stdin) == NULL) {
        return;
    }
    trimNewline(newStudent.name);

    printf("Enter Age: ");
    if (scanf("%d", &newStudent.age) != 1 || newStudent.age <= 0) {
        printf("Invalid Age. Operation cancelled.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    printf("Enter Course: ");
    if (fgets(newStudent.course, MAX_COURSE_LEN, stdin) == NULL) {
        return;
    }
    trimNewline(newStudent.course);

    strcpy(newStudent.attendance, "Not Recorded");

    students[*count] = newStudent;
    (*count)++;

    printf("Student successfully added!\n");
}

/* Option 2: View Students */
void viewStudents(const Student students[], int count) {
    if (count == 0) {
        printf("No student records available.\n");
        return;
    }

    printf("\n--------------------------------------------------------------------------------\n");
    printf("%-10s | %-25s | %-5s | %-15s | %-12s\n",
           "ID", "Name", "Age", "Course", "Attendance");
    printf("--------------------------------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%-10d | %-25s | %-5d | %-15s | %-12s\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].course,
               students[i].attendance);
    }

    printf("--------------------------------------------------------------------------------\n");
}

/* Option 3: Search Student */
void searchStudent(const Student students[], int count) {
    int targetId;

    printf("Enter Student ID to search: ");
    if (scanf("%d", &targetId) != 1) {
        printf("Invalid Student ID.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    int index = findStudentIndexById(students, count, targetId);
    if (index == -1) {
        printf("Student not found.\n");
    } else {
        printf("Student Found!\n");
        printf("Name       : %s\n", students[index].name);
        printf("Age        : %d\n", students[index].age);
        printf("Course     : %s\n", students[index].course);
        printf("Attendance : %s\n", students[index].attendance);
    }
}

/* Option 4: Grade Calculator */
void gradeCalculator(void) {
    double prelim, midterm, finalGrade, average;

    printf("Enter Prelim Grade: ");
    if (scanf("%lf", &prelim) != 1) {
        printf("Invalid grade input.\n");
        clearInputBuffer();
        return;
    }

    printf("Enter Midterm Grade: ");
    if (scanf("%lf", &midterm) != 1) {
        printf("Invalid grade input.\n");
        clearInputBuffer();
        return;
    }

    printf("Enter Final Grade: ");
    if (scanf("%lf", &finalGrade) != 1) {
        printf("Invalid grade input.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    average = (prelim + midterm + finalGrade) / 3.0;

    printf("Average: %.2f\n", average);
    if (average >= 75.0) {
        printf("Status: PASSED\n");
    } else {
        printf("Status: FAILED\n");
    }
}

/* Option 5: Attendance Checker */
void attendanceChecker(Student students[], int count) {
    int targetId;
    int statusChoice;

    if (count == 0) {
        printf("No student records available. Add a student first.\n");
        return;
    }

    printf("Enter Student ID: ");
    if (scanf("%d", &targetId) != 1) {
        printf("Invalid Student ID.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    int index = findStudentIndexById(students, count, targetId);
    if (index == -1) {
        printf("Student not found.\n");
        return;
    }

    printf("Student: %s (Current Status: %s)\n",
           students[index].name, students[index].attendance);
    printf("Select Attendance Status:\n");
    printf("1. Present\n");
    printf("2. Absent\n");
    printf("3. Late\n");
    printf("Enter status choice (1-3): ");

    if (scanf("%d", &statusChoice) != 1) {
        printf("Invalid choice.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    switch (statusChoice) {
        case 1:
            strcpy(students[index].attendance, "Present");
            printf("Attendance updated to Present.\n");
            break;
        case 2:
            strcpy(students[index].attendance, "Absent");
            printf("Attendance updated to Absent.\n");
            break;
        case 3:
            strcpy(students[index].attendance, "Late");
            printf("Attendance updated to Late.\n");
            break;
        default:
            printf("Invalid status selection. No changes made.\n");
            break;
    }
}
