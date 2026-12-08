/****************************************************************************
Program......! MathTutorV5
Programmer(s)! Rafael Schmauch
Section......! 3 (12:00 pm)
Date.........! 11/30/2026
Github Repo..! https://github.com/MalachiByrd/MathTutorV4
Description: all prototypes for the math tutor functions
*********************************************************************/

#ifndef MATHTUTORV5_MATH_TUTOR_H
#define MATHTUTORV5_MATH_TUTOR_H

using namespace std;

void DisplayGameIntro();
int LoadPreviousGame(string userName, vector<vector<int>>& allQuestions);
string GetuserName();
vector<int> GenerateRandomQuestion(int mathLevel);
int GetNumericValue();
bool GiveThreeAttempts(string userName, vector<int> &currentQuestion);
void CheckForLevelChange(int &totalCorrect, int &totalIncorrect, int &mathLevel);
string YesNoQuestion(string question);
void DisplaySummaryReport(const vector<vector<int> > &allQuestions);
void SaveCurrentGame(string userName, const vector<vector<int>>& allQuestions);


#endif //MATHTUTORV5_MATH_TUTOR_H