# MathTutorv5
<b>Table of Content</b>
- [Summary](#summary)
- [Maintainers](#maintainers)
- [New Concepts Used](#new-concepts-used)

# Maintainers
[@RafsTech08](https://github.com/RafsTech08) Rafael Schmauch

# New Features 
- Divide main into several smaller functions
- store prototypes in a header file
- store all functions in a matching source file (other than main)
# New Concepts Used
- Functions (return type, parameters, arguments)
- header file and prototypes
- source file

# Summary
This is a Silly Simple Math Tutor for young children/teens.
- Display the program header
- Tells a few jokes
- Gets the user's name and welcomes to the user to the game
- Displays only one simple math question
- Gets the user's answer
- asks if user wants to continue
- levels up/down user based on performance
- It will generate 2 numbers between 1-10, expands range dependent on the user's preformance and then randomly select between addition, subtraction, multiply, and divide based on a third random number
  -Uses an outer do-while loop to continue until the user wants to quit
  -Uses an inner while loop to validate the user's input for "Do you want to continue?" accepting y, yes, n, no as valid input
  -Uses a for loop to give the user 3 attempts to answer the question correctly.
  After the third attempt, display the correct answer
  -After answering 3 correct answers in a row, level up increasing the range by 10
  -After answering 3 incorrect answers in a row, level down by the range of 10
  -Uses a while loop to validate numeric input
  -Now updated to use header files and source files

# Functions 
- DisplayGameIntro: Prints welcome banner and some silly (very not dad jokey) math jokes
- GetUserName: Gets the user's name, greets them, and returns the name
- GenerateRandomQuestion(mathLevel): Makes a random +,-,x, or ÷ question sized to the level user is at, returns question data as a vector, and avoids negative numbers
- GetNumericValue: Stops user from continuing until a numeric value has been inputted
- CheckForLevelChange(totalCorrect, totalIncorrect, mathLevel): Moves user up a level if 3 correct answers, and down if 3 incorrect, then resets the counters
- AskToPlayAgain(userName): Asks if user wants to continue, only accepts y/n, yes or no, returns answer in lower case
- DisplaySummaryReport(allQuestions): Prints a table of every question and user performance, followed by percent correct.
- 
