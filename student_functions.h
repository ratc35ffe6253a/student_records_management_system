#ifndef STUDENT_FUNCTIONS_H
#define STUDENT_FUNCTIONS_H

/* 1. Define the blueprint for your comprehensive student record */
typedef struct {
	int student_id;
	char first_name[51];
	char last_name[51];
	char surnameORothername[51];
	char date_of_birth[12];
	char gender;

	// ---CONTACT / ADDRESS ---
	char home_address[101];
	char phone_number[16];
	char email_address[51];

	// --- PARENT / GUARDIAN ---
	char parent_name[101];
	char parent_phone[16];
	char parent_email[51];
	char parent_relation[31];

	// --- ACADEMIC ---
	char course_name[51];
	int year_of_study;
	char module_names[MAX_MODULES][11];
	float marks[MAX_MODULES];
	char grades[MAX_MODULES];
	float gpa;
	int passed;

	// --- ENROLMENT ---
	char enrol_date[12];
	char status[21];
	char leaving_date[12];
	char reenrol_date[12];
} Student;

/* 2. Prototypes for our logic functions */
void add_student(Student new_student);
void calculate_grades_and_gpa(Student *s);
