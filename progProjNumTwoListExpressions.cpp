#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
using namespace std;

class Expression
{
private:
    int operand1;
    int operand2;
    char expressionOperator;

public:
    // Constructor sets up expression values
    Expression(int firstOperand, char op, int secondOperand)
    {
        operand1 = firstOperand;
        expressionOperator = op;
        operand2 = secondOperand;
    }

    // Calculates result based on operator
    int getResult() const
    {
        if (expressionOperator == '+')
        {
            return operand1 + operand2;
        }
        else if (expressionOperator == '-')
        {
            return operand1 - operand2;
        }
        else if (expressionOperator == '*')
        {
            return operand1 * operand2;
        }
        else if (expressionOperator == '/')
        {
            return operand1 / operand2;
        }
        else
        {
            return operand1 % operand2;
        }
    }

    // Returns the operator used in expression
    char getOperator() const
    {
        return expressionOperator;
    }

    // Formats expression into readable string
    string toString() const
    {
        stringstream output;

        output << setw(10) << operand1
               << setw(10) << expressionOperator
               << setw(10) << operand2
               << setw(10) << "="
               << setw(10) << getResult();

        return output.str();
    }
};

// Checks if operator is valid
bool isSupportedOperator(char op);
void addExpression(vector<Expression> &expressions);
void listAllExpressions(const vector<Expression> &expressions);
void listByOperator(const vector<Expression> &expressions);
void listSummary(const vector<Expression> &expressions);

// Returns true if operator is supported
bool isSupportedOperator(char op)
{
    return op == '+' || op == '-' || op == '/' || op == '*' || op == '%';
}

// Handles adding a new expression
void addExpression(vector<Expression> &expressions)
{
    int firstOperand;
    int secondOperand;
    char op;

    cout << "Please enter an expression: ";

    // Validate first number input
    if (!(cin >> firstOperand))
    {
        cout << "Invalid operand. Number is expected." << endl;
        cin.clear();            // Reset input error state
        cin.ignore(1000, '\n'); // Clear bad input
        return;
    }

    cin >> op;

    // Validate second number input
    if (!(cin >> secondOperand))
    {
        cout << "Invalid operand. Number is expected." << endl;
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }

    // Check if operator is allowed
    if (!isSupportedOperator(op))
    {
        cout << "Unsupported expression operator." << endl;
        cin.ignore(1000, '\n');
        return;
    }

    // Create and store new expression
    Expression newExpression(firstOperand, op, secondOperand);
    expressions.push_back(newExpression);

    // Display the added expression
    cout << newExpression.toString() << endl;
}

// Displays all stored expressions
void listAllExpressions(const vector<Expression> &expressions)
{
    // Check if list is empty
    if (expressions.size() == 0)
    {
        cout << "There is no expression." << endl;
        return;
    }

    cout << "All expressions:" << endl;

    // Loop through and print all expressions
    for (int i = 0; i < expressions.size(); i++)
    {
        cout << expressions[i].toString() << endl;
    }
}

// Displays expressions filtered by operator
void listByOperator(const vector<Expression> &expressions)
{
    // Check if list is empty
    if (expressions.size() == 0)
    {
        cout << "There is no expression." << endl;
        return;
    }

    char userSelectedOperator;
    bool foundMatch = false; // Tracks if any match found

    cout << "Enter an operator: ";
    cin >> userSelectedOperator;

    cout << "Expressions with operator " << userSelectedOperator << ":" << endl;

    // Loop and check matching operators
    for (int i = 0; i < expressions.size(); i++)
    {
        if (expressions[i].getOperator() == userSelectedOperator)
        {
            cout << expressions[i].toString() << endl;
            foundMatch = true;
        }
    }

    // If no matches were found
    if (!foundMatch)
    {
        cout << "No expression is found with the operator: "
             << userSelectedOperator << endl;
    }
}

// Displays summary of expressions
void listSummary(const vector<Expression> &expressions)
{
    // Checks if our list is empty
    if (expressions.size() == 0)
    {
        cout << "There is no expression." << endl;
        return;
    }

    int plusCount = 0;
    int minusCount = 0;
    int multiplyCount = 0;
    int divideCount = 0;
    int modCount = 0;

    // Initialize largest and smallest values
    int largestResult = expressions[0].getResult();
    int smallestResult = expressions[0].getResult();

    // Loops through expressions to count and compare
    for (int i = 0; i < expressions.size(); i++)
    {
        char currentOperator = expressions[i].getOperator();
        int currentResult = expressions[i].getResult();

        // Count each operator type
        if (currentOperator == '+')
        {
            plusCount++;
        }
        else if (currentOperator == '-')
        {
            minusCount++;
        }
        else if (currentOperator == '*')
        {
            multiplyCount++;
        }
        else if (currentOperator == '/')
        {
            divideCount++;
        }
        else if (currentOperator == '%')
        {
            modCount++;
        }

        // Update largest result found
        if (currentResult > largestResult)
        {
            largestResult = currentResult;
        }

        // Update smallest result found
        if (currentResult < smallestResult)
        {
            smallestResult = currentResult;
        }
    }

    // Displays our summary results
    cout << "Total number of expressions: " << expressions.size() << endl;
    cout << "Number of '+' expressions:   " << plusCount << endl;
    cout << "Number of '-' expressions:   " << minusCount << endl;
    cout << "Number of '*' expressions:   " << multiplyCount << endl;
    cout << "Number of '/' expressions:   " << divideCount << endl;
    cout << "Number of '%' expressions:   " << modCount << endl;
    cout << "Largest expression:          " << largestResult << endl;
    cout << "Smallest expression:         " << smallestResult << endl;
}

int main()
{
    // Stores all expressions
    vector<Expression> expressions;
    // Controls program loop
    bool isRunning = true;
    string command;

    // Main program loop
    while (isRunning)
    {
        cout << "Welcome to expression management program. \n";
        cout << "Please enter a command (add, listall, listbyoperator, listsummary, and exit): ";
        cin >> command;

        // Exit program condition
        if (command == "exit")
        {
            cout << "Thank you. Goodbye Important User :)" << endl;
            isRunning = false;
        }
        else if (command == "add")
        {
            addExpression(expressions);
        }
        else if (command == "listall")
        {
            listAllExpressions(expressions);
        }
        else if (command == "listbyoperator")
        {
            listByOperator(expressions);
        }
        else if (command == "listsummary")
        {
            listSummary(expressions);
        }
        else
        {
            cout << "Unsupported command. Please try again." << endl;
        }
    }

    return 0;
}