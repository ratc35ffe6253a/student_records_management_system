#include <stdio.h>
#include <string.h>
#include "student_functions.h"

/* Placed at the top so file handling tools further down can use it */
int check_file_opened(FILE *file_pointer) {
	if (file_pointer == NULL)
	{
		printf("\n ERROR: Cannot open students.dat file!\n");
		printf("Please check the file and try again.\n");
		return (0);
	}
	return (1);
}

/**
 * FUNCTION: calculate_grades_and_gpa
 * DESCRIPTION: Computes letter grades, pass/fail status, and GPA for a student
 */
void calculate_grades_and_gpa(Student *s) {
	// Safety check: if they aren't taking any modules, exit early
	if (s->total_modules <= 0)
	{
		s->gpa = 0.0;
		s->passed = 0;
		return;
	}

	float total_marks_sum = 0.0;
	int failed_any_module = 0;

	// Loop through each mini-folder (module slot) the student has filled
	for (int i = 0; i < s->total_modules; i++) {
		total_marks_sum += s->marks[i];

		// Determine the letter grade based on the score rules
		if (s->marks[i] >= 70.0)
		{
			s->grades[i] = 'A;
		} else if (s->marks[i] >= 60.0)
		{
			s->grades[i] = 'B';
		} else if (s->marks[i] >= 50.0)
		{
			s->grades[i] = 'C';
		} else if (s->marks[i] >= 40.0)
		{
			s->grades[i] = 'D';
		} else
		{
			s->grades[i] = 'F';
			failed_any_module = 1;
		}
	}

	// GPA Calculation: Total Sum divided by total number of modules
	s->gpa = total_marks_sum / s->total_modules;

	// Pass or Fail logic: If they got an 'F' in any module, they fail the year
	if (failed_any_module == 1)
	{
		s->passed = 0;
	} else
	{
		s->passed = 1;
	}
}

// File storage writer
void save_all_students_to_file(Student all_students[], int total_students) {
	FILE *file = fopen("students.dat", "wb");
	if (check_file_opened(file) == 0) return;	// Uses the 1st function directly
	
	for (int i = 0; i < total_students; i++) {
		fwrite(&all_students[i], sizeof(Student), 1, file);
	}
	fclose(file);
	printf("\n All student data saved successfully!\n");
}

// File storage reader
void load_all_students_from_file(Student all_students[], int *total_students) {
	*total_students = 0;
	FILE *file = fopen("students.dat", "rb");
	if (file == NULL)
	{
		printf("\nNo saved data found. Starting fresh!\n");
		return;
	}

	Student temp_backpack;
	while (fread(&temp_backpack, sizeof(Student), 1, file) == 1)
	{
		all_students[*total_students] = temp_backpack;
		(*total_students)++;
	}
	fclose(file);
	printf("Loaded %d students from file.\n", *total_students);
}

// Generate transcript
void generate_transcript(Student s) {
	printf("\n==================================================\n");
	printf("              OFFICIAL ACADEMIC REPORT            \n");
	printf("==================================================\n");
	printf("ID: %d | Name: %s %s\n", s.student_id, s.first_name, s.last_name);
	printf("--------------------------------------------------\n");
	printf("%-15s %-8s %-6s\n", "MODULE", "MARK", "GRADE");
	printf("--------------------------------------------------\n");

	for (int i = 0; i < s.total_modules; i++)
	{
		if (s.module_names[i][0] != '\0')
		{
			printf("%-15s %-8.2f %-6c\n", s.module_names[i], s.marks[i], s.grades[i]);
		}
	}
	printf("--------------------------------------------------\n");
	printf("OVERALL GPA: %.2f | STATUS: %s\n", s.gpa, (s.passed == 1) ? "PASSED" : "FAILED");
	printf("==================================================\n");
}

// Backup file
void backup_file() {
	FILE *source = fopen("students.dat", "rb");
	if (source == NULL) return;	// Nothing to back up yet
	
	FILE *dest = fopen("students_backup.dat", "wb");
	if (dest == NULL)
	{
		fclose(source);
		return;
	}

	Student temp;
	while (fread(&temp, sizeof(Student), 1, source) == 1)
	{
		fwrite(&temp, sizeof(Student), 1, dest);
	}

	fclose(source);
	fclose(dest);
	printf("Safety Backup created successfully (students_backup.dat).\n");
}

// File health check
int check_file_health(Student all_students[], int *total_students) {
	FILE *file = fopen("students.dat", "rb");

	if (file == NULL)
	{
		return 1;	// Healthy clean slate
	}

	fseek(file, 0, SEEK_END);
	long file_size = ftell(file);
	fclose(file);

	// If file size doesn't perfectly divide by structural size, it's corrupted!
	if (file_size % sizeof(Student) != 0)
	{
		printf("\n WARNING: students.dat appears to be corrupted!\n");
		printf("Attempting to restore data from backup file...\n");

		FILE *backup = fopen("students_backup.dat", "rb");
		if (backup == NULL)
		{
			printf("CRITICAL ERROR: Backup file not found. Starting fresh.\n");
			*total_students = 0;
			return (0);
		}

		*total_students = 0;
		Student temp;
		while (fread(&temp, sizeof(Student), 1, backup) == 1)
		{
			all_students[*total_students] = temp;
			(*total_students)++;
		}
		fclose(backup);

		// Save recovered records back over broken file
		save_all_students_to_file(all_students, *total_students);
		printf("SUCCESS: System recovered %d students from backup!\n", *total_students);
		return 1;
	}

	return 1;
}
