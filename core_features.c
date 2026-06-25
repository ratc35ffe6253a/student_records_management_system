/** ============================================================
 * core_features.c
 * ------------------------------------------------------------
 *  The four CRUD operations from Step 4:
 *  add_student, search_student, update_student, delete_student
 *  ============================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "core_features.h"
#include "file_handler.h"
#include "student.h"

#define MAX_CAPACITY_HARD_STOP 1000000	/* sanity safety limit */

/** ------------------------------------------------------------
 * find_student_index
 * ------------------------------------------------------------
 *  This is our reusable "search loop" from Step 4 - instead of writing the same FOR loop in 5 different functions, we write it ONCE here and call it everywhere we need to find a student by their ID.
 *  ------------------------------------------------------------
 */

int find_student_index(Student *all_students, int total_students, int search_id) {
	int i;
	for (i = 0; i < total_students; i++)
	{
		if (all_students[i].student_id == search_id)
		{
			return i;	/* found it! give back the slot number */
		}
	}
	return -1;	/* -1 means "not found" */
}

/* ------------------------------------------------------------
 * display_student_details
 * ------------------------------------------------------------
 *  Prints one student's full record neatly to the screen.
 *  ------------------------------------------------------------
 */
void display_student_details(Student s) {
	printf("======================================\n");
	printf("STUDENT RECORD\n");
	printf("======================================\n");
	printf("ID           : %d\n", s.student_id);
	printf("Full Name    : %s %s\n", s.first_name, s.last_name);
	printf("Date of Birth: %s\n", s.date_of_birth);
	printf("Gender       : %c\n", s.gender);
	printf("--------------------------------------\n");
	printf("Home Address : %s\n", s.home_address);
	printf("Phone        : %s\n", s.phone_number);
	printf("Email        : %s\n", s.email_address);
	printf("--------------------------------------\n");
	printf("Parent Name  : %s\n", s.parent_name);
	printf("Parent Phone : %s\n", s.parent_phone);
	printf("Relationship : %s\n", s.parent_relation);
	printf("--------------------------------------\n");
	printf("Course       : %s\n", s.course_name);
	printf("Year         : %d\n", s.year_of_study);
	printf("GPA          : %.2f\n", s.gpa);
	printf("Status       : %s\n", s.status);
	printf("Enrolled On  : %s\n", s.enrol_date);
	printf("======================================\n");
}

/* ------------------------------------------------------------
 * add_student
 * ------------------------------------------------------------
 *  Collects a new student's details from the keyboard, checks for duplicate IDs, grows the array if needed (Step 6 idea used right here!), stores the student, and saves the file.
 *  ------------------------------------------------------------
 */
void add_student(Student **all_students, int *total_students, int *current_capacity) {
	/* Grow the shelf BEFORE we run out of space */
	if (*total_students >= *current_capacity)
	{
		int new_capacity = (*current_capacity) * 2;
		printf("System growing from %d to %d student slots...\n", *current_capacity, new_capacity);

		Student *bigger = (Student *)realloc(*all_students, sizeof(Student) * new_capacity);
		if (bigger == NULL)
		{
			printf("CRITICAL ERROR: Not enough memory to grow!\n");
			return;
		}
		*all_students = bigger;
		*current_capacity = new_capacity;
	}

	Student new_student;
	memset(&new_student, 0, sizeof(Student));	/* clear it to all zeros first */

	printf("=== ADD NEW STUDENT ===\n");

	printf("Enter Student ID: ");
	scanf("%d", &new_student.student_id);

	/* Check for duplicate ID across ALL students, including those who left or graduated - IDs must be unique forever! */
	if (find_student_index(*all_students, *total_students, new_student.student_id) != -1)
	{
		printf("Error! A student with that ID already exists.\n");
		return;
	}

	printf("Enter First Name: ");
	scanf("%s", new_student.first_name);

	printf("Enter Last Name: ");
	scanf("%s", new_student.last_name);

	printf("Enter Date of Birth (YYYY-MM-DD): ");
	scanf("%s", new_student.date_of_birth);

	printf("Enter Gender (M/F): ");
	scanf(" %c", &new_student.gender);

	printf("Enter Home Address: ");
	scanf(" %[^\n]", new_student.home_address);

	printf("Enter Phone Number: ");
	scanf("%s", new_student.phone_number);

	printf("Enter Email Address: ");
	scanf("%s", new_student.email_address);

	printf("--- Parent / Guardian Details ---\n");
	printf("Enter Parent Name: ");
	scanf(" %[^\n]", new_student.parent_name);

	printf("Enter Parent Phone: ");
	scanf("%s", new_student.parent_phone);

	printf("Enter Relationship (Father/Mother/Guardian): ");
	scanf("%s", new_student.parent_relation);

	printf("--- Academic Details ---\n");
	printf("Enter Course Name: ");
	scanf(" %[^\n]", new_student.course_name);

	printf("Enter Year of Study: ");
	scanf("%d", &new_student.year_of_study);

	strcpy(new_student.enrol_date, "2026-06-25");	/* today's date - see note below */
	strcpy(new_student.status, "Active");
	new_student.gpa = 0.0;
	new_student.total_modules = 0;
	strcpy(new_student.overall_status, "N/A");
	strcpy(new_student.leaving_date, "N/A");
	strcpy(new_student.reenrol_date, "N/A");

	(*all_students)[*total_students] = new_student;
	(*total_students)++;

	save_all_to_file(*all_students, *total_students);

	printf("SUCCESS! Student added. Total students: %d\n", *total_students);
}

/* ------------------------------------------------------------
 * search_student
 * ------------------------------------------------------------
 *  Lets the user search by ID or by name (partial match using strstr - our Step 7 "string searching" idea).
 *  ------------------------------------------------------------
 */
void search_student(Student *all_students, int total_students) {
	int choice;
	printf("Search by: \n");
	printf(" 1. Student ID\n");
	printf(" 2. Student Name\n");
	printf("Choice: \n");
	scanf("%d", &choice);

	if (choice == 1)
	{
		int search_id;
		printf("Enter Student ID to search: \n");
		scanf("%d", &search_id);

		int pos = find_student_index(all_students, total_students, search_id);
		if (pos != -1)
		{
			printf("Student FOUND!\n");
			display_student_details(all_students[pos]);
		} else
		{
			printf("No student found with that ID.\n");
		}
	} else if (choice == 2)
	{
		char search_name[MAX_NAME_LEN];
		printf("Enter Student Name to search: ");
		scanf("%s", search_name);

		int found_any = 0;
		int i;
		for (i = 0; i < total_students; i++)
		{
			/* strstr looks for search_name INSIDE first_name - this gives us "partial match" searching */
			if (strstr(all_students[i].first_name, search_name) != NULL || strstr(all_students[i].last_name,  search_name) != NULL)
			{
				printf("Student FOUND:\n");
				display_student_details(all_students[i]);
				found_any = 1;
			}
		}
		if (!found_any)
		{
			printf("No student found with that name.\n");
		}
	}
}

/* ------------------------------------------------------------
 * update_student
 * ------------------------------------------------------------
 * Finds a student by ID, then lets the user pick which field to change.
 * ------------------------------------------------------------
 */
void update_student(Student *all_students, int total_students) {
	int search_id;
	printf("Enter the Student ID of the student to update: ");
	scanf("%d", &search_id);

	int pos = find_student_index(all_students, total_students, search_id);
	if (pos == -1)
	{
		printf("Student not found!\n");
		return;
	}

	printf("Student found: %s\n", all_students[pos].first_name);
	printf("What would you like to update?\n");
	printf("  1. Home address\n");
	printf("  2. Phone number\n");
	printf("  3. Email address\n");
	printf("  4. Course\n");
	printf("  5. Year of study\n");
	printf("Choice: ");

	int choice;
	scanf("%d", &choice);

	if (choice == 1)
	{
		printf("Enter new home address: ");
		scanf(" %[^\n]", all_students[pos].home_address);
	} else if (choice == 2)
	{
		printf("Enter new phone number: ");
		scanf("%s", all_students[pos].phone_number);
	} else if (choice == 3)
	{
		printf("Enter new email: ");
		scanf("%s", all_students[pos].email_address);
	} else if (choice == 4)
	{
		printf("Enter new course name: ");
		scanf(" %[^\n]", all_students[pos].course_name);
	}else if (choice == 5)
	{
		printf("Enter new year of study: ");
		scanf("%d", &all_students[pos].year_of_study);
	} else
	{
		printf("Invalid choice!\n");
		return;
	}

	save_all_to_file(all_students, total_students);
	printf("Student details updated successfully!\n");
}

/* ------------------------------------------------------------
 * delete_student
 * ------------------------------------------------------------
 * Finds a student, confirms with the user, then SHIFTS every student after it one slot to the left to close the gap - our "sliding books on a shelf" picture from Step 4!
 * ------------------------------------------------------------
 */
void delete_student(Student *all_students, int *total_students) {
	int search_id;
	printf("Enter Student ID to delete: ");
	scanf("%d", &search_id);

	int pos = find_student_index(all_students, *total_students, search_id);
	if (pos == -1)
	{
		printf("Student not found!\n");
		return;
	}

	printf("Are you sure you want to delete: %s? (Y/N): ", all_students[pos].first_name);

	char confirmation;
	scanf(" %c", &confirmation);

	if (confirmation != 'Y' && confirmation != 'y')
	{
		printf("Deletion cancelled.\n");
		return;
	}

	int i;
	for (i = pos; i < (*total_students) - 1; i++)
	{
		all_students[i] = all_students[i + 1];	/* slide left */
	}

	(*total_students)--;

	save_all_to_file(all_students, *total_students);
	printf("Student deleted successfully!\n");
}
