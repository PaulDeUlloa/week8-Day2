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
    Expression(int firstOperand, char op, int secondOperand)
    {
        operand1 = firstOperand;
        expressionOperator = op;
        operand2 = secondOperand;
    }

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

    char getOperator() const
    {
        return expressionOperator;
    }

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

bool isSupportedOperator(char op);
void addExpression(vector<Expression> &expressions);
void listAllExpressions(const vector<Expression> &expressions);
void listByOperator(const vector<Expression> &expressions);
void listSummary(const vector<Expression> &expressions);

bool isSupportedOperator(char op)
{
    return op == '+' || op == '-' || op == '/' || op == '*' || op == '%';
}

void addExpression(vector<Expression> &expressions)
{
    int firstOperand;
    int secondOperand;
    char op;

    cout << "Please enter an expression: ";

    if (!(cin >> firstOperand))
    {
        cout << "Invalid operand. Number is expected." << endl;
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }

    cin >> op;

    if (!(cin >> secondOperand))
    {
        cout << "Invalid operand. Number is expected." << endl;
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }

    if (!isSupportedOperator(op))
    {
        cout << "Unsupported expression operator." << endl;
        cin.ignore(1000, '\n');
        return;
    }

    Expression newExpression(firstOperand, op, secondOperand);
    expressions.push_back(newExpression);

    cout << newExpression.toString() << endl;
}

void listAllExpressions(const vector<Expression> &expressions)
{
    if (expressions.size() == 0)
    {
        cout << "There is no expression." << endl;
        return;
    }

    cout << "All expressions:" << endl;

    for (int i = 0; i < expressions.size(); i++)
    {
        cout << expressions[i].toString() << endl;
    }
}

void listByOperator(const vector<Expression> &expressions)
{
    if (expressions.size() == 0)
    {
        cout << "There is no expression." << endl;
        return;
    }

    char userSelectedOperator;
    bool foundMatch = false;

    cout << "Enter an operator: ";
    cin >> userSelectedOperator;

    cout << "Expressions with operator " << userSelectedOperator << ":" << endl;

    for (int i = 0; i < expressions.size(); i++)
    {
        if (expressions[i].getOperator() == userSelectedOperator)
        {
            cout << expressions[i].toString() << endl;
            foundMatch = true;
        }
    }

    if (!foundMatch)
    {
        cout << "No expression is found with the operator: "
             << userSelectedOperator << endl;
    }
}

void listSummary(const vector<Expression> &expressions)
{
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

    int largestResult = expressions[0].getResult();
    int smallestResult = expressions[0].getResult();

    for (int i = 0; i < expressions.size(); i++)
    {
        char currentOperator = expressions[i].getOperator();
        int currentResult = expressions[i].getResult();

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

        if (currentResult > largestResult)
        {
            largestResult = currentResult;
        }

        if (currentResult < smallestResult)
        {
            smallestResult = currentResult;
        }
    }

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
    vector<Expression> expressions;
    bool isRunning = true;
    string command;

    while (isRunning)
    {
        cout << "Welcome to expression management program. \n";
        cout << "Please enter a command (add, listall, listbyoperator, listsummary, and exit): ";
        cin >> command;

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