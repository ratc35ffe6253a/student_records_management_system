/* ============================================================
 * file_handler.h
 * ------------------------------------------------------------
 * Declares the functions that SAVE and LOAD student data to and from students.dat (our binary file - Step 3).
 * ============================================================
 */

#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H

#include "student.h"

/* Loads all students from students.dat into the array.
 * Called ONCE when the program starts.
 */
void load_all_students_from_file(Student **all_students, int *total_students, int *current_capacity);

/* Saves all students currently in the array into students.dat.
 * Called after EVERY add/update/delete/enrolment change.
 */
void save_all_to_file(Student *all_students, int total_students);

/* Makes a safety copy of students.dat called students_backup.dat */
void backup_file(void);

#endif
