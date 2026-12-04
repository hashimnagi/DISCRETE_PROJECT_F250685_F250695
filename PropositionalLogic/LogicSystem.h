#pragma once

const int MAX_VARS = 4;      // Variables: p, q, r, s
const int MAX_ROWS = 16;     // Max truth table rows (2^4)
const int MAX_PREMISES = 10; // Max premises for an argument

// Reads a valid integer from the user
int readInt();


void runTruthTable();
void runEquivalence();
void runNormalForms();
void runArgumentCheck();
