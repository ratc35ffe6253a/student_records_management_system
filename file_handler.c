/* ============================================================
 * file_handler.c
 * ------------------------------------------------------------
 *  This is where we actually OPEN, WRITE, READ, and CLOSE our binary file "students.dat" - just like our Step 3 pseudo code!
 *  ============================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "file_handler.h"
#include "student.h"

#define DATA_FILE   "students.dat"
#define BACKUP_FILE "students_backup.dat"

/* ------------------------------------------------------------
 * load_all_students_from_file
 * ------------------------------------------------------------
 * This is the "startup_load" function from our Step 3 pseudo code. It opens students.dat in READ mode and copies every student record into our array in memory.
 * NOTICE: all_students is a POINTER TO A POINTER (Student **). Why? Because this function might need to CHANGE where the array itself lives in memory (if we grow it - Step 6!), so we give it the "address of the pointer" so it can update it. Think of it like giving someone the key to the shelf's LOCATION, not just a photo of the shelf.
 * ------------------------------------------------------------
 */
void load_all_students_from_file(Student **all_students, int *total_students, int *current_capacity)
{
	/* Start with an empty shelf that can hold INITIAL_CAPACITY students */
	*current_capacity = INITIAL_CAPACITY;
	*all_students = (Student *)malloc(sizeof(Student) * (*current_capacity));

	if (*all_students == NULL)
	{
		printf("CRITICAL ERROR: Could not allocate memory at startup!\n");
		exit(1);
	}

	*total_students = 0;

	FILE *fp = fopen(DATA_FILE, "rb");  /* "rb" = read binary */

	if (fp == NULL)
	{
		/* This is fine! It just means it's the very first run. */
		printf("Welcome! No existing records found.\n");
		printf("This appears to be your first time running the system.\n");
		return;
	}

	Student temp;
	/* fread reads ONE Student struct at a time from the file.
	 * It keeps going until it reaches the end of the file.
	 */
	while (fread(&temp, sizeof(Student), 1, fp) == 1)
	{
		/* If the file has more students than our current shelf can hold, we grow the shelf BEFORE adding more - same doubling idea from Step 6! */
		if (*total_students >= *current_capacity)
		{
			*current_capacity *= 2;
			Student *bigger = (Student *)realloc(*all_students,sizeof(Student) * (*current_capacity));
			if (bigger == NULL)
			{
				printf("CRITICAL ERROR: Memory expansion failed!\n");
				fclose(fp);
				exit(1);
			}
			*all_students = bigger;
		}
		
		(*all_students)[*total_students] = temp;
		(*total_students)++;
	}

	fclose(fp);

	printf("Welcome back! %d student record(s) loaded.\n", *total_students);
}

/* ------------------------------------------------------------
 * save_all_to_file
 * ------------------------------------------------------------
 * This writes EVERY student currently in memory into students.dat, overwriting whatever was there before.
 * Called after every add/update/delete (Step 3's golden rule: "save immediately after every change!").
 * ------------------------------------------------------------
 */
void save_all_to_file(Student *all_students, int total_students)
{
	FILE *fp = fopen(DATA_FILE, "wb");	/* "wb" = write binary */
	
	if (fp == NULL)
	{
		printf("ERROR: Could not open file for saving!\n");
		return;
	}

	/* fwrite here writes ALL students in ONE go - much faster than writing them one at a time in a loop! */
	fwrite(all_students, sizeof(Student), total_students, fp);

	fclose(fp);
}

/* ------------------------------------------------------------
 * backup_file
 * ------------------------------------------------------------
 * Makes a safety copy of students.dat. We read the original file in small chunks and write each chunk into the backup - like photocopying a notebook page by page.
 * ------------------------------------------------------------
 */
void backup_file(void)
{
	FILE *source = fopen(DATA_FILE, "rb");
	if (source == NULL)
	{
		printf("No data file exists yet to back up.\n");
		return;
	}

	FILE *dest = fopen(BACKUP_FILE, "wb");
	if (dest == NULL)
	{
		printf("ERROR: Could not create backup file!\n");
		fclose(source);
		return;
	}

	char buffer[4096];
	size_t bytes_read;
	
	/* Keep copying 4096 bytes at a time until the file is empty */
	while ((bytes_read = fread(buffer, 1, sizeof(buffer), source)) > 0)
	{
		fwrite(buffer, 1, bytes_read, dest);
	}

	fclose(source);
	fclose(dest);
	
	printf("Backup created successfully: %s\n", BACKUP_FILE);
}
