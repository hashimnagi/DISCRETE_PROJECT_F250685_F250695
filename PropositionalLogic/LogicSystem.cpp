#include "LogicSystem.h"
#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

// ============================================================
// HELPER FUNCTIONS
// ============================================================

// Convert bool to 'T' or 'F'
char toTF(bool value) {
    if (value) {
        return 'T';
    }
    return 'F';
}

// Calculating 2^exp
int powerOfTwo(int exp) {
    int result = 1;
    for (int i = 0; i < exp; i++) {
        result = result * 2;
    }
    return result;
}

// Reads an integer and clear leftover input
int readInt() {
    int num;
    while (!(cin >> num)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Enter a valid number: ";
    }
    cin.ignore(1000, '\n');
    return num;
}

// Print a simple horizontal divider
void printLine(int length) {
    for (int i = 0; i < length; i++) {
        cout << "-";
    }
    cout << endl;
}

// Return array index for p, q, r, or s
int getVarIndex(char v) {
    if (v == 'p') 
        return 0;
    if (v == 'q')
        return 1;
    if (v == 'r') 
        return 2;

    return 3;
}

// for marking which variables appear in an expression
void markVariables(const string& expr, bool present[MAX_VARS]) {
    for (int i = 0; i < (int)expr.length(); i++) {
        char ch = expr[i];
        if (ch == 'p' || ch == 'P') 
            present[0] = true;
        else if (ch == 'q' || ch == 'Q') 
            present[1] = true;
        else if (ch == 'r' || ch == 'R') 
            present[2] = true;
        else if (ch == 's' || ch == 'S') 
            present[3] = true;
    }
}

// Copy active variables into vars[] and return how many were found
int collectVariables(const bool present[MAX_VARS], char vars[MAX_VARS]) {
    char allVars[MAX_VARS] = { 'p', 'q', 'r', 's' };
    int count = 0;

    for (int i = 0; i < MAX_VARS; i++) {
        if (present[i]) {
            vars[count] = allVars[i];
            count++;
        }
    }
    return count;
}

// Set T/F values for a specific combination index
void setCombination(int index, const char vars[MAX_VARS], int numVars, bool vals[MAX_VARS]) {
    for (int i = 0; i < MAX_VARS; i++) {
        vals[i] = false;
    }

    for (int v = 0; v < numVars; v++) {
        int blockSize = powerOfTwo(numVars - 1 - v);
        bool truthVal = ((index / blockSize) % 2 == 0);
        int idx = getVarIndex(vars[v]);
        vals[idx] = truthVal;
    }
}

// Print variable values for one case (e.g., p=T, q=F)
void printCase(const char vars[MAX_VARS], int numVars, const bool vals[MAX_VARS]) {
    for (int v = 0; v < numVars; v++) {
        int idx = getVarIndex(vars[v]);
        cout << vars[v] << "=" << toTF(vals[idx]);
        if (v < numVars - 1) {
            cout << ", ";
        }
    }
}

// Brief syntax reminder for custom inputs
void showSyntax() {
    cout << endl;
    cout << "Variables: p, q, r, s" << endl;
    cout << "Operators: ! or ~ (NOT), & (AND), | (OR), -> (IMPLIES), <-> (IFF)" << endl;
    cout << endl;
}

// ============================================================
// EXPRESSION PARSER & EVALUATOR
// Precedence: ()  >  !/~  >  &  >  |  >  ->  >  <->
// ============================================================

bool parseIff(const string& expr, int& pos, const bool vals[MAX_VARS], bool& valid);

void skipSpaces(const string& expr, int& pos) {
    while (pos < (int)expr.length() && (expr[pos] == ' ' || expr[pos] == '\t')) {
        pos++;
    }
}

bool parsePrimary(const string& expr, int& pos, const bool vals[MAX_VARS], bool& valid) 
{
    skipSpaces(expr, pos);

    if (pos >= (int)expr.length()) {
        valid = false;
        return false;
    }

    char ch = expr[pos];

    if (ch == '(') {
        pos++;
        bool result = parseIff(expr, pos, vals, valid);
        skipSpaces(expr, pos);

        if (pos >= (int)expr.length() || expr[pos] != ')') {
            valid = false;
            return false;
        }
        pos++;
        return result;
    }

    if (ch == 'p' || ch == 'P') 
    { 
        pos++; return vals[0]; 
    }

    if (ch == 'q' || ch == 'Q') 
    { 
        pos++; return vals[1];
    }

    if (ch == 'r' || ch == 'R')
    { 
        pos++; return vals[2]; 
    }

    if (ch == 's' || ch == 'S') 
    { 
        pos++; return vals[3]; 
    }

    if (ch == 'T' || ch == '1')
    {
        pos++; return true; 
    }

    if (ch == 'F' || ch == '0')
    {
        pos++; return false; 
    }

    valid = false;
    return false;
}

bool parseNot(const string& expr, int& pos, const bool vals[MAX_VARS], bool& valid) 
{
    skipSpaces(expr, pos);

    if (pos < (int)expr.length() && (expr[pos] == '!' || expr[pos] == '~')) {
        pos++;
        return !parseNot(expr, pos, vals, valid);
    }
    return parsePrimary(expr, pos, vals, valid);
}

bool parseAnd(const string& expr, int& pos, const bool vals[MAX_VARS], bool& valid) 
{
    bool left = parseNot(expr, pos, vals, valid);

    while (valid) 
    {
        skipSpaces(expr, pos);
        if (pos < (int)expr.length() && expr[pos] == '&')
        {
            pos++;
            bool right = parseNot(expr, pos, vals, valid);
            left = (left && right);
        }
        else
        {
            break;
        }
    }
    return left;
}

bool parseOr(const string& expr, int& pos, const bool vals[MAX_VARS], bool& valid) 
{
    bool left = parseAnd(expr, pos, vals, valid);

    while (valid) {
        skipSpaces(expr, pos);
        if (pos < (int)expr.length() && expr[pos] == '|') {
            pos++;
            bool right = parseAnd(expr, pos, vals, valid);
            left = (left || right);
        }
        else {
            break;
        }
    }
    return left;
}

bool parseImplies(const string& expr, int& pos, const bool vals[MAX_VARS], bool& valid)
{
    bool left = parseOr(expr, pos, vals, valid);
    skipSpaces(expr, pos);

    if (valid && pos + 1 < (int)expr.length() && expr[pos] == '-' && expr[pos + 1] == '>') {
        pos = pos + 2;
        bool right = parseImplies(expr, pos, vals, valid);
        return (!left || right);
    }
    return left;
}

bool parseIff(const string& expr, int& pos, const bool vals[MAX_VARS], bool& valid) 
{
    bool left = parseImplies(expr, pos, vals, valid);

    while (valid) {
        skipSpaces(expr, pos);

        if (pos + 2 < (int)expr.length() &&
            expr[pos] == '<' && expr[pos + 1] == '-' && expr[pos + 2] == '>') {
            pos = pos + 3;
            bool right = parseImplies(expr, pos, vals, valid);
            left = (left == right);
        }
        else 
        {
            break;
        }
    }
    return left;
}

bool evaluateExpression(const string& expr, const bool vals[MAX_VARS], bool& valid) {
    int pos = 0;
    valid = true;

    bool result = parseIff(expr, pos, vals, valid);
    skipSpaces(expr, pos);

    if (pos != (int)expr.length()) 
    {
        valid = false;
        return false;
    }
    return result;
}

bool isValidExpression(const string& expr) 
{
    bool dummy[MAX_VARS] = { false, false, false, false };
    bool valid = true;
    evaluateExpression(expr, dummy, valid);
    return valid;
}

// ============================================================
// 1. TRUTH TABLE & CLASSIFICATION
// ============================================================

void showTruthTable(const string& expr) 
{
    cout << endl;
    cout << "Expression: " << expr << endl;

    if (!isValidExpression(expr)) {
        cout << "Invalid expression." << endl;
        return;
    }

    bool present[MAX_VARS] = { false, false, false, false };
    markVariables(expr, present);

    char vars[MAX_VARS];
    int numVars = collectVariables(present, vars);
    int totalCases = powerOfTwo(numVars);

    cout << endl;
    for (int v = 0; v < numVars; v++) 
    {
        cout << setw(3) << vars[v] << " |";
    }
    cout << " Result" << endl;
    printLine(numVars * 5 + 8);

    int trueCount = 0;
    int falseCount = 0;

    for (int i = 0; i < totalCases; i++) 
    {
        bool vals[MAX_VARS];
        setCombination(i, vars, numVars, vals);

        bool valid = true;
        bool res = evaluateExpression(expr, vals, valid);

        if (res) trueCount++;
        else falseCount++;

        for (int v = 0; v < numVars; v++)
        {
            int idx = getVarIndex(vars[v]);
            cout << setw(3) << toTF(vals[idx]) << " |";
        }
        cout << "   " << toTF(res) << endl;
    }

    cout << endl;
    if (trueCount == totalCases) 
    {
        cout << "Type: Tautology" << endl;
    }
    else if (falseCount == totalCases) 
    {
        cout << "Type: Contradiction" << endl;
    }
    else 
    {
        cout << "Type: Contingency" << endl;
    }
}

void runTruthTable() {
    string t1 = "((p -> q) & (q -> r)) -> (p -> r)";
    string t2 = "(p | q) & (!p & !q)";
    string t3 = "(p <-> q) <-> ((p -> q) & (q -> p))";
    string t4 = "((p & q) -> r) <-> (p -> (q -> r))";

    cout << endl;
    cout << "--- Truth Table & Classification ---" << endl;
    cout << "1. Run All Test Expressions" << endl;
    cout << "2. " << t1 << endl;
    cout << "3. " << t2 << endl;
    cout << "4. " << t3 << endl;
    cout << "5. " << t4 << endl;
    cout << "6. Custom Expression" << endl;
    cout << "Choice: ";

    int choice = readInt();

    if (choice == 1) {
        showTruthTable(t1);
        showTruthTable(t2);
        showTruthTable(t3);
        showTruthTable(t4);
    }
    else if (choice == 2) 
        showTruthTable(t1);
    else if (choice == 3) 
        showTruthTable(t2);
    else if (choice == 4) 
        showTruthTable(t3);
    else if (choice == 5) 
        showTruthTable(t4);
    else if (choice == 6)
    {
        showSyntax();
        string expr;
        cout << "Expression: ";
        getline(cin, expr);
        showTruthTable(expr);
    }
    else 
    {
        cout << "Invalid choice." << endl;
    }
}

// ============================================================
// 2. LOGICAL EQUIVALENCE CHECK
// ============================================================

void checkEquivalence(const string& exprP, const string& exprQ) {
    cout << endl;
    cout << "P: " << exprP << endl;
    cout << "Q: " << exprQ << endl;

    if (!isValidExpression(exprP) || !isValidExpression(exprQ)) {
        cout << "Invalid expression." << endl;
        return;
    }

    bool present[MAX_VARS] = { false, false, false, false };
    markVariables(exprP, present);
    markVariables(exprQ, present);

    char vars[MAX_VARS];
    int numVars = collectVariables(present, vars);
    int totalCases = powerOfTwo(numVars);

    cout << endl;
    for (int v = 0; v < numVars; v++) {
        cout << setw(3) << vars[v] << " |";
    }
    cout << "  P |  Q | Equal" << endl;
    printLine(numVars * 5 + 17);

    bool equivalent = true;
    int mismatchIndex[MAX_ROWS];
    bool mismatchP[MAX_ROWS];
    bool mismatchQ[MAX_ROWS];
    int mismatchCount = 0;

    for (int i = 0; i < totalCases; i++) {
        bool vals[MAX_VARS];
        setCombination(i, vars, numVars, vals);

        bool validP = true, validQ = true;
        bool resP = evaluateExpression(exprP, vals, validP);
        bool resQ = evaluateExpression(exprQ, vals, validQ);
        bool same = (resP == resQ);

        if (!same) {
            equivalent = false;
            mismatchIndex[mismatchCount] = i;
            mismatchP[mismatchCount] = resP;
            mismatchQ[mismatchCount] = resQ;
            mismatchCount++;
        }

        for (int v = 0; v < numVars; v++) {
            int idx = getVarIndex(vars[v]);
            cout << setw(3) << toTF(vals[idx]) << " |";
        }
        cout << setw(3) << toTF(resP) << " |";
        cout << setw(3) << toTF(resQ) << " | ";

        if (same) cout << "Yes" << endl;
        else cout << "No" << endl;
    }

    cout << endl;
    if (equivalent) {
        cout << "Result: Equivalent" << endl;
    }
    else {
        cout << "Result: Not Equivalent" << endl;
        cout << "Counterexamples:" << endl;

        for (int i = 0; i < mismatchCount; i++) {
            bool vals[MAX_VARS];
            setCombination(mismatchIndex[i], vars, numVars, vals);

            cout << "  ";
            printCase(vars, numVars, vals);
            cout << " (P=" << toTF(mismatchP[i]) << ", Q=" << toTF(mismatchQ[i]) << ")" << endl;
        }
    }
}

void runEquivalence() {
    string p1 = "!(p | (q & r))";
    string q1 = "(!p & !q) | (!p & !r)";

    string p2 = "(p -> q) -> r";
    string q2 = "p -> (q -> r)";

    cout << endl;
    cout << "--- Logical Equivalence Check ---" << endl;
    cout << "1. Run Both Test Pairs" << endl;
    cout << "2. " << p1 << "  vs  " << q1 << endl;
    cout << "3. " << p2 << "  vs  " << q2 << endl;
    cout << "4. Custom Pair" << endl;
    cout << "Choice: ";

    int choice = readInt();

    if (choice == 1) {
        checkEquivalence(p1, q1);
        checkEquivalence(p2, q2);
    }
    else if (choice == 2)
        checkEquivalence(p1, q1);
    else if (choice == 3) 
        checkEquivalence(p2, q2);
    else if (choice == 4) 
    {
        showSyntax();
        string pExpr, qExpr;
        cout << "P: ";
        getline(cin, pExpr);
        cout << "Q: ";
        getline(cin, qExpr);
        checkEquivalence(pExpr, qExpr);
    }
    else 
    {
        cout << "Invalid choice." << endl;
    }
}

// ============================================================
// 3. NORMAL FORMS (DNF & CNF)
// ============================================================

void showNormalForms(const string& expr) {
    cout << endl;
    cout << "Expression: " << expr << endl;

    if (!isValidExpression(expr)) {
        cout << "Invalid expression." << endl;
        return;
    }

    bool present[MAX_VARS] = { false, false, false, false };
    markVariables(expr, present);

    char vars[MAX_VARS];
    int numVars = collectVariables(present, vars);

    if (numVars == 0) 
    {
        cout << "No variables found." << endl;
        return;
    }

    int totalCases = powerOfTwo(numVars);
    bool results[MAX_ROWS];
    int trueCount = 0;
    int falseCount = 0;

    cout << endl;
    for (int v = 0; v < numVars; v++) 
    {
        cout << setw(3) << vars[v] << " |";
    }
    cout << " Result" << endl;
    printLine(numVars * 5 + 8);

    for (int i = 0; i < totalCases; i++) 
    {
        bool vals[MAX_VARS];
        setCombination(i, vars, numVars, vals);

        bool valid = true;
        results[i] = evaluateExpression(expr, vals, valid);

        if (results[i]) trueCount++;
        else falseCount++;

        for (int v = 0; v < numVars; v++) {
            int idx = getVarIndex(vars[v]);
            cout << setw(3) << toTF(vals[idx]) << " |";
        }
        cout << "   " << toTF(results[i]) << endl;
    }

    // Build DNF
    cout << endl;
    cout << "DNF: ";
    if (trueCount == 0) 
    {
        cout << "always False" << endl;
    }
    else
    {
        bool first = true;
        for (int i = 0; i < totalCases; i++) 
        {
            if (results[i]) {
                if (!first) cout << " | ";
                first = false;

                bool vals[MAX_VARS];
                setCombination(i, vars, numVars, vals);

                cout << "(";
                for (int v = 0; v < numVars; v++) 
                {
                    int idx = getVarIndex(vars[v]);
                    if (vals[idx]) 
                        cout << vars[v];
                    else 
                        cout << "!" << vars[v];

                    if (v < numVars - 1) cout << " & ";
                }
                cout << ")";
            }
        }
        cout << endl;
    }

    // Build CNF
    cout << "CNF: ";
    if (falseCount == 0) {
        cout << "None (always True)" << endl;
    }
    else {
        bool first = true;
        for (int i = 0; i < totalCases; i++) {
            if (!results[i]) {
                if (!first)
                    cout << " & ";
                first = false;

                bool vals[MAX_VARS];
                setCombination(i, vars, numVars, vals);

                cout << "(";
                for (int v = 0; v < numVars; v++) {
                    int idx = getVarIndex(vars[v]);
                    if (!vals[idx]) 
                        cout << vars[v];
                    else cout << "!" << vars[v];

                    if (v < numVars - 1) cout << " | ";
                }
                cout << ")";
            }
        }
        cout << endl;
    }
}

void runNormalForms() {
    cout << endl;
    cout << "--- Normal Forms (DNF & CNF) ---" << endl;
    cout << "1. Custom Expression" << endl;
    cout << "2. (p -> q) & (q | r)" << endl;
    cout << "3. ((p -> q) & (q -> r)) -> (p -> r)" << endl;
    cout << "4. (p | q) & (!p & !q)" << endl;
    cout << "Choice: ";

    int choice = readInt();

    if (choice == 1) {
        showSyntax();
        string expr;
        cout << "Expression: ";
        getline(cin, expr);
        showNormalForms(expr);
    }
    else if (choice == 2)
        showNormalForms("(p -> q) & (q | r)");
    else if (choice == 3)
        showNormalForms("((p -> q) & (q -> r)) -> (p -> r)");
    else if (choice == 4)
        showNormalForms("(p | q) & (!p & !q)");
    else {
        cout << "Invalid choice." << endl;
    }
}

// ============================================================
// 4. ARGUMENT VALIDITY CHECK
// ============================================================

void checkArgument(const string premises[], int numPremises, const string& conclusion) {
    cout << endl;
    for (int i = 0; i < numPremises; i++) {
        cout << "P" << (i + 1) << ": " << premises[i] << endl;
    }
    cout << "Conclusion: " << conclusion << endl;

    for (int i = 0; i < numPremises; i++) {
        if (!isValidExpression(premises[i])) {
            cout << "Invalid premise P" << (i + 1) << "." << endl;
            return;
        }
    }
    if (!isValidExpression(conclusion)) {
        cout << "Invalid conclusion." << endl;
        return;
    }

    bool present[MAX_VARS] = { false, false, false, false };
    for (int i = 0; i < numPremises; i++) {
        markVariables(premises[i], present);
    }
    markVariables(conclusion, present);

    char vars[MAX_VARS];
    int numVars = collectVariables(present, vars);
    int totalCases = powerOfTwo(numVars);

    cout << endl;
    for (int v = 0; v < numVars; v++) {
        cout << setw(3) << vars[v] << " |";
    }
    for (int i = 0; i < numPremises; i++) {
        string label = "P" + to_string(i + 1);
        cout << setw(3) << label << " |";
    }
    cout << "  C | P->C" << endl;
    printLine((numVars + numPremises + 1) * 5 + 6);

    bool isValidArg = true;
    int failIndex[MAX_ROWS];
    int failCount = 0;

    for (int i = 0; i < totalCases; i++) {
        bool vals[MAX_VARS];
        setCombination(i, vars, numVars, vals);

        bool premVals[MAX_PREMISES];
        bool allPremisesTrue = true;

        for (int p = 0; p < numPremises; p++) {
            bool valid = true;
            premVals[p] = evaluateExpression(premises[p], vals, valid);
            if (!premVals[p]) {
                allPremisesTrue = false;
            }
        }

        bool validC = true;
        bool concVal = evaluateExpression(conclusion, vals, validC);
        bool implication = (!allPremisesTrue || concVal);

        if (!implication) {
            isValidArg = false;
            failIndex[failCount] = i;
            failCount++;
        }

        for (int v = 0; v < numVars; v++) {
            int idx = getVarIndex(vars[v]);
            cout << setw(3) << toTF(vals[idx]) << " |";
        }
        for (int p = 0; p < numPremises; p++) {
            cout << setw(3) << toTF(premVals[p]) << " |";
        }
        cout << setw(3) << toTF(concVal) << " |";
        cout << "   " << toTF(implication) << endl;
    }

    cout << endl;
    if (isValidArg) {
        cout << "Result: Valid Argument" << endl;
    }
    else {
        cout << "Result: Invalid Argument" << endl;
        cout << "Counterexamples:" << endl;

        for (int i = 0; i < failCount; i++) {
            bool vals[MAX_VARS];
            setCombination(failIndex[i], vars, numVars, vals);

            cout << "  ";
            printCase(vars, numVars, vals);
            cout << endl;
        }
    }
}

void runArgumentCheck() {
    string arg1[3] = { "p -> q", "q -> r", "!r" };
    string c1 = "!p";

    string arg2[2] = { "p -> q", "q" };
    string c2 = "p";

    string arg3[3] = { "(p | q) -> r", "!r | s", "p" };
    string c3 = "s";

    cout << endl;
    cout << "--- Argument Validity Check ---" << endl;
    cout << "1. Run All Test Arguments" << endl;
    cout << "2. Test Argument 1" << endl;
    cout << "3. Test Argument 2" << endl;
    cout << "4. Test Argument 3" << endl;
    cout << "5. Custom Argument" << endl;
    cout << "Choice: ";

    int choice = readInt();

    if (choice == 1) {
        checkArgument(arg1, 3, c1);
        checkArgument(arg2, 2, c2);
        checkArgument(arg3, 3, c3);
    }
    else if (choice == 2) 
        checkArgument(arg1, 3, c1);
    else if (choice == 3) 
        checkArgument(arg2, 2, c2);
    else if (choice == 4) 
        checkArgument(arg3, 3, c3);
    else if (choice == 5) {
        showSyntax();
        cout << "Number of premises (1-" << MAX_PREMISES << "): ";
        int k = readInt();

        if (k < 1 || k > MAX_PREMISES) {
            cout << "Invalid number of premises." << endl;
            return;
        }

        string premises[MAX_PREMISES];
        for (int i = 0; i < k; i++) {
            cout << "P" << (i + 1) << ": ";
            getline(cin, premises[i]);
        }

        string conc;
        cout << "Conclusion: ";
        getline(cin, conc);

        checkArgument(premises, k, conc);
    }
    else {
        cout << "Invalid choice." << endl;
    }
}