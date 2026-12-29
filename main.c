#include <stdio.h>
#include <time.h>
struct Deadline { 
char course[30]; 
char task[50]; 
int day; 
int month; 
int year; 
}; 
#define MAX_DEADLINES 100
struct Deadline deadlines[MAX_DEADLINES];
int deadlinecount = 0;

 #define RESET "\033[0m" 
#define GREEN "\033[32m" 
#define WHITE "\033[97m" 
#define GOLD "\033[33m" 
#define RED "\033[31m" 
#define BOLD "\033[1m" 
void printHeader() { 
    printf("\n"); 
 
    printf(GREEN BOLD); 
    printf("====================================================\n"); 
    printf(RESET); 
 
    printf(WHITE BOLD); 
    printf("             DEADLINE CLASH CHECKER\n"); 
    printf(RESET); 
 
    printf(GREEN); 
    printf("        Academic Deadline Management System\n"); 
    printf(RESET); 
 
    printf(GOLD BOLD); 
    printf("          PLAN SMART. STAY ORGANISED.\n"); 
    printf(RESET); 
 
    printf(GREEN BOLD); 
    printf("====================================================\n"); 
    printf(RESET); 
 
    printf("\n"); 
} 
 
 
void addDeadline() { 
 
    if (deadlinecount >= MAX_DEADLINES) { 
        printf("\nDeadline storage is full!\n"); 
        return; 
    } 
 
    struct Deadline *d = &deadlines[deadlinecount]; 
 
    printf("\nEnter course code: "); 
    scanf("%29s", d->course); 
 
    printf("Enter task description: "); 
    scanf("%49s", d->task); 
 
    printf("Enter deadline day: "); 
    scanf("%d", &d->day); 
 
    printf("Enter deadline month: "); 
    scanf("%d", &d->month); 
 
    printf("Enter deadline year: "); 
    scanf("%d", &d->year); 
 
    deadlinecount++; 
 
    printf("\nDeadline added successfully!\n"); 
} 
 
void viewDeadlines() { 
 
    if (deadlinecount == 0) { 
        printf("\nNo deadlines have been added yet.\n"); 
        return; 
    } 
 
    printf("\n========== ALL DEADLINES ==========\n"); 
 
    for (int i = 0; i < deadlinecount; i++) { 
 
        printf("\nDeadline %d\n", i + 1); 
        printf("Course: %s\n", deadlines[i].course); 
        printf("Task: %s\n", deadlines[i].task); 
        printf("Due date: %02d/%02d/%d\n", 
               deadlines[i].day, 
               deadlines[i].month, 
               deadlines[i].year); 
    } 
} 
 
void checkClashes() { 
 
    int clashFound = 0; 
 
    printf("\n========== DEADLINE CLASH CHECK ==========\n"); 
 
    for (int i = 0; i < deadlinecount; i++) { 
 
        for (int j = i + 1; j < deadlinecount; j++) { 
 
            if (deadlines[i].day == deadlines[j].day && 
                deadlines[i].month == deadlines[j].month && 
                deadlines[i].year == deadlines[j].year) { 
 
                printf("\nCLASH DETECTED!\n"); 
 
                printf("%s - %s\n", 
                       deadlines[i].course, 
                       deadlines[i].task); 
 
                printf("%s - %s\n", 
                       deadlines[j].course, 
                       deadlines[j].task); 
 
                printf("Due date: %02d/%02d/%d\n", 
                       deadlines[i].day, 
                       deadlines[i].month, 
                       deadlines[i].year); 
 
                clashFound = 1; 
            } 
        } 
    } 
 
    if (clashFound == 0) { 
        printf("\nNo deadline clashes found.\n"); 
    } 
} 
 void displayMenu() { 
    printf(GREEN BOLD "\n+--------------------------------------------------+\n" RESET); 
    printf(WHITE BOLD "                 MAIN MENU                         \n" RESET); 
    printf(GREEN BOLD "+--------------------------------------------------+\n" RESET); 
 
    printf(GOLD "\n  [1] " WHITE "Add New Deadline\n" RESET); 
    printf(GOLD "  [2] " WHITE "View All Deadlines\n" RESET); 
    printf(GOLD "  [3] " WHITE "Check Deadline Clashes\n" RESET); 
    printf(GOLD "  [4] " RED "Exit Application\n" RESET); 
    printf(GOLD "  [5] " WHITE "Edit Deadline\n" RESET); 
    printf(GOLD "  [6] " WHITE "Delete Deadline\n" RESET); 
    printf(GOLD "  [7] " WHITE "Sort Deadlines\n" RESET); 
    printf(GOLD "  [8] " WHITE "View Upcoming Deadlines\n" RESET); 
 
    printf(GREEN BOLD "\n+--------------------------------------------------+\n" RESET); 
    printf(WHITE BOLD "  Enter your choice: " RESET); 
} 
 
void editDeadline() { 
 
    int number; 
 
    if (deadlinecount == 0) { 
        printf("\nNo deadlines available to edit.\n"); 
        return; 
    } 
 
    viewDeadlines(); 
 
    printf("\nEnter the deadline number you want to edit: "); 
    scanf("%d", &number); 
 
    if (number < 1 || number > deadlinecount) { 
        printf("\nInvalid deadline number!\n"); 
        return; 
    } 
 
    number--; 
 
    printf("\nEnter new course code: "); 
    scanf("%29s", deadlines[number].course); 
 
    printf("Enter new task description: "); 
    scanf("%49s", deadlines[number].task); 
 
    printf("Enter new day: "); 
    scanf("%d", &deadlines[number].day); 
 
    printf("Enter new month: "); 
    scanf("%d", &deadlines[number].month); 
 
    printf("Enter new year: "); 
    scanf("%d", &deadlines[number].year); 
 
    printf("\nDeadline updated successfully!\n"); 
} 
 
void deleteDeadline() { 
 
    int number; 
 
    if (deadlinecount == 0) { 
        printf("\nNo deadlines available to delete.\n"); 
        return; 
    } 
 
    viewDeadlines(); 
 
    printf("\nEnter the deadline number you want to delete: "); 
    scanf("%d", &number); 
 
    if (number < 1 || number > deadlinecount) { 
        printf("\nInvalid deadline number!\n"); 
        return; 
    } 
 
    number--; 
 
    for (int i = number; i < deadlinecount - 1; i++) { 
        deadlines[i] = deadlines[i + 1]; 
    } 
 
    deadlinecount--; 
 
    printf("\nDeadline deleted successfully!\n"); 
} 
 void sortDeadlines() { 
    struct Deadline temp; 
 
    for (int i = 0; i < deadlinecount - 1; i++) { 
        for (int j = i + 1; j < deadlinecount; j++) { 
 
            if (deadlines[i].year > deadlines[j].year || 
               (deadlines[i].year == deadlines[j].year && 
                deadlines[i].month > deadlines[j].month) || 
               (deadlines[i].year == deadlines[j].year && 
                deadlines[i].month == deadlines[j].month && 
                deadlines[i].day > deadlines[j].day)) { 
 
                temp = deadlines[i]; 
                deadlines[i] = deadlines[j]; 
                deadlines[j] = temp; 
            } 
        } 
    } 
 
    printf("\nDeadlines sorted successfully!\n"); 
    viewDeadlines(); 
} 

void viewUpcoming() { 
    time_t now = time(NULL); 
    struct tm *today = localtime(&now); 
 
    int found = 0; 
 
    printf("\n========== UPCOMING DEADLINES ==========\n"); 
 
    for (int i = 0; i < deadlinecount; i++) { 
 
        if (deadlines[i].year > today->tm_year + 1900 || 
           (deadlines[i].year == today->tm_year + 1900 && 
            deadlines[i].month > today->tm_mon + 1) || 
           (deadlines[i].year == today->tm_year + 1900 && 
            deadlines[i].month == today->tm_mon + 1 && 
            deadlines[i].day >= today->tm_mday)) { 
 
            printf("\nCourse: %s\n", deadlines[i].course); 
            printf("Task: %s\n", deadlines[i].task); 
            printf("Due date: %02d/%02d/%d\n", 
                   deadlines[i].day, 
                   deadlines[i].month, 
                   deadlines[i].year); 
 
            found = 1; 
        } 
    } 
 
    if (found == 0) { 
        printf("\nNo upcoming deadlines available.\n"); 
    } 
} 
 void saveDeadlines() { 
    FILE *file = fopen("deadlines.txt", "w"); 
 
    if (file == NULL) { 
        printf("\nError saving deadlines!\n"); 
        return; 
    } 
 
    for (int i = 0; i < deadlinecount; i++) { 
        fprintf(file, "%s %s %d %d %d\n", 
                deadlines[i].course, 
                deadlines[i].task, 
                deadlines[i].day, 
                deadlines[i].month, 
                deadlines[i].year); 
    } 
 
    fclose(file); 
 
    printf("\nDeadlines saved successfully!\n"); 
} 
void loadDeadlines() { 
    FILE *file = fopen("deadlines.txt", "r"); 
 
    if (file == NULL) { 
        return; 
    } 
 
    while (fscanf(file, "%29s %49s %d %d %d", 
                  deadlines[deadlinecount].course, 
                  deadlines[deadlinecount].task, 
                  &deadlines[deadlinecount].day, 
                  &deadlines[deadlinecount].month, 
                  &deadlines[deadlinecount].year) == 5) { 
 
        deadlinecount++; 
 
        if (deadlinecount >= MAX_DEADLINES) { 
            break; 
        } 
    } 
 
    fclose(file); 
} 
 
int main() { 
 
    int choice; 
    loadDeadlines();
    printHeader();
 
    do { 
        displayMenu(); 
 
        scanf("%d", &choice); 
 
        switch (choice) { 
 
            case 1: 
                addDeadline(); 
                saveDeadlines();
                break; 
 
            case 2: 
                viewDeadlines(); 
                break; 
 
            case 3: 
                checkClashes(); 
                break; 
 
            case 4: 
                saveDeadlines();
                printf("\nThank you for using Deadline Clash Checker!\n"); 
                break; 
            case 5:
                editDeadline();
                saveDeadlines();
                break;
            case 6:
                deleteDeadline();
                saveDeadlines();
                break;
            case 7:
                sortDeadlines();
                 break;
            case 8:
                viewUpcoming();
                break;
            default: 
                printf("\nInvalid choice! Please try again.\n"); 
        } 
 
    } while (choice != 4); 
 
    return 0; 
} 
 

