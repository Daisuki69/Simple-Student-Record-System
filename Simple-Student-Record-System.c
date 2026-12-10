#include <stdio.h>

// Prototypes, Main, Menu, Add
void displayMenu();
int addStudent(int ids[], char names[][50], int ages[], char courses[][50], int count);
void viewStudents(int ids[], char names[][50], int ages[], char courses[][50], int count);
void searchStudent(int ids[], char names[][50], int ages[], char courses[][50], int count);
float computeAverage(float prelim, float midterm, float finalGrade);
void gradeCalculator();
void attendanceChecker();

int main() {
    int ids[50];
    char names[50][50];
    int ages[50];
    char courses[50][50];
    int count = 0;
    int choice = 0;

    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                count = addStudent(ids, names, ages, courses, count);
                break;
            case 2:
                viewStudents(ids, names, ages, courses, count);
                break;
            case 3:
                searchStudent(ids, names, ages, courses, count);
                break;
            case 4:
                gradeCalculator();
                break;
            case 5:
                attendanceChecker();
                break;
            case 6:
                printf("\nExiting the program...\n");
                break;
            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}

void displayMenu() {
    printf("\n=============================\n");
    printf("    STUDENT RECORD SYSTEM\n");
    printf("=============================\n");
    printf("1. Add Student\n");
    printf("2. View Students\n");
    printf("3. Search Student\n");
    printf("4. Grade Calculator\n");
    printf("5. Attendance Checker\n");
    printf("6. Exit\n");
    printf("=============================\n");
}

int addStudent(int ids[], char names[][50], int ages[], char courses[][50], int count) {
    int newId = 0, newAge = 0, i;

    if (count >= 50) {
        printf("\nRecord limit reached!\n");
        return count;
    }

    printf("\nAdd Student\n");
    printf("Enter Student ID: ");
    scanf("%d", &newId);

    if (newId <= 0) {
        printf("Invalid ID! Student ID must be a positive number.\n");
        return count;
    }

    for (i = 0; i < count; i++) {
        if (ids[i] == newId) {
            printf("Error: Student ID %d already exists!\n", newId);
            return count;
        }
    }

    printf("Enter Name: ");
    scanf(" %49[^\n]", names[count]);

    printf("Enter Age: ");
    scanf("%d", &newAge);

    if (newAge <= 0 || newAge > 120) {
        printf("Invalid age! Age must be between 1 and 120.\n");
        return count;
    }

    printf("Enter Course: ");
    scanf(" %49[^\n]", courses[count]);

    ids[count] = newId;
    ages[count] = newAge;

    printf("Student successfully added!\n");
    return count + 1;
}

// Search Student
void searchStudent(int ids[], char names[][50], int ages[], char courses[][50], int count) {
    int targetId = 0, i;
    int found = 0;

    printf("\nSearch Student\n");
    if (count == 0) {
        printf("No student records to search.\n");
        return;
    }

    printf("Enter Student ID: ");
    scanf("%d", &targetId);

    for (i = 0; i < count; i++) {
        if (ids[i] == targetId) {
            printf("\nStudent Found!\n");
            printf("Name: %s\n", names[i]);
            printf("Age: %d\n", ages[i]);
            printf("Course: %s\n", courses[i]);
            found = 1;
            break;
        }
    }

    if (found == 0) {
        printf("Student not found!\n");
    }
}

// View Students
void viewStudents(int ids[], char names[][50], int ages[], char courses[][50], int count) {
    int i;

    printf("\nView Students\n");
    if (count == 0) {
        printf("No student records available.\n");
        return;
    }

    printf("%-10s %-25s %-6s %-15s\n", "ID", "Name", "Age", "Course");
    printf("------------------------------------------------------------\n");
    for (i = 0; i < count; i++) {
        printf("%-10d %-25s %-6d %-15s\n", ids[i], names[i], ages[i], courses[i]);
    }
}

// Attendance Checker
void attendanceChecker() {
    int totalDays = 0, presentDays = 0, absentDays = 0;
    float rate = 0.0;

    printf("\nAttendance Checker\n");
    printf("Enter Total Class Days: ");
    scanf("%d", &totalDays);

    printf("Enter Days Present: ");
    scanf("%d", &presentDays);

    if (totalDays <= 0 || presentDays < 0 || presentDays > totalDays) {
        printf("Invalid attendance input.\n");
        return;
    }

    absentDays = totalDays - presentDays;
    rate = ((float)presentDays / totalDays) * 100;

    printf("Days Absent: %d\n", absentDays);
    printf("Attendance Rate: %.2f%%\n", rate);

    if (rate >= 75) {
        printf("Status: GOOD STANDING\n");
    } else {
        printf("Status: WARNING\n");
    }
}

// Grade Calculator
float computeAverage(float prelim, float midterm, float finalGrade) {
    return (prelim + midterm + finalGrade) / 3.0;
}

void gradeCalculator() {
    float prelim = 0.0, midterm = 0.0, finalGrade = 0.0, average = 0.0;

    printf("\nGrade Calculator\n");
    printf("Enter Prelim Grade: ");
    scanf("%f", &prelim);

    printf("Enter Midterm Grade: ");
    scanf("%f", &midterm);

    printf("Enter Final Grade: ");
    scanf("%f", &finalGrade);

    if (prelim < 0 || prelim > 100 || midterm < 0 || midterm > 100 || finalGrade < 0 || finalGrade > 100) {
        printf("Invalid grade! Grades must be between 0 and 100.\n");
        return;
    }

    average = computeAverage(prelim, midterm, finalGrade);
    printf("Average: %.2f\n", average);

    if (average >= 75) {
        printf("Status: PASSED\n");
    } else {
        printf("Status: FAILED\n");
    }
}