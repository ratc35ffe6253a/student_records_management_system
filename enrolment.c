/* ============================================================
 * enrolment.c
 * ------------------------------------------------------------
 * Step 6 made real: leaving, re-enrolling, suspending, lifting suspension, graduating, and statistics.
 * ============================================================
 */

#include <stdio.h>
#include <string.h>
#include "enrolment.h"
#include "core_features.h"
#include "file_handler.h"
#include "student.h"

/* ------------------------------------------------------------
 * register_student_leaving
 * ------------------------------------------------------------
 * We NEVER delete the student here - only change their status to "Left" and record when/why. Their full history (marks, personal details) stays exactly as it was.
 * ------------------------------------------------------------
 */
void register_student_leaving(Student *all_students, int total_students)
{
	int search_id;
	printf("Enter Student ID of leaving student: ");
	scanf("%d", &search_id);

	int pos = find_student_index(all_students, total_students, search_id);
	if (pos == -1)
	{
		printf("Student not found!\n");
		return;
	}

	if (strcmp(all_students[pos].status, "Left") == 0)
	{
		printf("This student has already been marked as left.\n");
		return;
	}
	if (strcmp(all_students[pos].status, "Graduated") == 0)
	{
		printf("This student has already graduated!\n");
		return;
	}

	printf("Student found: %s %s\n", all_students[pos].first_name, all_students[pos].last_name);

	printf("Enter reason for leaving: ");
	scanf(" %[^\n]", all_students[pos].leaving_reason);

	printf("Enter leaving date (YYYY-MM-DD): ");
	scanf("%s", all_students[pos].leaving_date);

	strcpy(all_students[pos].status, "Left");

	save_all_to_file(all_students, total_students);

	printf("================================================\n");
	printf("Student %s has been marked as LEFT.\n", all_students[pos].first_name);
	printf("Leaving date  : %s\n", all_students[pos].leaving_date);
	printf("Reason        : %s\n", all_students[pos].leaving_reason);
	printf("Record kept safely in the system.\n");
	printf("================================================\n");
}

/* ------------------------------------------------------------
 * reenrol_student
 * ------------------------------------------------------------
 * Finds an EXISTING student (by the same ID they had before!) who left, and welcomes them back - this answers your dad's "handle returning students" requirement directly!
 * ------------------------------------------------------------
 */
void reenrol_student(Student *all_students, int total_students)
{
	int search_id;
	printf("Enter Student ID of returning student: ");
	scanf("%d", &search_id);

	int pos = find_student_index(all_students, total_students, search_id);
	if (pos == -1)
	{
		printf("Student not found in the system!\n");
		printf("If this is a brand new student, use Add Student instead.\n");
		return;
	}

	if (strcmp(all_students[pos].status, "Active") == 0)
	{
		printf("This student is already active! No need to re-enrol.\n");
		return;
	}
	if (strcmp(all_students[pos].status, "Graduated") == 0)
	{
		printf("This student has graduated - cannot re-enrol.\n");
		return;
	}

	printf("Returning student found:\n");
	printf("Name           : %s %s\n", all_students[pos].first_name, all_students[pos].last_name);
	printf("Previous status: %s\n", all_students[pos].status);

	char confirmation;
	printf("Confirm re-enrolment? (Y/N): ");
	scanf(" %c", &confirmation);
	
	if (confirmation != 'Y' && confirmation != 'y')
	{
		printf("Re-enrolment cancelled.\n");
		return;
	}

	printf("Enter re-enrolment date (YYYY-MM-DD): ");
	scanf("%s", all_students[pos].reenrol_date);

	char same_course;
	printf("Is the student continuing same course? (Y/N): ");
	scanf(" %c", &same_course);

	if (same_course == 'N' || same_course == 'n')
	{
		printf("Enter new course name: ");
		scanf(" %[^\n]", all_students[pos].course_name);
		printf("Enter new year of study: ");
		scanf("%d", &all_students[pos].year_of_study);
	}

	strcpy(all_students[pos].status, "Re-enrolled");
	strcpy(all_students[pos].leaving_date, "N/A");

	save_all_to_file(all_students, total_students);

	printf("================================================\n");
	printf("Welcome back, %s!\n", all_students[pos].first_name);
	printf("Status updated to: Re-enrolled\n");
	printf("Re-enrolment date: %s\n", all_students[pos].reenrol_date);
	printf("Course           : %s\n", all_students[pos].course_name);
	printf("================================================\n");
}

/* ------------------------------------------------------------
 * suspend_student
 * ------------------------------------------------------------
 */
void suspend_student(Student *all_students, int total_students)
{
	int search_id;
	printf("Enter Student ID to suspend: ");
	scanf("%d", &search_id);

	int pos = find_student_index(all_students, total_students, search_id);
	if (pos == -1)
	{
		printf("Student not found!\n");
		return;
	}

	if (strcmp(all_students[pos].status, "Suspended") == 0)
	{
		printf("Student is already suspended.\n");
		return;
	}
	if (strcmp(all_students[pos].status, "Left") == 0 || strcmp(all_students[pos].status, "Graduated") == 0)
	{
		printf("Cannot suspend a student who has left or graduated.\n");
		return;
	}

	printf("Enter reason for suspension: ");
	scanf(" %[^\n]", all_students[pos].suspension_reason);

	printf("Enter suspension start date (YYYY-MM-DD): ");
	scanf("%s", all_students[pos].suspension_start);

	printf("Enter expected return date (YYYY-MM-DD): ");
	scanf("%s", all_students[pos].suspension_end);

	strcpy(all_students[pos].status, "Suspended");

	save_all_to_file(all_students, total_students);

	printf("Student suspended from %s to %s\n", all_students[pos].suspension_start, all_students[pos].suspension_end);
}

/* ------------------------------------------------------------
 * lift_suspension
 * ------------------------------------------------------------
 */
void lift_suspension(Student *all_students, int total_students)
{
	int search_id;
	printf("Enter Student ID to lift suspension: ");
	scanf("%d", &search_id);

	int pos = find_student_index(all_students, total_students, search_id);
	if (pos == -1)
	{
		printf("Student not found!\n");
		return;
	}

	if (strcmp(all_students[pos].status, "Suspended") != 0)
	{
		printf("This student is not currently suspended.\n");
		return;
	}

	printf("Lifting suspension for: %s\n", all_students[pos].first_name);

	printf("Enter return date (YYYY-MM-DD): ");
	scanf("%s", all_students[pos].suspension_end);

	strcpy(all_students[pos].status, "Active");

	save_all_to_file(all_students, total_students);

	printf("%s is now Active again. Welcome back!\n", all_students[pos].first_name);
}

/* ------------------------------------------------------------
 * graduate_student
 * ------------------------------------------------------------
 */
void graduate_student(Student *all_students, int total_students)
{
	int search_id;
	printf("Enter Student ID to mark as graduated: ");
	scanf("%d", &search_id);

	int pos = find_student_index(all_students, total_students, search_id);
	if (pos == -1)
	{
		printf("Student not found!\n");
		return;
	}

	if (strcmp(all_students[pos].status, "Graduated") == 0)
	{
		printf("This student has already been graduated.\n");
		return;
	}
	if (strcmp(all_students[pos].status, "Left") == 0)
	{
		printf("Cannot graduate a student who has left.\n");
		return;
	}

	if (strcmp(all_students[pos].overall_status, "Fail") == 0)
	{
		printf("WARNING: This student has a FAIL overall status.\n");
		char confirmation;
		printf("Are you sure you want to graduate them? (Y/N): ");
		scanf(" %c", &confirmation);
		if (confirmation != 'Y' && confirmation != 'y')
		{
			return;
		}
	}

	printf("Enter graduation date (YYYY-MM-DD): ");
	scanf("%s", all_students[pos].graduation_date);

	strcpy(all_students[pos].status, "Graduated");
	
	save_all_to_file(all_students, total_students);
	
	printf("================================================\n");
	printf(" CONGRATULATIONS!\n");
	printf(" %s %s has officially GRADUATED!\n", all_students[pos].first_name, all_students[pos].last_name);
	printf(" Course : %s\n", all_students[pos].course_name);
	printf(" GPA    : %.2f\n", all_students[pos].gpa);
	printf(" Date   : %s\n", all_students[pos].graduation_date);
	printf("================================================\n");
}

/* ------------------------------------------------------------
 * view_enrolment_statistics
 * ------------------------------------------------------------
 */
void view_enrolment_statistics(Student *all_students, int total_students, int current_capacity)
{
	int count_active = 0, count_left = 0, count_suspended = 0;
	int count_reenrolled = 0, count_graduated = 0;
	int i;

	for (i = 0; i < total_students; i++) 
	{
		if (strcmp(all_students[i].status, "Active") == 0) 
		{
			count_active++;
		} else if (strcmp(all_students[i].status, "Left") == 0)
		{
			count_left++;
		} else if (strcmp(all_students[i].status, "Suspended") == 0)
		{
			count_suspended++;
		} else if (strcmp(all_students[i].status, "Re-enrolled") == 0)
		{
			count_reenrolled++;
		} else if (strcmp(all_students[i].status, "Graduated") == 0)
		{
			count_graduated++;
		}
	}

	printf("============================================\n");
	printf("        ENROLMENT STATISTICS REPORT        \n");
	printf("============================================\n");
	printf("Total records in system : %d\n", total_students);
	printf("--------------------------------------------\n");
	printf("Currently Active        : %d\n", count_active);
	printf("Left school             : %d\n", count_left);
	printf("Suspended               : %d\n", count_suspended);
	printf("Re-enrolled             : %d\n", count_reenrolled);
	printf("Graduated               : %d\n", count_graduated);
	printf("--------------------------------------------\n");
	printf("System capacity         : %d\n", current_capacity);
	printf("Slots remaining         : %d\n", current_capacity - total_students);
	printf("============================================\n");
}

/* ------------------------------------------------------------
 * view_students_by_status
 * ------------------------------------------------------------
 */
void view_students_by_status(Student *all_students, int total_students)
{
	int choice;
	printf("View which group?\n");
	printf("1. Active   2. Left   3. Suspended\n");
	printf("4. Re-enrolled   5. Graduated   6. ALL\n");
	printf("Choice: ");
	scanf("%d", &choice);
	
	char target_status[20];
	if (choice == 1)
	{
		strcpy(target_status, "Active");
	} else if (choice == 2)
	{
		strcpy(target_status, "Left");
	} else if (choice == 3)
	{
		strcpy(target_status, "Suspended");
	} else if (choice == 4)
	{
		strcpy(target_status, "Re-enrolled");
	} else if (choice == 5)
	{
		strcpy(target_status, "Graduated");
	} else
	{
		strcpy(target_status, "ALL");
	}

	printf("=======================================\n");
	printf("Students with status: %s\n", target_status);
	printf("=======================================\n");
	
	int count = 0;
	int i;
	for (i = 0; i < total_students; i++)
	{
		if (choice == 6 || strcmp(all_students[i].status, target_status) == 0)
		{
			count++;
			printf("%d. %d  %s %s  -  %s  (%s)\n", count, all_students[i].student_id, all_students[i].first_name, all_students[i].last_name, all_students[i].status, all_students[i].course_name);
		}
	}

	if (count == 0)
	{
		printf("No students found with status: %s\n", target_status);
	} else
	{
		printf("---------------------------------------\n");
		printf("Total found: %d\n", count);
	}
}

/* ------------------------------------------------------------
 * check_capacity_warning
 * ------------------------------------------------------------
 */
void check_capacity_warning(int total_students, int current_capacity)
{
	float percentage_full = ((float)total_students / current_capacity) * 100;
	
	if (percentage_full >= 90)
	{
		printf("WARNING: System is %.0f%% full! Only %d slots remaining.\n", percentage_full, current_capacity - total_students);
	} else if (percentage_full >= 75)
	{
		printf("NOTICE: System is %.0f%% full.\n", percentage_full);
	}
}
