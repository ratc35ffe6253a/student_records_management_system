/* ============================================================
 * core_features.h
 * ------------------------------------------------------------
 *  Declares the CRUD functions from Step 4: Add, Search, Update, Delete - plus the display helper.
 *  ============================================================
 */

#ifndef CORE_FEATURES_H
#define CORE_FEATURES_H

#include "student.h"

void display_student_details(Student s);

void add_student(Student **all_students, int *total_students, int *current_capacity);

void search_student(Student *all_students, int total_students);

void update_student(Student *all_students, int total_students);

void delete_student(Student *all_students, int *total_students);

/* Helper used by many files: returns the array index of a student with the given ID, or -1 if not found. */
int find_student_index(Student *all_students, int total_students, int search_id);

#endif
