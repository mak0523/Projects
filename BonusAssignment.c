#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Employee {
    char name[101];
    int id;
    float salary;
    char department[51];
    int yearsOfExperience;
    float performanceScore;
    struct Employee* next;  // Pointer to the next node
} Employee;

// Helper function to calculate performance score
void calculatePerformanceScore(Employee* emp) {
    emp->performanceScore = (0.3 * emp->yearsOfExperience) + (0.7 * emp->salary / 1000);
}

// Function to add a new employee
Employee* addEmployee(Employee* head) {
    Employee* newEmp = (Employee*)malloc(sizeof(Employee));
    if (!newEmp) {
        printf("Memory allocation failed.\n");
        return head;
    }

    printf("Enter name of employee: ");
    fgets(newEmp->name, 101, stdin);
    newEmp->name[strcspn(newEmp->name, "\n")] = '\0';

    printf("Enter employee ID: ");
    scanf("%d", &newEmp->id);

    printf("Enter salary: ");
    scanf("%f", &newEmp->salary);
    getchar();  // Clear newline

    printf("Enter department: ");
    fgets(newEmp->department, 51, stdin);
    newEmp->department[strcspn(newEmp->department, "\n")] = '\0';

    printf("Enter years of experience: ");
    scanf("%d", &newEmp->yearsOfExperience);
    getchar();  // Clear newline

    calculatePerformanceScore(newEmp);
    newEmp->next = head;
    return newEmp;
}

// Function to update an existing employee's details
void updateEmployee(Employee* head) {
    int id;
    printf("Enter Employee ID to update: ");
    scanf("%d", &id);
    getchar();

    Employee* current = head;
    while (current) {
        if (current->id == id) {
            printf("Enter new salary: ");
            scanf("%f", &current->salary);
            getchar();

            printf("Enter new department: ");
            fgets(current->department, 51, stdin);
            current->department[strcspn(current->department, "\n")] = '\0';

            calculatePerformanceScore(current);
            printf("Employee information updated successfully!\n");
            return;
        }
        current = current->next;
    }
    printf("Employee with ID %d not found.\n", id);
}

// Function to display all employees sorted by performance score
void displayEmployees(Employee* head) {
    // Sort employees into a temporary array
    Employee* sortedList = NULL;
    while (head) {
        Employee* current = head;
        head = head->next;

        if (!sortedList || current->performanceScore > sortedList->performanceScore) {
            current->next = sortedList;
            sortedList = current;
        } else {
            Employee* temp = sortedList;
            while (temp->next && temp->next->performanceScore > current->performanceScore) {
                temp = temp->next;
            }
            current->next = temp->next;
            temp->next = current;
        }
    }

    printf("Employee Records (sorted by Performance Score):\n");
    while (sortedList) {
        printf("Name: %s\n", sortedList->name);
        printf("Employee ID: %d\n", sortedList->id);
        printf("Salary: %.2f\n", sortedList->salary);
        printf("Department: %s\n", sortedList->department);
        printf("Years of Experience: %d\n", sortedList->yearsOfExperience);
        printf("Performance Score: %.2f\n\n", sortedList->performanceScore);

        sortedList = sortedList->next;
    }
}

// Function to search for an employee by name
void searchEmployeeByName(Employee* head) {
    char name[101];
    printf("Enter name to search: ");
    fgets(name, 101, stdin);
    name[strcspn(name, "\n")] = '\0';

    printf("Search Results:\n");
    while (head) {
        if (strstr(head->name, name)) {
            printf("Name: %s\n", head->name);
            printf("Employee ID: %d\n", head->id);
            printf("Salary: %.2f\n", head->salary);
            printf("Department: %s\n", head->department);
            printf("Years of Experience: %d\n", head->yearsOfExperience);
            printf("Performance Score: %.2f\n\n", head->performanceScore);
        }
        head = head->next;
    }
}

// Free the linked list to avoid memory leaks
void freeEmployees(Employee* head) {
    while (head) {
        Employee* temp = head;
        head = head->next;
        free(temp);
    }
}

int main() {
    Employee* head = NULL;
    int choice;

    do {
        printf("\nEmployee Performance Management System\n");
        printf("1. Add Employee\n");
        printf("2. Update Employee\n");
        printf("3. Display All Employees\n");
        printf("4. Search Employee by Name\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();  // Clear newline

        switch (choice) {
            case 1:
                head = addEmployee(head);
                break;
            case 2:
                updateEmployee(head);
                break;
            case 3:
                displayEmployees(head);
                break;
            case 4:
                searchEmployeeByName(head);
                break;
            case 5:
                freeEmployees(head);
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}
