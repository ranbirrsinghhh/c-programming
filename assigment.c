#include <stdio.h>
#include <string.h>

struct student {
    char fname[20];
    char lname[20];
    char address[40];
    unsigned int mobile;
    char grades[5];
    float gpa;
};

struct student studArray[50];
int nStuds = 0;

void enrolStuds();
void enterGrades();
void displayStuds();
void searchStuds();
void editStudGrades();
void modifyStudDetails();
void dispMeritList();
float calcGPA(char g[]);

int main() {
    int choice;

    while (1) {
        printf("\n========= Student Academic Record Management =========\n");
        printf("1. Enrol student\n");
        printf("2. Enter grade\n");
        printf("3. Display students\n");
        printf("4. Search student\n");
        printf("5. Edit student grades\n");
        printf("6. Modify student details\n");
        printf("7. Display merit list\n");
        printf("8. Exit the program\n");
        printf("Enter your choice (1-8): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: enrolStuds(); break;
            case 2: enterGrades(); break;
            case 3: displayStuds(); break;
            case 4: searchStuds(); break;
            case 5: editStudGrades(); break;
            case 6: modifyStudDetails(); break;
            case 7: dispMeritList(); break;
            case 8: return 0;
            default: printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}

void enrolStuds() {
    int count;
    printf("Enter number of students to enrol: ");
    scanf("%d", &count);

    for (int i = 0; i < count; i++) {
        printf("\nEnter details for student %d:\n", nStuds + 1);
        printf("First Name: ");
        scanf("%s", studArray[nStuds].fname);

        printf("Last Name: ");
        scanf("%s", studArray[nStuds].lname);

        printf("Address: ");
        scanf("%s", studArray[nStuds].address);

        printf("Mobile Number: ");
        scanf("%u", &studArray[nStuds].mobile);

        for (int j = 0; j < 5; j++) studArray[nStuds].grades[j] = 'N';

        studArray[nStuds].gpa = 0.0;
        nStuds++;
    }

    displayStuds();
}

void enterGrades() {
    for (int i = 0; i < nStuds; i++) {
        printf("\nRoll No: %d, %s %s\n", i + 1,
               studArray[i].fname, studArray[i].lname);

        printf("Enter 5 subject grades: ");
        for (int j = 0; j < 5; j++) {
            scanf(" %c", &studArray[i].grades[j]);
        }
        studArray[i].gpa = calcGPA(studArray[i].grades);
    }
}

void displayStuds() {
    printf("\n---------------- Student List ----------------\n");
    printf("Roll | First Name | Last Name | GPA\n");

    for (int i = 0; i < nStuds; i++) {
        printf("%4d | %-10s | %-10s | %.2f\n",
               i + 1,
               studArray[i].fname,
               studArray[i].lname,
               studArray[i].gpa);
    }
}

void searchStuds() {
    int roll;
    printf("Enter roll number to search: ");
    scanf("%d", &roll);

    roll--;

    if (roll < 0 || roll >= nStuds) {
        printf("Invalid roll number!\n");
        return;
    }

    printf("\nStudent Found:\n");
    printf("Name: %s %s\n", studArray[roll].fname, studArray[roll].lname);
    printf("Address: %s\n", studArray[roll].address);
    printf("Mobile: %u\n", studArray[roll].mobile);
    printf("Grades: %c %c %c %c %c\n",
           studArray[roll].grades[0],
           studArray[roll].grades[1],
           studArray[roll].grades[2],
           studArray[roll].grades[3],
           studArray[roll].grades[4]);
    printf("GPA: %.2f\n", studArray[roll].gpa);
}

void editStudGrades() {
    int roll;
    printf("Enter roll number to edit grades: ");
    scanf("%d", &roll);
    roll--;

    if (roll < 0 || roll >= nStuds) {
        printf("Invalid roll number!\n");
        return;
    }

    printf("Enter new 5 grades: ");
    for (int j = 0; j < 5; j++) {
        scanf(" %c", &studArray[roll].grades[j]);
    }
    studArray[roll].gpa = calcGPA(studArray[roll].grades);

    printf("Grades updated successfully!\n");
}

void modifyStudDetails() {
    int roll;
    printf("Enter roll number to modify: ");
    scanf("%d", &roll);
    roll--;

    if (roll < 0 || roll >= nStuds) {
        printf("Invalid roll number!\n");
        return;
    }

    printf("Enter new First Name: ");
    scanf("%s", studArray[roll].fname);

    printf("Enter new Last Name: ");
    scanf("%s", studArray[roll].lname);

    printf("Enter new Address: ");
    scanf("%s", studArray[roll].address);

    printf("Enter new Mobile Number: ");
    scanf("%u", &studArray[roll].mobile);

    printf("Details updated successfully!\n");
}

void dispMeritList() {
    struct student temp;

    for (int i = 0; i < nStuds - 1; i++) {
        for (int j = i + 1; j < nStuds; j++) {
            if (studArray[j].gpa > studArray[i].gpa) {
                temp = studArray[i];
                studArray[i] = studArray[j];
                studArray[j] = temp;
            }
        }
    }

    printf("\n------- Merit List (Highest GPA First) -------\n");
    displayStuds();
}

float calcGPA(char g[]) {
    float score = 0;

    for (int i = 0; i < 5; i++) {
        switch (g[i]) {
            case 'A': score += 10; break;
            case 'B': score += 8; break;
            case 'C': score += 6; break;
            case 'D': score += 4; break;
            case 'F': score += 0; break;
            default: score += 0;
        }
    }
    return score / 5.0;
}
