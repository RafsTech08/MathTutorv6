/****************************************************************************
Program......! MathTutorV5
Programmer(s)! Rafael Schmauch
Section......! 3 (12:00 pm)
Date.........! 10/30/2026
Github Repo..! https://github.com/MalachiByrd/MathTutorV4
Description..! An easy math tutor for young children it displays
the program's intro, gets the user's name asks a simple question,
and then displays an end of program message.
*********************************************************************
New Features:
- Left and right align
- Vector
- Setw
- 2d vectors
*****************************************************************************/
#include <vector>
#include <iostream> // for cout & cin PLUS left and right align
#include <string>
#include <cstdlib>
#include <ctime>

#include "math_tutor.h" // all the prototypes for the math tutor functions

using namespace std;


int main() {
    // used to store allQuestions for a summary report
    vector<vector<int> > allQuestions;

    int totalCorrect = 0;
    int totalIncorrect = 0;
    int mathLevel = 1;



    string userName = "";
    string ynResponse = "";


    // Seed random generator
    srand(time(0));


    DisplayGameIntro();


    userName = GetuserName();

    try {
        mathLevel = LoadPreviousGame(userName, allQuestions);
    } catch (runtime_error& e) {
        cout << endl;
        cout << e.what() << endl;
    }




    //Beginning of Do Loop
    do {
        cout << endl;

        vector<int> currentQuestion = GenerateRandomQuestion(mathLevel);

        try {
            currentQuestion = GenerateRandomQuestion(mathLevel);
        } catch (runtime_error &excpt) {
            cout << endl;
            cout << excpt.what() << endl; // display the error
            return -1; // end the program nicely
        }

        bool isCorrect = GiveThreeAttempts(userName, currentQuestion);

        if (isCorrect) {
            totalCorrect++;
        } else {
            totalIncorrect++;
        }

        allQuestions.push_back(currentQuestion);

        // Leveling system
        // This is what happens if you answer correctly 3 times
        CheckForLevelChange(totalCorrect, totalIncorrect, mathLevel);
        //End of Level adjustment

        getline(cin, ynResponse);

        ynResponse = YesNoQuestion(userName + " , do you want another question ");
    } while (ynResponse == "y" || ynResponse == "yes");

    DisplaySummaryReport(allQuestions);


    try {
        SaveCurrentGame(userName, allQuestions);
    } catch (runtime_error& e) {
        cout << endl;
        cout << e.what() << endl;
    }





    // tell user goodbye
    cout << "Keep calm and do Math" << endl;
    // End program
    cout << "End of the program." << endl;



    return 0;
} //end of main
