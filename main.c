#include <stdio.h>
#include "student_functions.h"

/**
 * main - Entry point
 *
 * Return: Always 0 (Success)
 */

int main(void)
{
	// --- THE BIG STUDENT SHELF ---
	// Creates a shelf with 1000 empty slots ready for student
	Student all_students[1000];

	// --- THE COUNTER ---
	// Starts at zero because the shelf is empty when the school opens
	int total_students = 0;

	int choice = 0;

	// Run health check first. If corruption is detected it handles auto-recovery.
	int system_healthy = check_the_file_health(all_students, &total_students);

	// If it was healthy, go ahead and load the data normally
	if (system_healthy && total_students == 0)
	{
		load_all_students_from_file(all_students, &total_students);
	}

	// Create a fresh safety backup of what we just loaded
	if (total_students > 0)
	{
		backup_file();
	}


	printf("==================================\n");
	printf("WELCOME TO STUDENTS RECORDS SYSTEM\n");
	printf("==================================\n");

	do
	{
		printf("Please choose an option: \n");
		printf("1. Add a new student.\n");
		printf("2. Search for a student.\n");
		printf("3. Update student details.\n");
		printf("4. Remove a student.\n");
		printf("5. Enter / view student marks.\n");
		printf("6. Manage enrolment status.\n");
		printf("7. Generate reports.\n");
		printf("8. Exit program.\n");
		printf("Please enter your choice: \n");

		// Get choice from user
		scanf("%d", &choice);

		// Process the choice
		switch(choice) {
			case 1:
				// call your helper function here
				// for example: handle_add_student()
				break;
			case 2:
				// example handle_search_student()
				break;
			case 3:
				// example handle_update_student()
				break;
			case 4:
				// example handle_remove_student()
				break;
			case 5:
				// open marks sub-menu
				break;
			case 6:
				// open enrollment sub-menu
				break;
			case 7:
				// open reports sub-menu
				break;
			case 8:
				printf("Goodbye!\n");
				break;
			default:
				printf("Invalid choice, try again.\n");
		}
	}while(choice != 8);

	return (0);
}
