The Simple Student Record System is a terminal program written in C that stores student
information in memory and lets the user manage it from a numbered menu. It holds up to 100 students, each with an ID, name, age and course.

From the menu the user can add a student, view the full list, search by student ID,
calculate a three-term grade average with a pass/fail result, and record a student's attendance. The program keeps running until the user chooses option 6. To run it: gcc StudentRecordSystem.c -o StudentRecordSystem , then ./StudentRecordSystem (on Windows, StudentRecordSystem.exe). Records live in arrays, so they are cleared when the program closes.
