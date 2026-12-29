// utils.h contains the function prototypes for our helper functions.


// There are 12 helper functions 
// Trimming strings, checking email address, safely reading menu choices
// and sorting data

#pragma once // Tells the compiler to include this file only once
#include "models.h"
string trim(const string& s);   
string toLower(string s);
bool endsWith(const string& s, const string& end);
bool hasBar(const string& s);                       // '|' would break our text files
bool validNustEmail(const string& email);
bool containsText(const string& text, const string& word);
string readLine(const string& prompt);
int readInt(const string& prompt, int lo, int hi);  // keeps asking until valid
int splitBar(const string& line, string parts[], int maxParts);
void sortEventsByDate(Event events[], int count);   // insertion sort
bool validDateTime(const string& s);                // format YYYY-MM-DD HH:MM
void printEvent(const Event& e);                  // one line on the console
