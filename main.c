/* ============================================================
 * main.c
 * ------------------------------------------------------------
 * This is where the program STARTS. It loads the saved data,
 * shows the main menu, and calls all the other functions we
 * built across Steps 3-7.
 * ============================================================ */

#include <stdio.h>
#include <stdlib.h>
#include "student.h"
#include "file_handler.h"
#include "core_features.h"
#include "marks.h"
#include "enrolment.h"
#include "reports.h"

/* These sub-menu functions live right here in main.c since they are just simple menus that call functions from our other files. */
void marks_menu(Student *all_students, int total_students);
void enrolment_menu(Student *all_students, int *total_students, int current_capacity);
void reports_menu(Student *all_students, int total_students);

int main(void)
{
	/* These three variables track our whole system's state.Notice all_students is a POINTER - because add_studen might need to grow it (Step 6 dynamic memory)! */
	Student *all_students;
	int total_students;
	int current_capacity;

	/* Step 3: load whatever was saved last time, or start fresh */
	load_all_students_from_file(&all_students, &total_students, &current_capacity);

	int choice;

	do
	{
		check_capacity_warning(total_students, current_capacity);

		printf("\n========================================\n");
		printf("     WELCOME TO STUDENT RECORDS SYSTEM  \n");
		printf("========================================\n");
		printf("Please choose an option: \n");
		printf(" 1. Add a new student.\n");
		printf(" 2. Search for a student.\n");
		printf(" 3. Update student details.\n");
		printf(" 4. Remove a student.\n");
		printf(" 5. Marks and results menu.\n");
		printf(" 6. Enrolment management menu.\n");
		printf(" 7. Reports and searching menu.\n");
		printf(" 8. Backup data file\n");
		printf(" 9. Exit program.\n");
		printf("Please enter your choice: \n");
		// Get choice from user
		scanf("%d", &choice);

		// Process the choice
		switch(choice) {
			case 1:
				add_student(&all_students, &total_students, &current_capacity
				break;
			case 2:
				search_student(all_students, total_students);
				break;
			case 3:
				update_student(all_students, total_students);
				break;
			case 4:
				delete_student(all_students, &total_students);
				break;
			case 5:
				marks_menu(all_students, total_students);
				break;
			case 6:
				enrolment_menu(all_students, &total_students, current_capacity);
				break;
			case 7:
				reports_menu(all_students, total_students);
				break;
			case 8:
				backup_file();
				break;
			case 9:
				printf("Goodbye!\n");
			default:
				printf("Invalid choice, try again.\n");
		}
	}while(choice != 9);

	/* We grabbed memory with malloc/realloc at the start - good practice means giving it back when we're completely done! */
	free(all_students);

	return (0);
}

/* ------------------------------------------------------------
 * enrolment menu
 * ------------------------------------------------------------ */
void enrolment_menu(Student *all_students, int *total_students, int current_capacity) {
	int choice;

	do {
		printf("\n=======================================\n");
		printf("       ENROLMENT MANAGEMENT           \n");
		printf("=======================================\n");
		printf("1. Register a leaving student\n");
		printf("2. Re-enrol a returning student\n");
		printf("3. Suspend a student\n");
		printf("4. Lift a suspension\n");
		printf("5. Graduate a student\n");
		printf("6. View enrolment statistics\n");
		printf("7. View all students by status\n");
		printf("8. Back to main menu\n");
		printf("=======================================\n");
		printf("Choice: ");
		scanf("%d", &choice);

		switch (choice) {
			case 1:
				register_student_leaving(all_students, *total_students);
				break;
			case 2:
				reenrol_student(all_students, *total_students);
				break;
			case 3:
				suspend_student(all_students, *total_students);
				break;
			case 4:
				lift_suspension(all_students, *total_students);
				break;
			case 5:
				graduate_student(all_students, *total_students);
				break;
			case 6:
				view_enrolment_statistics(all_students, *total_students, current_capacity);
				break;
			case 7:
				view_students_by_status(all_students, *total_students);
				break;
			case 8:
				break;
			default:
				printf("Invalid choice! Please try again.\n");
		}
	} while (choice != 8);
}

/*------------------------------------------------------------
 * reports menu
 * ------------------------------------------------------------
 */
void reports_menu(Student *all_students, int total_students) {
	int choice;

	do {
		printf("\n=======================================\n");
		printf("       REPORTS AND SEARCHING          \n");
		printf("=======================================\n");
		printf("1. Advanced search\n");
		printf("2. View sorted student list\n");
		printf("3. Top students report\n");
		printf("4. At-risk students report\n");
		printf("5. Course report\n");
		printf("6. Back to main menu\n");
		printf("=======================================\n");
		printf("Choice: ");
		scanf("%d", &choice);

		switch (choice) {
			case 1:
				advanced_search(all_students, total_students);
				break;
			case 2:
				sorted_student_list(all_students, total_students);
				break;
			case 3:
				top_students_report(all_students, total_students);
				break;
			case 4:
				at_risk_students_report(all_students, total_students);
				break;
			case 5:
				course_report(all_students, total_students);
				break;
			case 6:
				break;
			default:
				printf("Invalid choice! Please try again.\n");
		}
	} while (choice != 6);
}
