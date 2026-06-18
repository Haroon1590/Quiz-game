#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <conio.h>

using namespace std;

// Global Array for Random Numbers
int arr[10] = { 0 };
string name;

// Function Declarations
void mainmenu();
void highscore();
void highscoreDecoration();
void mode();
int quizes(string fileName,string name);
int Random(int arr[]);
void correct();
void wrong();

int main() {
    int choice = 1, difficulty;
    string fileName;

    while (choice != 3) {
        
        mainmenu();
        cin >> choice;
        cout << "Enter your name : ";
        cin >> name;
        cout << endl;

        switch (choice) {
        case 1: {
            mode();
            cin >> difficulty;

            cout << endl;

            if (difficulty == 1) {
                fileName = "C:\\Users\\D E L L\\Desktop\\Final projects\\24F-3001 final project\\PF Final project 1\\Easy.txt";
                quizes(fileName,name);
            }
            else if (difficulty == 2) {
                fileName = "C:\\Users\\D E L L\\Desktop\\Final projects\\24F-3001 final project\\PF Final project 1\\Medium.txt";
                quizes(fileName,name);
            }
            else if (difficulty == 3) {
                fileName = "C:\\Users\\D E L L\\Desktop\\Final projects\\24F-3001 final project\\PF Final project 1\\Hard.txt";
                quizes(fileName,name);
            }
            else {
                cout << "Invalid input! Please restart the program.\n";
            }
            break;
        }

        case 2: {
            highscore();
            break;
        }

        case 3:
            cout << "Exiting the program. Goodbye!\n";
            break;

        default:
            cout << "Invalid choice! Try again.\n";
        }
    }

    return 0;
}

void mainmenu() {
    for (int i = 0; i < 30; i++) {
        cout << "====";
    }
    cout << "\n\t\t\t\tWelcome to Quiz Master!\n";
    for (int i = 0; i < 30; i++) {
        cout << "====";
    }
    cout << "\n1. Start Quiz\n2. View High Scores\n3. Exit Game\nEnter your choice: ";
}

void mode() {
    system("cls");
    for (int i = 0; i < 30; i++) {
        cout << "====";
    }
    cout << "\n\t\t\t\tChoose Difficulty Level\n";
    for (int i = 0; i < 30; i++) {
        cout << "====";
    }
    cout << "\n1. Easy\n2. Medium\n3. Hard\nEnter your choice: ";
}

int quizes(string fileName, string name) 
{
    system("cls");
    string line;
    int answer, points = 0;

    // Open file
    ifstream file(fileName);
    if (!file.is_open()) {
        cerr << "Error: Unable to open file " << fileName << endl;
        return -1;
    }

    // Generate random question numbers
    Random(arr);

    // Loop through random questions
    for (int i = 0; i < 10; i++)
    {
        // Navigate to the desired question number
        int questionNumber = arr[i];
        int currentQuestion = 1;

        // Reset file stream to the beginning
        file.clear();
        file.seekg(0, ios::beg);

        // Skip to the desired question
        while (getline(file, line)) {
            if (to_string(currentQuestion) == line) {
                if (currentQuestion == questionNumber) break;
                currentQuestion++;
            }
        }

        // Read and display the question
        getline(file, line); // Question text
        cout << "\nQuestion " << currentQuestion << ": " << line << endl;

        // Display the options
        for (int j = 0; j < 4; j++) {
            getline(file, line);
            cout << line << endl;
        }

        // Take user's answer
        time_t begin = time(0);
        cout << "Enter your answer (1-4): ";
        cin >> answer;
        time_t after = time(0);
        time_t timediff = difftime(after, begin);
        if (timediff >= 10) {
            cout << "Time Passed" << endl;
            cout << "Press any key to continue...";
            _getch();
            system("CLS");
            continue;
        }
        // Read the correct answer
        getline(file, line);
        int correctAnswer = line[0] - '0';

        // Check the answer
        if (answer == correctAnswer) {
            correct();
            cout << "\nGreat! You earned 10 points.\n";
            points += 10;
           
        }
        else {
            wrong();
            cout << "Correct Answer: " << correctAnswer << endl;
           
        }
        cout << "Press any key to continue...";
        _getch();
        system("CLS");
    }
    
    file.close();
    cout << "\nTotal Points: " << points << endl;
    ofstream infile("C:\\Users\\D E L L\\Desktop\\high score.txt", ios :: app);
    if (infile)
        infile << name << " " << points<<endl;
    else
        cout << "File not opened error";
    return 0;
}


int Random(int arr[]) {
    srand(time(0));
    int count = 0;

    while (count < 10) {
        int num = rand() % 50;
        bool isUnique = true;

        for (int i = 0; i < count; i++) {
            if (arr[i] == num) {
                isUnique = false;
                break;
            }
        }

        if (isUnique) {
            arr[count] = num;
            count++;
        }
    }

    return 0;
}

void correct() {
    for (int i = 0; i < 30; i++) {
        cout << "====";
    }
    cout << "\n\t\t\t\tCorrect Answer!\n";
    for (int i = 0; i < 30; i++) {
        cout << "====";
    }
    cout << endl;
}

void wrong() {
    for (int i = 0; i < 30; i++) {
        cout << "====";
    }
    cout << "\n\t\t\t\tWrong Answer.\n";
    for (int i = 0; i < 30; i++) {
        cout << "====";
    }
    cout << endl;
}
void highscore() {
    system("cls");

    ifstream file("C:\\Users\\D E L L\\Desktop\\high score.txt");
    if (!file) {
        cout << "No high scores available." << endl;
        system("pause");
        return;
    }

    const int maxScores = 50;
    string names[maxScores];
    int scores[maxScores];
    int count = 0;

    // Read names and scores from the file
    while (file >> names[count] >> scores[count]) {
        count++;
        if (count >= maxScores) break;
    }

    file.close();

    // Sort scores in descending order
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (scores[j] < scores[j + 1]) {
                swap(scores[j], scores[j + 1]);
                swap(names[j], names[j + 1]);
            }
        }
    }

    // Display the sorted high scores
    highscoreDecoration();
    for (int i = 0; i < count; i++) {
        cout << i + 1 << ". " << names[i] << " - " << scores[i] << endl;
    }

    for (int i = 0; i < 30; i++) {
        cout << "====";
    }
    cout << endl;

    system("pause");
}

void highscoreDecoration()
{
    for (int i = 0; i < 30; i++) {
        cout << "====";
    }
    cout << "\n\t\t\t\tHigh Score\n";
    for (int i = 0; i < 30; i++) {
        cout << "====";
    }
}