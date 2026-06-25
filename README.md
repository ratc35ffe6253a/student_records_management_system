# Student Records System — How to Compile and Run

## Files in this project

| File              | What it contains                                  |
|-------------------|----------------------------------------------------|
| student.h         | The Student struct blueprint (Step 2)              |
| file_handler.h/.c | Save/load/backup to students.dat (Step 3)          |
| core_features.h/.c| Add/Search/Update/Delete a student (Step 4)        |
| marks.h/.c        | Grades, GPA, pass/fail, report cards (Step 5)      |
| enrolment.h/.c    | Leaving, re-enrolling, suspending, graduating (Step 6) |
| reports.h/.c      | Bubble sort, advanced search, reports (Step 7)      |
| main.c            | The main menu — the program's starting point        |

## How to compile (Linux / Mac / WSL with gcc installed)

Open a terminal in this folder and run:

    gcc -Wall -o student_records main.c file_handler.c core_features.c marks.c enrolment.c reports.c

This creates a program called "student_records".

## How to run it

    ./student_records

## How to compile on Windows (using MinGW / Code::Blocks / Dev-C++)

If you are using an IDE like Code::Blocks or Dev-C++:
1. Create a new "Project" (not just a single file)
2. Add ALL the .c and .h files listed above into the project
3. Build / Run as normal — the IDE will compile all files together

If you are using the command line with MinGW gcc:

    gcc -Wall -o student_records.exe main.c file_handler.c core_features.c marks.c enrolment.c reports.c

Then run:

    student_records.exe

## Important note about the date

In add_student (core_features.c), the enrolment date is currently
set to a fixed value for simplicity. You can upgrade this later
using C's <time.h> library to grab the real current date
automatically — happy to show you how when you're ready!

## Testing

This code has already been compiled and test-run successfully:
- Compiles with zero errors and zero warnings (-Wall flag)
- Successfully adds a student, saves to students.dat
- Successfully reloads the saved student after restarting
- Successfully searches and displays the student's full record

Refer to Step 8 in our conversation for the full test plan
(six test groups covering every feature) before your defence!
