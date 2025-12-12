#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 200
#define MAX_COURSES_PER_STUDENT 50
#define MAX_INVENTORY 200
#define MAX_TRANSACTIONS 500
#define MAX_RESEARCH 200
#define NAME_LEN 64
#define DESC_LEN 128
#define COURSE_CODE_LEN 16
#define TYPE_LEN 24

typedef struct
{
    char code[COURSE_CODE_LEN];
    char name[NAME_LEN];
    int credits;
    int semester;
    float grade_point;
    int is_completed;
} CourseEnrollment;

typedef struct
{
    int roll_no;
    char name[NAME_LEN];
    char address[DESC_LEN];
    CourseEnrollment courses[MAX_COURSES_PER_STUDENT];
    int course_count;
    float semester_gpa[12];
    int semester_credits[12];
    float cgpa;
    int max_semesters_recorded;
} Student;

typedef struct
{
    int item_id;
    char name[NAME_LEN];
    char location[NAME_LEN];
    int quantity;
} InventoryItem;

typedef enum
{
    TRANS_GRANT = 1,
    TRANS_CONSULTANCY,
    TRANS_OTHER_INCOME,
    TRANS_EXPENSE
} TransType;

typedef struct
{
    int trans_id;
    TransType type;
    char description[DESC_LEN];
    float amount;
    int linked_student_roll;
} Transaction;

typedef struct
{
    char title[DESC_LEN];
    char type[TYPE_LEN];
    char author_lead[NAME_LEN];
} ResearchItem;

static Student students[MAX_STUDENTS];
static int s_count = 0;
static InventoryItem inventory[MAX_INVENTORY];
static int i_count = 0;
static int next_item_id = 1;
static Transaction cashbook[MAX_TRANSACTIONS];
static int t_count = 0;
static int next_trans_id = 1;
static ResearchItem research[MAX_RESEARCH];
static int r_count = 0;

void readLine(char *buf, int size)
{
    if (!fgets(buf, size, stdin))
    {
        buf[0] = '\0';
        return;
    }
    size_t len = strlen(buf);
    if (len && buf[len - 1] == '\n')
        buf[len - 1] = '\0';
}

int readInt(const char *prompt, int *out)
{
    char buf[128];
    printf("%s", prompt);
    readLine(buf, sizeof(buf));
    if (sscanf(buf, "%d", out) == 1)
        return 1;
    return 0;
}

int readFloat(const char *prompt, float *out)
{
    char buf[128];
    printf("%s", prompt);
    readLine(buf, sizeof(buf));
    if (sscanf(buf, "%f", out) == 1)
        return 1;
    return 0;
}

int findStudentIndex(int roll)
{
    for (int i = 0; i < s_count; ++i)
        if (students[i].roll_no == roll)
            return i;
    return -1;
}

void computeGPAandCGPA(int s_idx)
{
    Student *S = &students[s_idx];
    int max_sem = 0;
    for (int i = 0; i < 12; ++i)
    {
        S->semester_gpa[i] = 0.0f;
        S->semester_credits[i] = 0;
    }
    float sem_points[12] = {0.0f};
    int sem_credits[12] = {0};
    for (int i = 0; i < S->course_count; ++i)
    {
        CourseEnrollment *c = &S->courses[i];
        if (c->is_completed && c->grade_point >= 0.0f)
        {
            int sem_idx = (c->semester - 1);
            if (sem_idx < 0)
                continue;
            if (sem_idx >= 12)
                sem_idx = 11;
            sem_points[sem_idx] += (c->grade_point * c->credits);
            sem_credits[sem_idx] += c->credits;
            if (c->semester > max_sem)
                max_sem = c->semester;
        }
    }
    float total_points = 0.0f;
    int total_credits = 0;
    for (int sem = 0; sem < 12; ++sem)
    {
        if (sem_credits[sem] > 0)
        {
            S->semester_gpa[sem] = sem_points[sem] / sem_credits[sem];
            S->semester_credits[sem] = sem_credits[sem];
            total_points += sem_points[sem];
            total_credits += sem_credits[sem];
        }
        else
        {
            S->semester_gpa[sem] = 0.0f;
            S->semester_credits[sem] = 0;
        }
    }
    S->max_semesters_recorded = max_sem;
    if (total_credits > 0)
        S->cgpa = total_points / total_credits;
    else
        S->cgpa = 0.0f;
}

void studentAdmit()
{
    if (s_count >= MAX_STUDENTS)
    {
        printf("Cannot admit more students. Limit reached.\n");
        return;
    }
    int roll;
    if (!readInt("Enter Roll No: ", &roll))
    {
        printf("Invalid roll number input.\n");
        return;
    }
    if (findStudentIndex(roll) != -1)
    {
        printf("A student with this roll number already exists. Admission cancelled.\n");
        return;
    }
    Student *S = &students[s_count];
    S->roll_no = roll;
    printf("Enter Name: ");
    readLine(S->name, NAME_LEN);
    printf("Enter Address: ");
    readLine(S->address, DESC_LEN);
    S->course_count = 0;
    S->cgpa = 0.0f;
    S->max_semesters_recorded = 0;
    for (int i = 0; i < 12; ++i)
        S->semester_gpa[i] = 0.0f, S->semester_credits[i] = 0;
    s_count++;
    printf("Student admitted successfully.\n");
}

void studentRegisterCourses()
{
    int roll;
    if (!readInt("Enter Roll No to register courses: ", &roll))
        return;
    int idx = findStudentIndex(roll);
    if (idx == -1)
    {
        printf("Student not found.\n");
        return;
    }
    Student *S = &students[idx];
    printf("Registering courses for %s (Roll %d)\n", S->name, S->roll_no);
    if (S->course_count >= MAX_COURSES_PER_STUDENT)
    {
        printf("Student has reached maximum course registrations.\n");
        return;
    }
    char cont = 'y';
    while ((cont == 'y' || cont == 'Y') && S->course_count < MAX_COURSES_PER_STUDENT)
    {
        CourseEnrollment *c = &S->courses[S->course_count];
        printf("Enter Course Code: ");
        readLine(c->code, COURSE_CODE_LEN);
        printf("Enter Course Name: ");
        readLine(c->name, NAME_LEN);
        if (!readInt("Enter Credits (integer): ", &c->credits))
        {
            printf("Invalid credits. Aborting this course addition.\n");
            continue;
        }
        if (!readInt("Enter Semester number (1..12): ", &c->semester))
        {
            c->semester = 1;
        }
        if (c->semester < 1)
            c->semester = 1;
        if (c->semester > 12)
            c->semester = 12;
        c->grade_point = -1.0f;
        c->is_completed = 0;
        S->course_count++;
        char buf[8];
        printf("Add another course for this student? (y/n): ");
        readLine(buf, sizeof(buf));
        if (buf[0])
            cont = buf[0];
        else
            cont = 'n';
    }
    printf("Registration completed. Total courses for student: %d\n", S->course_count);
}

void enterGrades()
{
    int roll;
    if (!readInt("Enter Roll No for grading: ", &roll))
        return;
    int idx = findStudentIndex(roll);
    if (idx == -1)
    {
        printf("Student not found.\n");
        return;
    }
    Student *S = &students[idx];
    if (S->course_count == 0)
    {
        printf("No courses registered for this student.\n");
        return;
    }
    printf("You will be asked grade points for courses that are not yet graded.\n");
    for (int i = 0; i < S->course_count; ++i)
    {
        CourseEnrollment *c = &S->courses[i];
        printf("\nCourse: %s (%s) Sem: %d Credits: %d\n",
               c->name, c->code, c->semester, c->credits);
        if (c->is_completed && c->grade_point >= 0.0f)
        {
            printf(" -> Already graded: %.2f\n", c->grade_point);
            continue;
        }
        float gp;
        if (!readFloat("Enter Grade Point (0.0 - 10.0): ", &gp))
        {
            printf("Invalid input, skipping.\n");
            continue;
        }
        if (gp < 0.0f)
            gp = 0.0f;
        if (gp > 10.0f)
            gp = 10.0f;
        c->grade_point = gp;
        c->is_completed = 1;
    }
    computeGPAandCGPA(idx);
    printf("\n--- Semester GPA Summary for %s (Roll %d) ---\n", S->name, S->roll_no);
    for (int sem = 0; sem < S->max_semesters_recorded; ++sem)
    {
        if (S->semester_credits[sem] > 0)
        {
            printf("Semester %d: GPA = %.3f  (Credits: %d)\n", sem + 1, S->semester_gpa[sem], S->semester_credits[sem]);
        }
    }
    printf("Calculated CGPA: %.3f\n", S->cgpa);
}

void queryStudentDetails()
{
    int roll;
    if (!readInt("Enter Roll No to query: ", &roll))
        return;
    int idx = findStudentIndex(roll);
    if (idx == -1)
    {
        printf("Student not found.\n");
        return;
    }
    Student *S = &students[idx];
    computeGPAandCGPA(idx);
    printf("\n--- Student Details ---\n");
    printf("Name: %s\nRoll: %d\nAddress: %s\n", S->name, S->roll_no, S->address);
    printf("CGPA: %.3f\n", S->cgpa);
    printf("Courses (%d):\n", S->course_count);
    for (int i = 0; i < S->course_count; ++i)
    {
        CourseEnrollment *c = &S->courses[i];
        printf(" [%s] %s | Sem %d | Cred: %d | Grade: ",
               c->code, c->name, c->semester, c->credits);
        if (c->is_completed && c->grade_point >= 0.0f)
            printf("%.2f", c->grade_point);
        else
            printf("Not Graded");
        printf(" | Status: %s\n", c->is_completed ? "Completed" : "Current/Backlog");
    }
    printf("\nSemester GPAs:\n");
    for (int sem = 0; sem < S->max_semesters_recorded; ++sem)
    {
        if (S->semester_credits[sem] > 0)
            printf(" Sem %d : GPA %.3f (Credits %d)\n", sem + 1, S->semester_gpa[sem], S->semester_credits[sem]);
    }
}

void inventoryAddItem()
{
    if (i_count >= MAX_INVENTORY)
    {
        printf("Inventory full.\n");
        return;
    }
    InventoryItem *it = &inventory[i_count];
    it->item_id = next_item_id++;
    printf("Enter Item Name: ");
    readLine(it->name, NAME_LEN);
    printf("Enter Location: ");
    readLine(it->location, NAME_LEN);
    if (!readInt("Enter Quantity: ", &it->quantity))
        it->quantity = 0;
    i_count++;
    printf("Item added. ID = %d\n", it->item_id);
}

void inventoryView()
{
    if (i_count == 0)
    {
        printf("No inventory items.\n");
        return;
    }
    printf("\nID | Name%-20s | Location%-15s | Qty\n", "");
    printf("---------------------------------------------------------\n");
    for (int i = 0; i < i_count; ++i)
    {
        InventoryItem *it = &inventory[i];
        printf("%3d | %-20s | %-15s | %d\n", it->item_id, it->name, it->location, it->quantity);
    }
}

int inventoryIndexById(int id)
{
    for (int i = 0; i < i_count; ++i)
        if (inventory[i].item_id == id)
            return i;
    return -1;
}

void inventoryUpdate()
{
    int id;
    if (!readInt("Enter Item ID to update quantity: ", &id))
        return;
    int idx = inventoryIndexById(id);
    if (idx == -1)
    {
        printf("Item not found.\n");
        return;
    }
    if (!readInt("Enter new Quantity: ", &inventory[idx].quantity))
    {
        printf("Invalid quantity.\n");
        return;
    }
    printf("Quantity updated.\n");
}

void inventoryDelete()
{
    int id;
    if (!readInt("Enter Item ID to delete: ", &id))
        return;
    int idx = inventoryIndexById(id);
    if (idx == -1)
    {
        printf("Item not found.\n");
        return;
    }
    for (int i = idx; i < i_count - 1; ++i)
        inventory[i] = inventory[i + 1];
    i_count--;
    printf("Item deleted.\n");
}

const char *transTypeName(TransType t)
{
    switch (t)
    {
    case TRANS_GRANT:
        return "GRANT";
    case TRANS_CONSULTANCY:
        return "CONSULTANCY";
    case TRANS_OTHER_INCOME:
        return "OTHER_INCOME";
    case TRANS_EXPENSE:
        return "EXPENSE";
    default:
        return "UNKNOWN";
    }
}

void financeAddTransaction()
{
    if (t_count >= MAX_TRANSACTIONS)
    {
        printf("Transaction log full.\n");
        return;
    }
    Transaction *tr = &cashbook[t_count];
    tr->trans_id = next_trans_id++;
    printf("Select Type: 1=GRANT, 2=CONSULTANCY, 3=OTHER_INCOME, 4=EXPENSE\n");
    int tchoice;
    if (!readInt("Choice: ", &tchoice))
        return;
    if (tchoice < 1 || tchoice > 4)
    {
        printf("Invalid choice.\n");
        return;
    }
    tr->type = (TransType)tchoice;
    printf("Description: ");
    readLine(tr->description, DESC_LEN);
    if (!readFloat("Amount: ", &tr->amount))
    {
        printf("Invalid amount.\n");
        return;
    }
    printf("Link to Student Roll? Enter roll number or 0 for none: ");
    int link;
    if (!readInt("", &link))
        link = 0;
    if (link != 0 && findStudentIndex(link) == -1)
    {
        printf("Student not found. Transaction will be recorded without student link.\n");
        tr->linked_student_roll = 0;
    }
    else
    {
        tr->linked_student_roll = link;
    }
    t_count++;
    printf("Transaction recorded. ID = %d\n", tr->trans_id);
}

void financeViewAll()
{
    if (t_count == 0)
    {
        printf("No transactions yet.\n");
        return;
    }
    float income = 0.0f, expense = 0.0f;
    printf("\nID | Type          | Amount     | LinkedRoll | Description\n");
    printf("---------------------------------------------------------------\n");
    for (int i = 0; i < t_count; ++i)
    {
        Transaction *tr = &cashbook[i];
        printf("%3d | %-13s | %10.2f | %10d | %s\n",
               tr->trans_id, transTypeName(tr->type), tr->amount, tr->linked_student_roll, tr->description);
        if (tr->type == TRANS_EXPENSE)
            expense += tr->amount;
        else
            income += tr->amount;
    }
    printf("---------------------------------------------------------------\n");
    printf("TOTAL INCOME: %.2f\nTOTAL EXPENSE: %.2f\nBALANCE: %.2f\n", income, expense, income - expense);
}

void financeQueryByStudent()
{
    int roll;
    if (!readInt("Enter Roll No to view linked transactions: ", &roll))
        return;
    int idx = findStudentIndex(roll);
    if (idx == -1)
    {
        printf("Student not found.\n");
        return;
    }
    float income = 0.0f, expense = 0.0f;
    int found = 0;
    printf("\nTransactions linked to Roll %d:\n", roll);
    for (int i = 0; i < t_count; ++i)
    {
        Transaction *tr = &cashbook[i];
        if (tr->linked_student_roll == roll)
        {
            found = 1;
            printf("ID %d | %-10s | %.2f | %s\n", tr->trans_id, transTypeName(tr->type), tr->amount, tr->description);
            if (tr->type == TRANS_EXPENSE)
                expense += tr->amount;
            else
                income += tr->amount;
        }
    }
    if (!found)
        printf("No linked transactions for this student.\n");
    else
    {
        printf("Student Income: %.2f  Student Expenditure: %.2f  Net: %.2f\n", income, expense, income - expense);
    }
}

void researchAdd()
{
    if (r_count >= MAX_RESEARCH)
    {
        printf("Research DB full.\n");
        return;
    }
    ResearchItem *ri = &research[r_count];
    printf("Type (Project/Publication): ");
    readLine(ri->type, TYPE_LEN);
    printf("Title: ");
    readLine(ri->title, DESC_LEN);
    printf("Author / Lead: ");
    readLine(ri->author_lead, NAME_LEN);
    r_count++;
    printf("Research entry added.\n");
}

void researchView()
{
    if (r_count == 0)
    {
        printf("No research entries.\n");
        return;
    }
    printf("\nType\t\tLead\t\tTitle\n");
    printf("----------------------------------------------------------\n");
    for (int i = 0; i < r_count; ++i)
    {
        printf("%-12s\t%-12s\t%s\n", research[i].type, research[i].author_lead, research[i].title);
    }
}

void studentModuleMenu()
{
    while (1)
    {
        printf("\n--- STUDENT MODULE ---\n");
        printf("1. Admit New Student\n");
        printf("2. Course Registration (by Semester)\n");
        printf("3. Enter Grades & Calculate GPA/CGPA\n");
        printf("4. Query Student Details (by Roll No)\n");
        printf("5. Back\n");
        int ch;
        if (!readInt("Enter choice: ", &ch))
        {
            printf("Invalid\n");
            continue;
        }
        switch (ch)
        {
        case 1:
            studentAdmit();
            break;
        case 2:
            studentRegisterCourses();
            break;
        case 3:
            enterGrades();
            break;
        case 4:
            queryStudentDetails();
            break;
        case 5:
            return;
        default:
            printf("Invalid choice.\n");
        }
    }
}

void inventoryModuleMenu()
{
    while (1)
    {
        printf("\n--- INVENTORY MODULE ---\n");
        printf("1. Add New Item\n");
        printf("2. View Inventory\n");
        printf("3. Update Quantity\n");
        printf("4. Delete Item\n");
        printf("5. Back\n");
        int ch;
        if (!readInt("Enter choice: ", &ch))
        {
            printf("Invalid\n");
            continue;
        }
        switch (ch)
        {
        case 1:
            inventoryAddItem();
            break;
        case 2:
            inventoryView();
            break;
        case 3:
            inventoryUpdate();
            break;
        case 4:
            inventoryDelete();
            break;
        case 5:
            return;
        default:
            printf("Invalid choice.\n");
        }
    }
}

void financeModuleMenu()
{
    while (1)
    {
        printf("\n--- FINANCE MODULE ---\n");
        printf("1. Add Transaction (Income/Expense)\n");
        printf("2. View Cash Book (All)\n");
        printf("3. Query Transactions by Student Roll\n");
        printf("4. Back\n");
        int ch;
        if (!readInt("Enter choice: ", &ch))
        {
            printf("Invalid\n");
            continue;
        }
        switch (ch)
        {
        case 1:
            financeAddTransaction();
            break;
        case 2:
            financeViewAll();
            break;
        case 3:
            financeQueryByStudent();
            break;
        case 4:
            return;
        default:
            printf("Invalid choice.\n");
        }
    }
}

void researchModuleMenu()
{
    while (1)
    {
        printf("\n--- RESEARCH & PUBLICATIONS ---\n");
        printf("1. Add Project/Publication\n");
        printf("2. View List\n");
        printf("3. Back\n");
        int ch;
        if (!readInt("Enter choice: ", &ch))
        {
            printf("Invalid\n");
            continue;
        }
        switch (ch)
        {
        case 1:
            researchAdd();
            break;
        case 2:
            researchView();
            break;
        case 3:
            return;
        default:
            printf("Invalid choice.\n");
        }
    }
}

int main()
{
    printf("============================================\n");
    printf(" UNIVERSITY DEPARTMENT INFORMATION MGMT SYS\n");
    printf("============================================\n");
    while (1)
    {
        printf("\n--- MAIN MENU ---\n");
        printf("1. Student Management\n");
        printf("2. Inventory Management\n");
        printf("3. Department Finance (Cash Book)\n");
        printf("4. Research & Publications\n");
        printf("5. Exit\n");
        int choice;
        if (!readInt("Enter your choice: ", &choice))
        {
            printf("Invalid\n");
            continue;
        }
        switch (choice)
        {
        case 1:
            studentModuleMenu();
            break;
        case 2:
            inventoryModuleMenu();
            break;
        case 3:
            financeModuleMenu();
            break;
        case 4:
            researchModuleMenu();
            break;
        case 5:
            printf("Exiting. Goodbye!\n");
            exit(0);
        default:
            printf("Invalid choice. Try again.\n");
        }
    }
    return 0;
}
