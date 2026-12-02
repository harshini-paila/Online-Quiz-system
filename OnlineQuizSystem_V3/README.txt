ONLINE QUIZ SYSTEM - VERSION 3
C++ OOP MINI PROJECT

FILES
-----
main.cpp
    Main C++ source code.
results.txt
    Created automatically when a student completes their first quiz.
    It stores quiz attempts so leaderboard and progress work between runs.

FEATURES
--------
1. Student name entry.
2. General Knowledge, C++ Programming and Mixed quiz categories.
3. Multiple-choice questions with immediate answer feedback.
4. Score, accuracy percentage and pass/practice result.
5. Leaderboard showing each student's best accuracy.
6. Learning progress comparing first and latest accuracy for a category.
7. Attempts are saved in results.txt and remain available next time.

OOP CONCEPTS
------------
- Classes: User, Student, Question, Quiz and ResultManager.
- Objects: student, quiz and results in main().
- Encapsulation: class data is private/protected and managed through methods.
- Inheritance: Student inherits from User.

HOW TO RUN IN VS CODE
---------------------
1. Extract the ZIP file.
2. Open the extracted OnlineQuizSystem_V3 folder in VS Code.
3. Open main.cpp.
4. Open Terminal > New Terminal.
5. Compile:
       g++ -std=c++11 main.cpp -o quiz
6. Run in Windows PowerShell:
       .\quiz.exe

IMPORTANT
---------
VS Code is an editor and does not include a C++ compiler. If g++ is
not recognized, install/configure a compiler first.

Keep results.txt in the same folder as quiz.exe when running the program.
Do not edit results.txt manually while the program is running.

PROJECT SCOPE
-------------
This is a console-based mini project. It does not use a website, internet,
server or database. Attempt history is stored locally in results.txt.
The leaderboard shows the best accuracy recorded for each student name.
Progress comparison is calculated separately for each quiz category.
