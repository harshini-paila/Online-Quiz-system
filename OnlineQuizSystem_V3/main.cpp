#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <iomanip>
using namespace std;

// One saved quiz attempt
struct Attempt
{
    string name;
    string category;
    int score;
    int total;
    double percentage;
};

// Base class
class User
{
protected:
    string name;

public:
    void setName(string studentName)
    {
        name = studentName;
    }

    string getName()
    {
        return name;
    }
};

// Student inherits from User
//inheritance
class Student : public User
{
public:
    void welcome()
    {
        cout << "\nWelcome, " << getName() << "!\n";
    }
};

// Stores one question
//encapsulation
class Question
{
private:
    string questionText;
    string optionA, optionB, optionC, optionD;
    char correctAnswer;

public:
    Question(string q, string a, string b, string c, string d, char answer)
    {
        questionText = q;
        optionA = a;
        optionB = b;
        optionC = c;
        optionD = d;
        correctAnswer = answer;
    }

    void display(int number)
    {
        cout << "\n----------------------------------------\n";
        cout << "Question " << number << ": " << questionText << "\n";
        cout << "A. " << optionA << "\n";
        cout << "B. " << optionB << "\n";
        cout << "C. " << optionC << "\n";
        cout << "D. " << optionD << "\n";
    }

    bool checkAnswer(char answer)
    {
        if (answer >= 'a' && answer <= 'z')
            answer = answer - 32;

        return answer == correctAnswer;
    }
};

// Runs the quiz and calculates marks
//abstraction
class Quiz
{
private:
    Question questions[10] = {
        Question("Which is the largest planet in our solar system?", "Earth", "Mars", "Jupiter", "Venus", 'C'),
        Question("What is the capital of India?", "Mumbai", "New Delhi", "Chennai", "Kolkata", 'B'),
        Question("How many days are there in a leap year?", "364", "365", "366", "367", 'C'),
        Question("Which animal is called the Ship of the Desert?", "Horse", "Camel", "Elephant", "Lion", 'B'),
        Question("Which is the national bird of India?", "Peacock", "Parrot", "Eagle", "Sparrow", 'A'),

        Question("Which language is used to develop this project?", "Python", "C++", "Java", "HTML", 'B'),
        Question("Which function is the starting point of a C++ program?", "start()", "run()", "main()", "begin()", 'C'),
        Question("Which symbol ends most C++ statements?", ":", ".", ";", ",", 'C'),
        Question("Which OOP concept lets a class use another class's features?", "Inheritance", "Looping", "Sorting", "Searching", 'A'),
        Question("Which access specifier keeps class data hidden?", "public", "private", "global", "open", 'B')
    };

    int score;
    int totalQuestions;

public:
    Quiz()
    {
        score = 0;
        totalQuestions = 0;
    }

    void start(int categoryChoice)
    {
        char answer;
        int questionNumber = 0;

        score = 0;
        totalQuestions = 0;

        cout << "\n========== QUIZ STARTED ==========\n";
        cout << "Enter A, B, C or D for each question.\n";

        for (int i = 0; i < 10; i++)
        {
            bool showQuestion = false;

            if (categoryChoice == 1 && i < 5)
                showQuestion = true;
            else if (categoryChoice == 2 && i >= 5)
                showQuestion = true;
            else if (categoryChoice == 3)
                showQuestion = true;

            if (showQuestion)
            {
                questionNumber++;
                totalQuestions++;
                questions[i].display(questionNumber);

                cout << "Your answer: ";
                cin >> answer;

                if (questions[i].checkAnswer(answer))
                {
                    cout << "Correct! Well done.\n";
                    score++;
                }
                else
                {
                    cout << "Incorrect answer. Keep learning!\n";
                }
            }
        }
    }

    int getScore()
    {
        return score;
    }

    int getTotalQuestions()
    {
        return totalQuestions;
    }
};

// Handles saving attempts, learning progress and leaderboard
class ResultManager
{
private:
    string fileName;

public:
    vector<Attempt> loadAttempts()
    {
        vector<Attempt> attempts;
        ifstream file(fileName.c_str());
        string line;

        while (getline(file, line))
        {
            stringstream ss(line);
            Attempt a;
            string scoreText, totalText, percentageText;

            if (getline(ss, a.name, '|') &&
                getline(ss, a.category, '|') &&
                getline(ss, scoreText, '|') &&
                getline(ss, totalText, '|') &&
                getline(ss, percentageText))
            {
                a.score = atoi(scoreText.c_str());
                a.total = atoi(totalText.c_str());
                a.percentage = atof(percentageText.c_str());
                attempts.push_back(a);
            }
        }

        file.close();
        return attempts;
    }

    ResultManager()
    {
        fileName = "results.txt";
    }

    void saveAttempt(string studentName, string category, int score, int total)
    {
        double percentage = (score * 100.0) / total;

        ofstream file(fileName.c_str(), ios::app);
        file << studentName << "|"
             << category << "|"
             << score << "|"
             << total << "|"
             << fixed << setprecision(2) << percentage << "\n";
        file.close();
    }

    void showResult(string studentName, string category, int score, int total)
    {
        double percentage = (score * 100.0) / total;

        cout << "\n========================================\n";
        cout << "                 RESULT                 \n";
        cout << "========================================\n";
        cout << "Student       : " << studentName << "\n";
        cout << "Quiz Category : " << category << "\n";
        cout << "Score         : " << score << "/" << total << "\n";
        cout << "Accuracy      : " << fixed << setprecision(2) << percentage << "%\n";

        if (percentage >= 50)
            cout << "Status        : PASS\n";
        else
            cout << "Status        : KEEP PRACTISING\n";

        cout << "========================================\n";
    }

    void showLearningProgress(string studentName, string category, double currentPercentage)
    {
        vector<Attempt> attempts = loadAttempts();
        bool foundPrevious = false;
        double firstPercentage = 0;
        int previousCount = 0;

        // Find earlier attempts for this student and category.
        // The current attempt has not been saved yet.
        for (int i = 0; i < (int)attempts.size(); i++)
        {
            if (attempts[i].name == studentName && attempts[i].category == category)
            {
                if (!foundPrevious)
                {
                    firstPercentage = attempts[i].percentage;
                    foundPrevious = true;
                }
                previousCount++;
            }
        }

        cout << "\n----------- LEARNING PROGRESS -----------\n";

        if (!foundPrevious)
        {
            cout << "This is your first " << category << " attempt.\n";
            cout << "Take another test later to compare your accuracy.\n";
        }
        else
        {
            double change = currentPercentage - firstPercentage;

            cout << "First attempt accuracy : " << fixed << setprecision(2)
                 << firstPercentage << "%\n";
            cout << "Current accuracy       : " << currentPercentage << "%\n";

            if (change > 0)
                cout << "Progress               : Improved by " << change << " percentage points!\n";
            else if (change < 0)
                cout << "Progress               : Decreased by " << -change << " percentage points.\n";
            else
                cout << "Progress               : No change in accuracy.\n";

            cout << "Previous attempts      : " << previousCount << "\n";
        }

        cout << "-----------------------------------------\n";
    }

    void showLeaderboard()
    {
        vector<Attempt> attempts = loadAttempts();

        if (attempts.empty())
        {
            cout << "\nNo quiz attempts saved yet. Take a quiz first!\n";
            return;
        }

        // Keep each student's best percentage.
        vector<Attempt> leaders;

        for (int i = 0; i < (int)attempts.size(); i++)
        {
            bool found = false;

            for (int j = 0; j < (int)leaders.size(); j++)
            {
                if (leaders[j].name == attempts[i].name)
                {
                    found = true;
                    if (attempts[i].percentage > leaders[j].percentage)
                        leaders[j] = attempts[i];
                    break;
                }
            }

            if (!found)
                leaders.push_back(attempts[i]);
        }

        // Sort leaderboard from highest to lowest percentage.
        for (int i = 0; i < (int)leaders.size(); i++)
        {
            for (int j = i + 1; j < (int)leaders.size(); j++)
            {
                if (leaders[j].percentage > leaders[i].percentage)
                {
                    Attempt temp = leaders[i];
                    leaders[i] = leaders[j];
                    leaders[j] = temp;
                }
            }
        }

        cout << "\n=============== LEADERBOARD ===============\n";
        cout << left << setw(8) << "Rank"
             << setw(20) << "Student"
             << setw(15) << "Best Accuracy" << "\n";
        cout << "-------------------------------------------\n";

        for (int i = 0; i < (int)leaders.size(); i++)
        {
            cout << left << setw(8) << i + 1
                 << setw(20) << leaders[i].name
                 << fixed << setprecision(2)
                 << leaders[i].percentage << "%\n";
        }

        cout << "===========================================\n";
    }
};

int main()
{
    Student student;
    Quiz quiz;
    ResultManager results;
    string studentName;
    int menuChoice;

    cout << "========================================\n";
    cout << "           ONLINE QUIZ SYSTEM            \n";
    cout << "========================================\n";
    cout << "Enter your name: ";
    getline(cin, studentName);

    student.setName(studentName);
    student.welcome();

    do
    {
        cout << "\n--------------- MAIN MENU ---------------\n";
        cout << "1. General Knowledge Quiz\n";
        cout << "2. C++ Programming Quiz\n";
        cout << "3. Mixed Quiz\n";
        cout << "4. View Leaderboard\n";
        cout << "5. View Learning Progress\n";
        cout << "6. Exit\n";
        cout << "Choose an option: ";
        cin >> menuChoice;

        if (menuChoice >= 1 && menuChoice <= 3)
        {
            string category;

            if (menuChoice == 1)
                category = "General Knowledge";
            else if (menuChoice == 2)
                category = "C++ Programming";
            else
                category = "Mixed";

            quiz.start(menuChoice);

            double percentage = (quiz.getScore() * 100.0) / quiz.getTotalQuestions();

            results.showResult(student.getName(), category,
                               quiz.getScore(), quiz.getTotalQuestions());

            results.showLearningProgress(student.getName(), category, percentage);
            results.saveAttempt(student.getName(), category,
                                quiz.getScore(), quiz.getTotalQuestions());
        }
        else if (menuChoice == 4)
        {
            results.showLeaderboard();
        }
        else if (menuChoice == 5)
        {
            cout << "\nChoose category to view your progress:\n";
            cout << "1. General Knowledge\n";
            cout << "2. C++ Programming\n";
            cout << "3. Mixed\n";
            cout << "Enter category number: ";

            int progressChoice;
            cin >> progressChoice;

            string category;
            if (progressChoice == 1)
                category = "General Knowledge";
            else if (progressChoice == 2)
                category = "C++ Programming";
            else if (progressChoice == 3)
                category = "Mixed";
            else
            {
                cout << "Invalid category.\n";
                continue;
            }

            // Show saved first-attempt accuracy and latest saved accuracy.
            vector<Attempt> attempts = results.loadAttempts();
            bool found = false;
            double first = 0, latest = 0;
            int count = 0;

            for (int i = 0; i < (int)attempts.size(); i++)
            {
                if (attempts[i].name == student.getName() &&
                    attempts[i].category == category)
                {
                    if (!found)
                    {
                        first = attempts[i].percentage;
                        found = true;
                    }
                    latest = attempts[i].percentage;
                    count++;
                }
            }

            cout << "\n----------- YOUR LEARNING PROGRESS -----------\n";
            if (!found)
            {
                cout << "No saved attempts for this category yet.\n";
            }
            else
            {
                cout << "Category               : " << category << "\n";
                cout << "First attempt accuracy : " << fixed << setprecision(2) << first << "%\n";
                cout << "Latest accuracy        : " << latest << "%\n";
                cout << "Number of attempts     : " << count << "\n";

                double change = latest - first;
                if (change > 0)
                    cout << "Overall improvement    : +" << change << " percentage points\n";
                else if (change < 0)
                    cout << "Overall change         : " << change << " percentage points\n";
                else
                    cout << "Overall change         : No change\n";
            }
            cout << "----------------------------------------------\n";
        }
        else if (menuChoice == 6)
        {
            cout << "\nThank you for using the Online Quiz System, "
                 << student.getName() << "!\n";
        }
        else
        {
            cout << "\nInvalid option. Please choose from 1 to 6.\n";
        }

    } while (menuChoice != 6);

    return 0;
}
