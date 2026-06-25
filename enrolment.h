/* ============================================================
 * enrolment.h
 * ------------------------------------------------------------
 *  Declares Step 6 functions: leaving, re-enrolling, suspending, graduating, and viewing enrolment statistics.
 * ============================================================
 */

#ifndef ENROLMENT_H
#define ENROLMENT_H

#include "student.h"

void register_student_leaving(Student *all_students, int total_students);

void reenrol_student(Student *all_students, int total_students);

void suspend_student(Student *all_students, int total_students);

void lift_suspension(Student *all_students, int total_students);

void graduate_student(Student *all_students, int total_students);

void view_enrolment_statistics(Student *all_students, int total_students, int current_capacity);

void view_students_by_status(Student *all_students, int total_students);

void check_capacity_warning(int total_students, int current_capacity);

#endif
