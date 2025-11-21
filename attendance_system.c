/*
 * Project Name: CA2 Student Attendance Record System (SARS)
 * Description: A menu-driven C program to manage student records and attendance.
 * Features include adding/removing students, marking daily attendance,
 * generating reports, and file persistence (saving/loading).
 * Author: Amuthesan Rajaratnam
 * Descriptions are added thoughout the code for clarity
 * IDE Used: Visual Studio Code
 * Language Standard: C
 * OS Compatibility: Windows and Unix-based systems
 * Written on MAC using VS Code
 * Tested on MAC OS and Windows 11
 */

 #include <stdio.h> // Standard I/O
 #include <stdlib.h> // Standard Library 
 #include <string.h> // String Manipulation
 #include <ctype.h> //Character Handling
 
 //Constants & Configuration
 #define MAX_STUDENTS 100 // Max Number of Students
 #define MAX_DATES 365 // Max Number of Attendance Dates
 #define MAX_NAME_LEN 50 // Max Length for Student Names
 #define STUDENT_FILE "students.txt" // Student Records File
 #define ATTENDANCE_FILE "attendance.txt" // Attendance Records File
 
 //Data Structures
 typedef struct {
     int id;
     char name[MAX_NAME_LEN]; // Student Name
 } Student;
 
 //Global Variables
 Student students[MAX_STUDENTS];
 char dates[MAX_DATES][15]; // Stores date strings (YYYY-MM-DD)
 int attendance[MAX_STUDENTS][MAX_DATES]; // 0 = Absent, 1 = Present
 int student_count = 0; // Current number of students
 int date_count = 0; // Current number of dates recorded
 
 //Function Prototypes
 
 // Utility Functions
 void clear_screen(); // Clears terminal screen
 void pause_prompt(); // Pauses for user input
 void clear_input_buffer(); // Clears input buffer
 int find_student_index(int id); // Finds student index by ID
 int find_date_index(const char *date_str); // Finds date index by string
 
 // Data Management
 int add_student(int id, const char *name); // Adds a new student
 void remove_student(); // Removes a student by ID
 void list_students(); // Displays all students
 
 // Attendance Management
 int add_date(const char *date_str); // Adds a new date
 void mark_attendance(); // Core Logic to mark attendance
 void show_attendance_for_date(); // Report: Attendance by Date
 void show_student_summary(); // Report: Student Summary
 
 // File Handling
 void save_all_records(); // Saves all records to files
 void load_all_records(); // Loads all records from files
 
 // Menus
 void manage_roster_menu(); // Manage Roster Submenu
 void reports_menu(); // Reports Submenu
 void main_menu(); // Main Menu
 
 //Main Function 
 int main() {
     // [Scene 5] Load data on startup 
     load_all_records(); // Load existing data from files
     
     printf("Loading Student Attendance Record System...\n"); // 
     printf("Data files loaded successfully.\n"); //
     pause_prompt(); //
 
     int choice;
     int running = 1;
 
     while (running) {
         clear_screen();
         // [Scene 1] Main Menu Display 
         printf("========================================\n");
         printf(" Student Attendance Record System (SARS)\n");
         printf("========================================\n");
         printf(" [ 1 ] Manage Student Records\n");
         printf(" [ 2 ] Mark Daily Attendance\n");
         printf(" [ 3 ] Generate Attendance Report\n");
         printf(" [ 4 ] Save All Records\n");
         printf(" [ 5 ] Load All Records\n");
         printf(" [ 6 ] Exit\n");
         printf("========================================\n");
         printf("Enter your choice: ");
         
         if (scanf("%d", &choice) != 1) {
             clear_input_buffer();
             choice = 0; // Force default case
         }
 
         switch (choice) {
             case 1: manage_roster_menu(); break;
             case 2: mark_attendance(); pause_prompt(); break;
             case 3: reports_menu(); break;
             case 4: 
                 save_all_records(); 
                 printf("Records saved manually.\n");
                 pause_prompt();
                 break;
             case 5: 
                 load_all_records(); 
                 printf("Records re-loaded from file.\n");
                 pause_prompt();
                 break;
             case 6:
                 // [Scene 7] Exit Scene & Save Prompt 
                 {
                     char save_confirm;
                     clear_input_buffer();
                     printf("Do you want to save before exit? (Y/N): ");
                     scanf("%c", &save_confirm);
                     if (save_confirm == 'Y' || save_confirm == 'y') {
                         save_all_records();
                         printf("Records saved successfully.\n");
                     }
                     printf("Exiting the Student Attendance Record System...\n");
                     running = 0;
                 }
                 break;
             default:
                 printf("Invalid choice. Please try again.\n");
                 pause_prompt();
         }
     }
     return 0;
 }
 

 
 // Clears the terminal screen based on OS 
 void clear_screen() {
     #ifdef _WIN32
         system("cls");
     #else
         system("clear");
     #endif
 }
 
 // Waits for user input before continuing 
 void pause_prompt() {
     printf("\nPress [Enter] twice continue...");
     clear_input_buffer();
     getchar(); // Wait for enter
 }
 
 // Flushes the input stream to prevent skipping 
 void clear_input_buffer() {
     int c;
     while ((c = getchar()) != '\n' && c != EOF);
 }
 
 // Finds a student's array index by ID 
 int find_student_index(int id) {
     for (int i = 0; i < student_count; i++) {
         if (students[i].id == id) return i;
     }
     return -1;
 }
 
 // Finds a date's array index by string 
 int find_date_index(const char *date_str) {
     for (int i = 0; i < date_count; i++) {
         if (strcmp(dates[i], date_str) == 0) return i;
     }
     return -1;
 }
 
 // Data Management Functions
 // Adds a new student 
 int add_student(int id, const char *name) {
     if (student_count >= MAX_STUDENTS) {
         printf("Error: Database full.\n");
         return -1;
     }
     if (find_student_index(id) != -1) {
         printf("Error: Student ID %d already exists.\n", id);
         return -2;
     }
     
     students[student_count].id = id;
     strcpy(students[student_count].name, name);
     
     // Initialize attendance for this new student to 0
     for(int i=0; i < MAX_DATES; i++) {
         attendance[student_count][i] = 0;
     }
 
     student_count++;
     return 0;
 }
 
 // Removes a student by ID and shifts array 
 void remove_student() {
     int id;
     printf("Enter Student ID to remove: ");
     scanf("%d", &id);
     
     int index = find_student_index(id);
     if (index == -1) {
         printf("Student not found.\n");
         return;
     }
     
     printf("Removing %s (ID: %d)...\n", students[index].name, students[index].id);
     
     // Shift students array
     for (int i = index; i < student_count - 1; i++) {
         students[i] = students[i+1];
         // Shift attendance rows as well
         for (int d = 0; d < date_count; d++) {
             attendance[i][d] = attendance[i+1][d];
         }
     }
     student_count--;
     printf("Student removed successfully.\n");
 }
 
 // Displays all students 
 void list_students() {
     printf("\n--- Registered Students ---\n");
     printf("ID\tName\n");
     printf("---------------------------\n");
     for (int i = 0; i < student_count; i++) {
         printf("%d\t%s\n", students[i].id, students[i].name);
     }
     if (student_count == 0) printf("(No students registered)\n");
 }
 
 // Attendance Management Functions
 // Adds a new date column if it doesn't exist 
 int add_date(const char *date_str) {
     if (date_count >= MAX_DATES) return -1;
     strcpy(dates[date_count], date_str);
     date_count++;
     return date_count - 1;
 }
 
 // Core Logic: Mark attendance for a specific date 
 void mark_attendance() {
     if (student_count == 0) {
         printf("No students registered. Please add students first.\n");
         return;
     }
 
     char date_str[15];
     printf("\n--- [ 2 ] Mark Daily Attendance ---\n");
     printf("Enter date (YYYY-MM-DD): ");
     scanf("%s", date_str);
     
     // Check if date exists, if not create it
     int date_idx = find_date_index(date_str);
     if (date_idx == -1) {
         date_idx = add_date(date_str);
         if (date_idx == -1) {
             printf("Error: Date limit reached.\n");
             return;
         }
     }
     
     printf("Marking attendance for %s...\n", date_str);
     
     char status;
     for (int i = 0; i < student_count; i++) {
         printf("Is %s (ID: %d) Present? (Y/N): ", students[i].name, students[i].id);
         clear_input_buffer(); // Clear buffer before reading char
         scanf("%c", &status);
         
         if (status == 'Y' || status == 'y') {
             attendance[i][date_idx] = 1;
         } else {
             attendance[i][date_idx] = 0;
         }
     }
     printf("\n[SUCCESS] Attendance marked successfully for %s.\n", date_str);
 }
 
 // Report: List attendance for one specific date 
 void show_attendance_for_date() {
     char date_str[15];
     printf("\nEnter date to view (YYYY-MM-DD): ");
     scanf("%s", date_str);
     
     int date_idx = find_date_index(date_str);
     if (date_idx == -1) {
         printf("No records found for this date.\n");
         return;
     }
     
     printf("\n--- Attendance for %s ---\n", date_str);
     printf("ID\tName\t\tStatus\n");
     printf("------------------------------------\n");
     for (int i = 0; i < student_count; i++) {
         printf("%d\t%-15s\t%s\n", 
                students[i].id, 
                students[i].name, 
                (attendance[i][date_idx] == 1) ? "Present" : "Absent");
     }
 }
 
 // Report: Summary percentage per student 
 void show_student_summary() {
     if (date_count == 0) {
         printf("No attendance data recorded yet.\n");
         return;
     }
     
     printf("\n--- Student Summary Report ---\n");
     printf("%-20s %-15s %-10s\n", "Name", "Present/Total", "Percentage");
     printf("================================================\n");
     
     for (int i = 0; i < student_count; i++) {
         int present_days = 0;
         for (int d = 0; d < date_count; d++) {
             if (attendance[i][d] == 1) present_days++;
         }
         
         float percentage = ((float)present_days / date_count) * 100.0;
         printf("%-20s %d/%-13d %.1f%%\n", students[i].name, present_days, date_count, percentage);
     }
     printf("--- End of Report ---\n");
 }
 
 // --- File Handling Functions ---
 
 // Save to CSV format 
 void save_all_records() {
     // 1. Save Students
     FILE *fp_s = fopen(STUDENT_FILE, "w");
     if (fp_s) {
         for (int i = 0; i < student_count; i++) {
             fprintf(fp_s, "%d,%s\n", students[i].id, students[i].name);
         }
         fclose(fp_s);
     } else {
         printf("Error saving students.txt\n");
     }
 
     // 2. Save Attendance
     // Format: Line 1: Date1,Date2... /nl  Line 2+: ID,1,0,1...
     FILE *fp_a = fopen(ATTENDANCE_FILE, "w");
     if (fp_a) {
         // Write header (Dates)
         for (int d = 0; d < date_count; d++) {
             fprintf(fp_a, "%s%s", dates[d], (d == date_count - 1) ? "" : ",");
         }
         fprintf(fp_a, "\n");
         
         // Write Data (Student ID + Flags)
         for (int i = 0; i < student_count; i++) {
             fprintf(fp_a, "%d", students[i].id);
             for (int d = 0; d < date_count; d++) {
                 fprintf(fp_a, ",%d", attendance[i][d]);
             }
             fprintf(fp_a, "\n");
         }
         fclose(fp_a);
     } else {
         printf("Error saving attendance.txt\n");
     }
 }
 
 // Load from CSV format 
 void load_all_records() {
     // 1. Load Students
     FILE *fp_s = fopen(STUDENT_FILE, "r");
     student_count = 0;
     if (fp_s) {
         char line[100];
         while (fgets(line, sizeof(line), fp_s)) {
             line[strcspn(line, "\n")] = 0; // Remove newline
             char *token = strtok(line, ",");
             if (token) {
                 int id = atoi(token);
                 token = strtok(NULL, ",");
                 if (token) {
                     students[student_count].id = id;
                     strcpy(students[student_count].name, token);
                     student_count++;
                 }
             }
         }
         fclose(fp_s);
     }
 
     // 2. Load Attendance
     FILE *fp_a = fopen(ATTENDANCE_FILE, "r");
     date_count = 0;
     if (fp_a) {
         char line[2048]; // Buffer for long lines
         
         // Read First Line (Dates)
         if (fgets(line, sizeof(line), fp_a)) {
             line[strcspn(line, "\n")] = 0;
             char *token = strtok(line, ",");
             while (token) {
                 strcpy(dates[date_count++], token);
                 token = strtok(NULL, ",");
             }
         }
 
         // Read subsequent lines (ID + Attendance)
         while (fgets(line, sizeof(line), fp_a)) {
             line[strcspn(line, "\n")] = 0;
             char *token = strtok(line, ","); // First token is ID
             if (token) {
                 int id = atoi(token);
                 int s_idx = find_student_index(id);
                 
                 if (s_idx != -1) {
                     int d_idx = 0;
                     while ((token = strtok(NULL, ",")) && d_idx < date_count) {
                         attendance[s_idx][d_idx++] = atoi(token);
                     }
                 }
             }
         }
         fclose(fp_a);
     }
 }
 
 // --- Menu Functions ---
 
 // Manage Roster Submenu 
 void manage_roster_menu() {
     int choice;
     while (1) {
         clear_screen();
         printf("\n--- Manage Student Records ---\n");
         printf(" [ 1 ] Add New Student\n");
         printf(" [ 2 ] Remove Student\n");
         printf(" [ 3 ] View Student List\n");
         printf(" [ 4 ] Back to Main Menu\n");
         printf("Enter your choice: ");
         
         scanf("%d", &choice);
         clear_input_buffer(); // Fix skipping issues
 
         switch (choice) {
             case 1: {
                 int id;
                 char name[MAX_NAME_LEN];
                 printf("Enter Student ID (e.g., 1001): ");
                 scanf("%d", &id);
                 clear_input_buffer(); // Clear newline after int input
                 printf("Enter Student Name: ");
                 fgets(name, MAX_NAME_LEN, stdin);
                 name[strcspn(name, "\n")] = 0; // Remove newline from fgets
                 
                 if (add_student(id, name) == 0) {
                     printf("[SUCCESS] Student '%s' (%d) added.\n", name, id);
                 }
                 pause_prompt();
                 break;
             }
             case 2:
                 remove_student();
                 pause_prompt();
                 break;
             case 3:
                 list_students();
                 pause_prompt();
                 break;
             case 4:
                 return; // Return to main menu
             default:
                 printf("Invalid choice.\n");
                 pause_prompt();
         }
     }
 }
 
 // Reports Submenu 
 void reports_menu() {
     int choice;
     while (1) {
         clear_screen();
         printf("\n--- Generate Attendance Report ---\n");
         printf(" [ 1 ] View Attendance by Date\n");
         printf(" [ 2 ] View Student Summary\n");
         printf(" [ 3 ] Back to Main Menu\n");
         printf("Enter your choice: ");
         
         scanf("%d", &choice);
         clear_input_buffer();
 
         switch (choice) {
             case 1:
                 show_attendance_for_date();
                 pause_prompt();
                 break;
             case 2:
                 show_student_summary();
                 pause_prompt();
                 break;
             case 3:
                 return;
             default:
                 printf("Invalid choice.\n");
                 pause_prompt();
         }
     }
 }