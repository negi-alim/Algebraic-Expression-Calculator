
#include <iostream>
#include <string.h>
#include <cstdio>

using namespace std;

// Shift integer values one position to the left.
void shiftIntegers(int calculationValues[250], int index) {
    for (int i = index; i < 249; i++) {
        calculationValues[i] = calculationValues[i + 1];
    }

    calculationValues[249] = 0;
}

// Shift characters one position to the left.
void shiftCharacters(char expression[250], int index) {
    for (int i = index; expression[i] != '\0'; i++) {
        expression[i] = expression[i + 1];
    }
}

// Process arithmetic operations in the expression.
// Return false if a division by zero is detected.
bool processOperations(char expression[250], int calculationValues[250],
                       int startIndex, int endIndex) {
    int i = startIndex;

    if (expression[startIndex] == '+') {
        shiftCharacters(expression, i);
        shiftIntegers(calculationValues, i);
        i = startIndex;
        endIndex--;
    }

    if (expression[startIndex] == '-') {
        calculationValues[i + 1] = 0 - calculationValues[i + 1];
        shiftCharacters(expression, i);
        shiftIntegers(calculationValues, i);
        i = startIndex;
        endIndex--;
    }

    // Process multiplication and division first.
    for (; i < endIndex; i++) {

        if (expression[i] == '*' || expression[i] == '/') {

            if (expression[i] == '*') {
                calculationValues[i - 1] =
                    calculationValues[i - 1] * calculationValues[i + 1];

                shiftIntegers(calculationValues, i);
                shiftIntegers(calculationValues, i);

                shiftCharacters(expression, i);
                shiftCharacters(expression, i);

                i = startIndex;
                endIndex = endIndex - 2;
            }

            if (expression[i] == '/') {

                // Prevent division by zero.
                if (calculationValues[i + 1] == 0) {
                    return false;
                }

                calculationValues[i - 1] =
                    calculationValues[i - 1] / calculationValues[i + 1];

                shiftCharacters(expression, i);
                shiftCharacters(expression, i);

                shiftIntegers(calculationValues, i);
                shiftIntegers(calculationValues, i);

                i = startIndex;
                endIndex = endIndex - 2;
            }
        }
    }

    // Process addition and subtraction.
    for (i = startIndex; i < endIndex; i++) {

        if (expression[i] == '+' || expression[i] == '-') {

            if (expression[i] == '+') {
                calculationValues[i - 1] =
                    calculationValues[i - 1] + calculationValues[i + 1];

                shiftCharacters(expression, i);
                shiftCharacters(expression, i);

                shiftIntegers(calculationValues, i);
                shiftIntegers(calculationValues, i);

                i = startIndex;
                endIndex = endIndex - 2;
            }

            if (expression[i] == '-') {
                calculationValues[i - 1] =
                    calculationValues[i - 1] - calculationValues[i + 1];

                shiftCharacters(expression, i);
                shiftCharacters(expression, i);

                shiftIntegers(calculationValues, i);
                shiftIntegers(calculationValues, i);

                i = startIndex;
                endIndex = endIndex - 2;
            }
        }
    }

    return true;
}

class Stack {
private:
    int openingTop = -1, closingTop = -1;

public:
    char openingParentheses[250];
    char closingParentheses[250];

    void push() {
        openingTop++;
        openingParentheses[openingTop] = '(';
    }

    void pop() {
        if (openingTop == -1) {
            closingTop++;
            closingParentheses[closingTop] = ')';
        }
        else {
            openingTop--;
        }
    }

    int getOpeningTop() {
        return openingTop;
    }

    int getClosingTop() {
        return closingTop;
    }

    void reset() {
        openingTop = -1;
        closingTop = -1;
    }
};

// Check whether the expression has a valid arithmetic structure.
bool checkExpressionSyntax(char expression[]) {
    int parenthesesLevel = 0;
    bool expectingOperand = true;

    for (int i = 0; expression[i] != '\0'; i++) {

        if (expression[i] >= 'a' && expression[i] <= 'z') {

            if (!expectingOperand) {
                return false;
            }

            expectingOperand = false;
        }
        else if (expression[i] == '(') {

            if (!expectingOperand) {
                return false;
            }

            parenthesesLevel++;
            expectingOperand = true;
        }
        else if (expression[i] == ')') {

            if (expectingOperand || parenthesesLevel == 0) {
                return false;
            }

            parenthesesLevel--;
            expectingOperand = false;
        }
        else if (expression[i] == '+' ||
                 expression[i] == '-' ||
                 expression[i] == '*' ||
                 expression[i] == '/') {

            if (expectingOperand) {
                return false;
            }

            expectingOperand = true;
        }
        else {
            return false;
        }
    }

    return !expectingOperand && parenthesesLevel == 0;
}

class Calculator {
private:
    int openingCount, closingCount;

public:
    int parenthesesChecked = 0;
    int variablesAssigned = 0;
    int syntaxError = 0;

    char expression[250], uniqueVariables[250];
    int calculationValues[250] = {};
    int temporaryValues[100];

    Stack parenthesesStack;

    void parenthesesCheck() {
        parenthesesChecked = 1;
        syntaxError = 0;

        parenthesesStack.reset();

        // Count opening parentheses.
        for (int i = 0; expression[i] != '\0'; i++) {
            if (expression[i] == '(') {
                parenthesesStack.push();
            }
        }

        // Match closing parentheses with opening parentheses.
        for (int i = 0; expression[i] != '\0'; i++) {
            if (expression[i] == ')') {
                parenthesesStack.pop();
            }
        }

        openingCount = parenthesesStack.getOpeningTop();
        closingCount = parenthesesStack.getClosingTop();

        if (openingCount != -1) {
            cout << "\nThere are " << openingCount + 1
                 << " unmatched opening parentheses '('." << endl;
        }

        if (closingCount != -1) {
            cout << "\nThere are " << closingCount + 1
                 << " unmatched closing parentheses ')'." << endl;
        }

        if (openingCount == -1 && closingCount == -1) {
            cout << "\nThe number of opening and closing parentheses matches." << endl;
        }
        else {
            syntaxError = 1;
        }
    }

    void syntaxCheck() {

        if (!checkExpressionSyntax(expression)) {
            syntaxError = 1;

            cout << "\nError: Invalid expression syntax." << endl;
            cout << "Check the operators, variables, and parentheses." << endl;
        }
        else {
            cout << "\nThe expression syntax is valid." << endl;
        }
    }

    void getNumbers() {
        variablesAssigned = 1;

        strcpy(uniqueVariables, expression);

        int k;

        // Copy the expression into the integer array.
        for (k = 0; expression[k] != '\0'; k++) {
            calculationValues[k] = expression[k];
        }

        calculationValues[k] = '\0';

        // Keep only unique lowercase variables.
        for (int i = 0; expression[i] != '\0'; i++) {

            if (expression[i] < 'a' || expression[i] > 'z') {
                uniqueVariables[i] = ' ';
            }
            else {

                for (int j = 0; expression[j] != '\0'; j++) {

                    if (uniqueVariables[i] == uniqueVariables[j]
                        && i != j) {

                        uniqueVariables[j] = ' ';
                    }
                }
            }
        }

        // Ask the user to enter a value for each variable.
        for (int i = 0; uniqueVariables[i] != '\0'; i++) {

            if (uniqueVariables[i] != ' ') {

                cout << "\nEnter an integer value for "
                     << uniqueVariables[i] << ": ";

                cin >> calculationValues[i];

                // Assign the entered value to every occurrence of the variable.
                for (int j = 0; expression[j] != '\0'; j++) {

                    if (expression[j] == uniqueVariables[i]) {
                        calculationValues[j] = calculationValues[i];
                    }
                }
            }
        }
    }

    void solve() {
        int startIndex, endIndex;

        cout << "\nExpression with assigned values:" << endl;

        // Display the expression with its assigned values.
        for (int i = 0; expression[i] != '\0'; i++) {

            if (expression[i] == '(' ||
                expression[i] == ')' ||
                expression[i] == '+' ||
                expression[i] == '-' ||
                expression[i] == '*' ||
                expression[i] == '/') {

                printf("%c", expression[i]);
            }
            else {
                printf("%d", calculationValues[i]);
            }
        }

        cout << "\n\nCalculation steps:" << endl;

        while (expression[1] != '\0') {

            // Find the opening parenthesis.
            for (startIndex = strlen(expression) - 1;
                 expression[startIndex] != '(' && startIndex > 0;
                 startIndex--) {
            }

            if (expression[startIndex] == '(') {

                if (expression[startIndex + 1] == '*' ||
                    expression[startIndex + 1] == '/') {

                    cout << "\nError: Invalid expression syntax!" << endl;
                    return;
                }

                shiftIntegers(calculationValues, startIndex);
                shiftCharacters(expression, startIndex);
            }

            // Find the closing parenthesis.
            for (endIndex = startIndex;
                 expression[endIndex] != ')' &&
                 expression[endIndex] != '\0';
                 endIndex++) {
            }

            if (expression[endIndex] == ')') {

                if (expression[endIndex - 1] == '*' ||
                    expression[endIndex - 1] == '/' ||
                    expression[endIndex - 1] == '-' ||
                    expression[endIndex - 1] == '+') {

                    cout << "\nError: Invalid expression syntax!" << endl;
                    return;
                }

                shiftCharacters(expression, endIndex);
                shiftIntegers(calculationValues, endIndex);
            }

            if (!processOperations(expression, calculationValues,
                                   startIndex, endIndex)) {

                cout << "\nError: Division by zero is not allowed." << endl;
                return;
            }

            cout << "\n";

            // Display the current state of the expression.
            for (int i = 0; expression[i] != '\0'; i++) {

                if (expression[i] == '(' ||
                    expression[i] == ')' ||
                    expression[i] == '+' ||
                    expression[i] == '-' ||
                    expression[i] == '*' ||
                    expression[i] == '/') {

                    printf("%c", expression[i]);
                }
                else {
                    printf("%d", calculationValues[i]);
                }
            }
        }

        cout << "\n\nCalculation completed successfully." << endl;
    }
};

int main() {
    int selectedOption;

    cout << "========== ALGEBRAIC EXPRESSION CALCULATOR ==========" << endl;
    cout << "Enter an algebraic expression containing lowercase variables." << endl;
    cout << "Supported operators: +, -, *, /" << endl;
    cout << "Parentheses are also supported." << endl;
    cout << "Example: a+b*(c-d)" << endl;

    Calculator calculator;

    cout << "\nExpression: ";

    cin.width(250);
    cin >> calculator.expression;

    if (cin.fail()) {
        cout << "\nError: Unable to read the expression." << endl;
        return 1;
    }

    cout << "\nAvailable options:" << endl;
    cout << "1) Check parentheses and expression syntax" << endl;
    cout << "2) Assign values to variables" << endl;
    cout << "3) Calculate the expression" << endl;

    while (1) {

        cout << "\nSelect an option (1-3): ";
        cin >> selectedOption;

        if (selectedOption == 1) {
            calculator.parenthesesCheck();
            calculator.syntaxCheck();
        }

        if (selectedOption == 2) {
            calculator.getNumbers();
        }

        if (selectedOption == 3) {

            if (calculator.syntaxError == 1) {
                cout << "\nThe expression contains syntax errors." << endl;
                cout << "Please check the expression before calculating." << endl;
                break;
            }
            else if (calculator.parenthesesChecked == 1 &&
                     calculator.variablesAssigned == 1) {

                calculator.solve();
                break;
            }
            else {
                cout << "\nPlease complete both steps before calculating:" << endl;
                cout << "1) Check parentheses and expression syntax." << endl;
                cout << "2) Assign values to all variables." << endl;
            }
        }

        if (selectedOption < 1 || selectedOption > 3) {
            cout << "\nInvalid option. Please select a number from 1 to 3." << endl;
        }
    }

    return 0;
}
