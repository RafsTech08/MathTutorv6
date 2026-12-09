/****************************************************************************
Program......! MathTutorV5
Programmer(s)! Rafael Schmauch
Date.........! 11/30/2026
Github Repo..! https://github.com/MalachiByrd/MathTutorV4
Description: all functions for the math tutor
*********************************************************************/

#include <vector>
#include <cctype>
#include <iostream> // for cout & cin PLUS left and right align
#include <string>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <iomanip> // for setw
#include <math.h>
#include <fstream>
#include <stdexcept>

#include "math_tutor.h" // all the prototypes for the math tutor functions

using namespace std;

const int MAX_ATTEMPTS = 3; // max number of attempts before answer
const int LEVEL_CHANGE_RANGE = 10; // how much to increase the range per level
const string FILE_NAME = "mathtutor.txt";

enum MathType {
    MT_ADD = 1,
    MT_SUBTRACT = 2,
    MT_MULTIPLY = 3,
    MT_DIVIDE = 4
}; // converts number to math typr




//****************************************************************************
// Displays game header, ASCI art and jokes
// Params: None
// Return: void
//****************************************************************************
void DisplayGameIntro() {
    cout << "***************************************" << endl;
    cout << R"( _   _       _ _       _
| | | |    | | |     | |
| |_| | ___| | | ___ | |
|  _  |/ _ \ | |/ _ \| |
| | | |  __/ | | (_) |_|
\_| |_/\___|_|_|\___/(_))" << endl;

    cout << " " << endl;

    cout << "***************************************" << endl;
    cout << "Welcome to the Silly Simple MathTutorV3" << endl;
    cout << "***************************************" << endl;
    cout << " " << endl;

    // Display math facts
    cout << "Math Fun Facts:" << endl;
    cout << " " << endl;

    cout << "**********************************************************" << endl;
    cout << "  *Math teachers have problems." << endl;
    cout << "  *Math is the only subject that counts." << endl;
    cout << "  *If it seems easy, your doing it wrong." << endl;
    cout << "  *It's all fun and games until someone divides by zero." << endl;
    cout << "**********************************************************" << endl;


    return;
} // end of displaygameintro

//****************************************************************************
// gets users name via a getline and return back to main
// Params: none
// Return: the user's name
//****************************************************************************
string GetuserName() {
    // Get user's name

    string userName;

    cout << "What is your name? " << endl;
    getline(cin, userName);
    cout << "Welcome " << userName << " to the Silly Simple Math Tutor with all of your math needs!" << endl;

    return userName;
} // end of GetuserName

//****************************************************************************
// Generates 3 random numbers used to setup the next random question
// Params: mathLevel used to control the random number range
// Return: vector {mathLevel, leftNumber, mathSymbol, rightNumber, correctAnswer}
//****************************************************************************
vector<int> GenerateRandomQuestion(int mathLevel) {

    MathType mathType = MT_ADD;


    int temp = 0;

    int leftNumber = 0;
    int rightNumber = 0;

    int questionNumber = 0;
    int correctAnswer = 0;


    int totalCorrect = 0;
    int totalIncorrect = 0;

    int currentRange = mathLevel * LEVEL_CHANGE_RANGE;



    char mathSymbol = '?';

    questionNumber++;
    leftNumber = rand() % currentRange + 1;
    rightNumber = rand() % currentRange + 1;

    // Pick random math operation (1-4)
    mathType = static_cast<MathType>(rand() % 4 + 1);

    // Calculate answer based on math type & beginning of Switch
    switch (mathType) {
        case MT_ADD:
            // Addition
            correctAnswer = leftNumber + rightNumber;
            mathSymbol = '+';
            break;

        case MT_SUBTRACT:
            // Subtraction
            // Swap numbers to avoid negative answers
            if (leftNumber < rightNumber) {
                temp = leftNumber;
                leftNumber = rightNumber;
                rightNumber = temp;
            }
            correctAnswer = leftNumber - rightNumber;
            mathSymbol = '-';
            break;

        case MT_MULTIPLY:
            // Multiplication
            correctAnswer = leftNumber * rightNumber;
            mathSymbol = '*';
            break;

        case MT_DIVIDE:
            // Division
            // Adjust numbers for clean division
            correctAnswer = leftNumber;
            leftNumber *= rightNumber;
            mathSymbol = '/';
            break;

        default:
            // Error handling
            cout << "Invalid question type: " << mathType << endl;
            cout << "Program ended with an error -1" << endl;
            cout << "Please report this error to the system administrator." << endl;
            exit(-1); // end of program due to an error
    } //End of Switch

   return {mathLevel, leftNumber, mathSymbol, rightNumber, correctAnswer,};
} // end of GenerateRandomQuestion


//****************************************************************************
// loop until user inputs a numeric value and then return the value
// Params: none
// Return: the user's numeric input
//****************************************************************************
int GetNumericValue() {
    int userAnswer = 0;

    while (!(cin >> userAnswer)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(),
                   '\n');
        cout << "\tInvalid input. Please try again." << endl;
        cout << "\tPlease enter a number: ";
    }; // end of get userAnswer while loop

    return userAnswer;
} // end of GetNumericValue


//****************************************************************************
// Using a loop, give the user three attempts
// Params: userName to address user by name, and the currentQuestion's vector data
// Return: returns true if answered correctly
//****************************************************************************

bool GiveThreeAttempts(string userName, vector<int> &currentQuestion) {
    int userAnswer = 0;
    bool isCorrect = false;
    //pull the question's data out of the vector
    int mathLevel = currentQuestion.at(0);
    int leftNumber = currentQuestion.at(1);
    char mathSymbol = static_cast<char>(currentQuestion.at(2));
    int rightNumber = currentQuestion.at(3);
    int correctAnswer = currentQuestion.at(4);

    //Beginning of for Loop
    for (int i = 1; i <= MAX_ATTEMPTS; i++) {
        // Ask the question and get input
        cout << "You are on level " << mathLevel << "!" << endl;
        cout << userName << ", what is " << leftNumber << " " << mathSymbol << " " << rightNumber << " = ";

        userAnswer = GetNumericValue();

        // Check if answer is correct
        if (userAnswer == correctAnswer) {
            cout << "Correct! Great job, " << userName << "!" << endl;
            isCorrect = true;
            // added numbered of attemps to currentQuestion
            currentQuestion.push_back(i);
            break;
        } else {
            if (i < MAX_ATTEMPTS) {
                cout << "Oops that is incorrect. Now it's time to lock in, you have "
                        << MAX_ATTEMPTS - i << " attempts left." << endl;
                // added error value of 0
            } else {
                cout << "DUDE, you have fail. You have no remaining attempts." << endl;
                cout << "The correct answer is " << correctAnswer << "." << endl;
                // added error value of 0
                currentQuestion.push_back(0);
            } //End of If Else Incorrect
        } // end of While Loop
    } //End of For Loop
    return isCorrect;
} //end of GiveThreeAttempts

//****************************************************************************
// Leveling system
// Params: levels up/down user depending on what user gets right
// Return: returns level
//****************************************************************************
void CheckForLevelChange(int &totalCorrect, int &totalIncorrect, int &mathLevel) {
    if (totalCorrect == 3) {
        mathLevel++;
        totalCorrect = 0;
        totalIncorrect = 0;
        cout << "Congrats you are now on level " << mathLevel <<
                " and you have a new range level." << endl;
        cout << "The numbers are now between 1 and " << (mathLevel * LEVEL_CHANGE_RANGE) << "." << endl;
    }
    // This is what happens if you answer incorrectly 3 times
    else if (totalIncorrect == 3 && mathLevel > 1) {
        mathLevel--;
        totalCorrect = 0;
        totalIncorrect = 0;

        cout << "Boohoo you are now on level " << mathLevel <<
                " and you have a new range level." << endl;
        cout << "the numbers are now between 1 and " << (mathLevel * LEVEL_CHANGE_RANGE) << "." << endl;
    }
} // end of CheckForLevelChange


string YesNoQuestion(string question) {
    string ynResponse = "?";

    while (true) {
        cout << question << " (Y = Yes / N = No):? " << endl;
        getline(cin, ynResponse);

        for (int i = 0; i < ynResponse.size(); i++) {
            ynResponse.at(i) = tolower(ynResponse.at(i));
        }

        if (ynResponse == "y" || ynResponse == "yes" || ynResponse == "n" || ynResponse == "no") {
            break;
        } else {
            cout << "Invalid input. Please try again: " << endl;
            cout << endl;
        } //End of If Else
    } //End of While Loop

    return ynResponse;
} // end of AskToPlayAgain

//****************************************************************************
// Displays summary report at end of game
// Params: 2D Vector of allQuestions
// Return: void
//****************************************************************************
void DisplaySummaryReport(const vector<vector<int> > &allQuestions) {
    // variables to pull data out of my 2D vector
    int mathLevel = 1;
    int leftNumber = 0;
    char mathSymbol = '?';
    int rightNumber = 0;
    int correctAnswer = 0;
    int attempts = 0;

    int totalCorrect = 0;
    int totalIncorrect = 0;


    //summary header
    cout << "========================================" << endl;
    cout << "              Summary Report            " << endl;
    cout << "========================================" << endl;
    cout << "Level         Question        Attempts  " << endl;
    cout << "------   ------------------- ---------- " << endl;

    // putting data into variables
    for (int i = 0; i < allQuestions.size(); i++) {
        mathLevel = allQuestions.at(i).at(0);
        leftNumber = allQuestions.at(i).at(1);
        mathSymbol = static_cast<char>(allQuestions.at(i).at(2));
        rightNumber = allQuestions.at(i).at(3);
        correctAnswer = allQuestions.at(i).at(4);
        attempts = allQuestions.at(i).at(5);

        // formating and showing the contents of the summary to the user
        cout << "  " << setw(6) << left << mathLevel << " "
                << setw(3) << right << leftNumber << " " << mathSymbol << " " << rightNumber << " "
                << setw(3) << "=" << " " << setw(3) << correctAnswer << "         ";
        if (attempts != 0) {
            cout << " " << attempts << endl;
            totalCorrect++;
        } else {
            cout << "incorrect" << endl;
            totalIncorrect++;
        }
        //end of if
    }
    //end of for loop
    // ending of the summary
    cout << "Total Questions:" << allQuestions.size() << " allQuestions" << endl;
    cout << "Total Correct  :" << totalCorrect << endl;
    cout << "Total Incorrect:" << totalIncorrect << endl;
    // total correct has to be multiplied to not have an intiger error
    cout << "Average Correct: " << (totalCorrect * 100) / allQuestions.size() << endl;
    cout << endl;
} // end of DisplaySummaryReport


//****************************************************************************
// saves current game
// Params: question data
// Return: void
//****************************************************************************
void SaveCurrentGame(string userName, const vector<vector<int>>& allQuestions) {
    string ynResponse;
    ofstream outFS;

    ynResponse = YesNoQuestion(userName + " , do you want to save the current game? (Y/Yes or N/N)");
    if (ynResponse == "n" || ynResponse == "no") {
        cout << "Game was not saved." << endl;
        return;
    }

    cout << "Saving game data, please wait..." << endl;
    outFS.open(FILE_NAME);
    if (!outFS.is_open()) {
        throw runtime_error("Cannot open file " + FILE_NAME + " for writing.");
    }
    for (int i = 0; i < allQuestions.size(); i++) {
        outFS << allQuestions.at(i).at(0) << " "
        << allQuestions.at(i).at(1) << " "
        << allQuestions.at(i).at(2) << " "
        << allQuestions.at(i).at(3) << " "
        << allQuestions.at(i).at(4) << " "
        << allQuestions.at(i).at(5) << " " << endl;
        return;
    } outFS.close();
} //end SaveCurrentGame

int LoadPreviousGame(string userName, vector<vector<int>>& allQuestions){
    string ynResponse;
    ifstream inFS;
    int mathLevel = 1;
    int leftNumber = 0;
    char mathSymbol = '?';
    int rightNumber = 0;
    int attempts = 0;


    cout << "Loading game data, please wait..." << endl;
    inFS.open(FILE_NAME);

    if (!inFS.is_open()) {
        cout << "looks like you've never played the game before, good luck" << endl;
        return mathLevel;
    }


    ynResponse = YesNoQuestion("Game Data was found for " + userName + ", would you like to load it?");
    if (ynResponse == "n" || ynResponse == "no") {
        cout << "Game data was not loaded." << endl;
        return mathLevel;
    }
    cout << "Loading game data, please wait..." << endl;
    while (!inFS >> mathLevel >> leftNumber >> mathSymbol >> rightNumber >> attempts) {
        allQuestions.push_back({mathLevel, leftNumber, mathSymbol, rightNumber, attempts});
    }
    if (!inFS.eof()) {
        inFS.close();
        throw runtime_error("Could not open " + FILE_NAME + " file.");
    }
    inFS.close();
    return mathLevel;
} //end SaveCurrentGame

