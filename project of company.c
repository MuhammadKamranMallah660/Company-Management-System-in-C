#include<stdio.h>   // Library for input and output (like printf and scanf)
#include<stdlib.h>  // Library for standard functions (like exit and system)
#include<conio.h>   // Library for console input/output (like getch)
#include<string.h>  // Library for handling text/strings (like strcmp)

// Define a structure to hold all information for one employee
struct employeedata {
    int EmpID;              // Whole number for Employee ID
    char Name[80];          // Text array for Employee Name (up to 80 characters)
    int Age;                // Whole number for Employee Age
    char DateOfJoining[20]; // Text for the joining date
    char Designation[50];   // Text for Job Title/Position
    float Salary;           // Decimal number for Monthly Salary
} s; // 's' is the variable name for this structure

// List of functions used in the program (Function Prototypes)
void Login(void);       // Function for the login screen
void Menu(void);        // Function for the main options menu
void Add(void);         // Function to save a new employee
void Display(void);     // Function to show all saved employees
void Delete(void);      // Function to remove an employee record
void Search(void);      // Function to find one specific employee
void Update(void);      // Function to change existing employee details
void Count(void);       // Function to see total number of employees
void TotalPayroll(void); // Function to calculate total company spending

// The main starting point of every C program
int main() {
    Login(); // Call the Login function first
    return 0; // Tell the computer the program finished successfully
}

// Function to clean up extra "Enter" keys left in computer memory
void clearBuffer() {
    int c; // Temporary variable to hold a character
    while ((c = getchar()) != '\n' && c != EOF); // Keep reading characters until we hit a New Line
}

// Function to remove the hidden "Enter" character that fgets() catches
void removeNewline(char *str) {
    str[strcspn(str, "\n")] = 0; // Find the '\n' and replace it with a 'Null' (end of string)
}

// The Security/Login screen function
void Login() {
    system("cls"); // Clear the computer screen
    char username[20], password[20]; // Storage for what the user types
    char ch; // Storage for one character at a time
    int i = 0; // Counter for the password characters

    printf("\n--- COMPANY MANAGEMENT LOGIN ---\n"); // Print header
    printf("Username: "); // Ask for username
    scanf("%s", username); // Save the username text
    printf("Password: "); // Ask for password

    // Loop to hide password characters with asterisks (*)
    while ((ch = getch()) != 13) { // 13 is the 'Enter' key; keep looping until it's pressed
        if (ch == 8) { // 8 is the 'Backspace' key
            if (i > 0) { // If there are characters to delete
                i--; // Move counter back
                printf("\b \b"); // Visually erase one asterisk from the screen
            }
        } else { // If any other key is pressed
            password[i++] = ch; // Store the real character in the password array
            printf("*"); // Print a star instead of the real letter
        }
    }
    password[i] = '\0'; // Add a "Stop" marker at the end of the password string

    // Compare typed details with the secret credentials
    if (strcmp(username, "admin") == 0 && strcmp(password, "admin123") == 0) {
        printf("\n\nLogin Successful!"); // Tell user it worked
        getch(); // Wait for any key press
        Menu(); // Take user to the Main Menu
    } else {
        printf("\n\nInvalid Credentials. Try again.\n"); // Error message
        getch(); // Wait for any key press
        Login(); // Start the Login function over again
    }
}

// The Main Menu screen function
void Menu() {
    system("cls"); // Clear the screen
    int choice; // Storage for the menu number selected
    printf("\n--- COMPANY MANAGEMENT SYSTEM ---\n"); // Header
    printf("1: Add Employee\n"); // Option 1
    printf("2: Display All Records\n"); // Option 2
    printf("3: Search Employee\n"); // Option 3
    printf("4: Delete Employee\n"); // Option 4
    printf("5: Update Employee/Salary\n"); // Option 5
    printf("6: Count Records\n"); // Option 6
    printf("7: View Total Payroll\n"); // Option 7
    printf("8: Logout\n"); // Option 8
    printf("0: Exit\n"); // Option 0
    printf("Select: "); // Prompt
    scanf("%d", &choice); // Save the choice number
    clearBuffer(); // Clean the memory so fgets() works later

    // Decide which function to run based on the choice
    switch (choice) {
        case 0: exit(0); // Close the program
        case 1: Add(); break; // Run the Add function
        case 2: Display(); break; // Run the Display function
        case 3: Search(); break; // Run the Search function
        case 4: Delete(); break; // Run the Delete function
        case 5: Update(); break; // Run the Update function
        case 6: Count(); break; // Run the Count function
        case 7: TotalPayroll(); break; // Run the Payroll function
        case 8: Login(); break; // Go back to Login screen
        default: Menu(); break; // If wrong number, show menu again
    }
}

// Function to save a new employee to the file
void Add() {
    system("cls"); // Clear screen
    FILE *fp = fopen("data.txt", "ab"); // Open file in 'Append Binary' (adds to end of file)
    if (fp == NULL) { printf("Error!"); getch(); Menu(); } // If file won't open, go back

    printf("Enter Employee ID: "); // Prompt
    scanf("%d", &s.EmpID); // Save ID
    clearBuffer(); // Clear memory

    printf("Enter Name: "); // Prompt
    fgets(s.Name, 80, stdin); // Read full name (including spaces)
    removeNewline(s.Name); // Clean up the name string

    printf("Enter Age: "); // Prompt
    scanf("%d", &s.Age); // Save Age
    clearBuffer(); // Clear memory

    printf("Enter Designation: "); // Prompt
    fgets(s.Designation, 50, stdin); // Read full job title
    removeNewline(s.Designation); // Clean up the title string

    printf("Enter Salary: "); // Prompt
    scanf("%f", &s.Salary); // Save Salary
    clearBuffer(); // Clear memory

    printf("Enter Date of Joining (DD/MM/YYYY): "); // Prompt
    fgets(s.DateOfJoining, 20, stdin); // Read the date string
    removeNewline(s.DateOfJoining); // Clean up the date string

    fwrite(&s, sizeof(s), 1, fp); // Write the whole 's' structure into the file
    fclose(fp); // Close the file to save it
    printf("\nRecord Added Successfully!"); // Success message
    getch(); // Wait for key press
    Menu(); // Return to Menu
}

// Function to read and show all employees in a list
void Display() {
    system("cls"); // Clear screen
    FILE *fp = fopen("data.txt", "rb"); // Open file in 'Read Binary' mode
    if (fp == NULL) { // If file doesn't exist
        printf("No records found."); // Error message
    } else {
        // Print the table headers (the %-7s etc. creates neat columns)
        printf("%-7s %-20s %-5s %-15s %-12s %-10s\n", "ID", "Name", "Age", "Designation", "Salary", "Join Date");
        printf("--------------------------------------------------------------------------------------\n");
        while (fread(&s, sizeof(s), 1, fp)) { // Keep reading one record at a time until the end
            printf("%-7d %-20s %-5d %-15s %-12.2f %-10s\n", s.EmpID, s.Name, s.Age, s.Designation, s.Salary, s.DateOfJoining);
        }
        fclose(fp); // Close the file
    }
    getch(); // Wait for key press
    Menu(); // Return to Menu
}

// Function to calculate total company spending on salaries
void TotalPayroll() {
    system("cls"); // Clear screen
    FILE *fp = fopen("data.txt", "rb"); // Open file for reading
    double total = 0; // Variable to add up all salaries (start at zero)
    if (fp == NULL) { // If no file
        printf("No records found."); // Message
    } else {
        while (fread(&s, sizeof(s), 1, fp)) { // Read every record
            total += s.Salary; // Add this employee's salary to the running total
        }
        // Print the payroll report
        printf("\n====================================\n");
        printf("      COMPANY TOTAL PAYROLL         \n");
        printf("====================================\n");
        printf("Total Monthly Expenditure: %.2f\n", total); // Show monthly sum
        printf("Total Yearly Expenditure:  %.2f\n", total * 12); // Monthly times 12
        printf("====================================\n");
        fclose(fp); // Close file
    }
    getch(); // Wait for key press
    Menu(); // Return to Menu
}

// Function to find a specific employee by their ID
void Search() {
    int id, found = 0; // ID to look for and a 'flag' to see if we found it
    system("cls"); // Clear screen
    FILE *fp = fopen("data.txt", "rb"); // Open file for reading
    if (fp == NULL) { printf("No records!"); getch(); Menu(); }

    printf("Enter Employee ID to search: "); // Prompt
    scanf("%d", &id); // Save search ID

    while (fread(&s, sizeof(s), 1, fp)) { // Look through every record in file
        if (s.EmpID == id) { // If the ID in file matches the ID we want
            found = 1; // Mark as found
            printf("\n--- Record Found ---\n"); // Header
            printf("ID: %d\nName: %s\nDesignation: %s\nSalary: %.2f\nAge: %d\nJoined: %s\n", 
                    s.EmpID, s.Name, s.Designation, s.Salary, s.Age, s.DateOfJoining);
            break; // Stop looking because we found it
        }
    }
    if (!found) printf("\nEmployee not found."); // If loop finished without finding ID
    fclose(fp); // Close file
    getch(); // Wait
    Menu(); // Return to Menu
}

// Function to delete an employee record
void Delete() {
    system("cls"); // Clear screen
    int id, found = 0; // ID to delete and found marker
    FILE *fp, *ft; // 'fp' is original file, 'ft' is a temporary file
    fp = fopen("data.txt", "rb"); // Open original
    ft = fopen("temp.txt", "wb"); // Create/Open temp file for writing

    if (fp == NULL) { printf("No records!"); getch(); Menu(); }

    printf("Enter ID to delete: "); // Prompt
    scanf("%d", &id); // Save ID

    while (fread(&s, sizeof(s), 1, fp)) { // Read every record from original file
        if (s.EmpID == id) found = 1; // If it's the one we want to delete, just mark it (don't copy it)
        else fwrite(&s, sizeof(s), 1, ft); // If it's NOT the one to delete, copy it to the temp file
    }
    fclose(fp); // Close original
    fclose(ft); // Close temp

    if (found) { // If we successfully skipped one record
        remove("data.txt"); // Delete the old file
        rename("temp.txt", "data.txt"); // Change temp file's name to data.txt
        printf("\nRecord deleted."); // Success
    } else {
        remove("temp.txt"); // Delete the temp file (it was just a copy anyway)
        printf("\nRecord not found."); // Error
    }
    getch(); // Wait
    Menu(); // Return to Menu
}

// Function to change details of an existing employee
void Update() {
    system("cls"); // Clear screen
    int id, found = 0; // ID and found marker
    FILE *fp, *ft; // Original and Temp files
    fp = fopen("data.txt", "rb"); // Open original
    ft = fopen("temp.txt", "wb"); // Create temp

    if (fp == NULL) { printf("No records!"); getch(); Menu(); }

    printf("Enter ID to update: "); // Ask for ID
    scanf("%d", &id); // Save it
    clearBuffer(); // Clear memory

    while (fread(&s, sizeof(s), 1, fp)) { // Read all records
        if (s.EmpID == id) { // If it's the record we want to change
            found = 1; // Mark as found
            printf("Enter New Name: "); // Ask for new name
            fgets(s.Name, 80, stdin); removeNewline(s.Name);

            printf("Enter New Age: "); // Ask for new age
            scanf("%d", &s.Age); clearBuffer();

            printf("Enter New Designation: "); // Ask for new title
            fgets(s.Designation, 50, stdin); removeNewline(s.Designation);

            printf("Enter New Salary: "); // Ask for new pay
            scanf("%f", &s.Salary); clearBuffer();

            printf("Enter New Join Date: "); // Ask for new date
            fgets(s.DateOfJoining, 20, stdin); removeNewline(s.DateOfJoining);
        }
        fwrite(&s, sizeof(s), 1, ft); // Write the (potentially updated) record to temp file
    }
    fclose(fp); // Close original
    fclose(ft); // Close temp

    if (found) { // If we updated something
        remove("data.txt"); // Delete old
        rename("temp.txt", "data.txt"); // Rename temp to data.txt
        printf("\nRecord updated."); // Success
    } else {
        remove("temp.txt"); // Clean up
        printf("\nRecord not found."); // Error
    }
    getch(); // Wait
    Menu(); // Return to Menu
}

// Function to see how many total employees are in the file
void Count() {
    system("cls"); // Clear screen
    FILE *fp = fopen("data.txt", "rb"); // Open file
    if (fp == NULL) printf("Total: 0"); // If no file, count is zero
    else {
        fseek(fp, 0, SEEK_END); // Jump to the very end of the file
        // Calculate: (Total file size) divided by (size of one structure)
        int n = ftell(fp) / sizeof(struct employeedata); 
        printf("Total Employees: %d", n); // Show the result
        fclose(fp); // Close file
    }
    getch(); // Wait
    Menu(); // Return to Menu
}