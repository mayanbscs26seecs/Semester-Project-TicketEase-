#include <iostream>
#include <cstdlib>
#include <cctype>
#include "utils.h"


// String helpers
string trim(const string& s) {  // Remove space, tabs and new lines from the start and the end of string
  int a = 0, b = (int)s.size();
  while (a < b && isspace((unsigned char)s[a])) a++;
  while (b > a && isspace((unsigned char)s[b - 1])) b--;
  return s.substr(a, b - a);
}
string toLower(string s) {  // Returns lowercase of string 
  for (int i = 0; i < (int)s.size(); i++) s[i] = (char)tolower((unsigned char)s[i]);
  return s;
}
bool endsWith(const string& s, const string& end) {   // Check whether 's' ends with 'end'
  return s.size() > end.size() && s.compare(s.size() - end.size(), end.size(), end) == 0;
}
bool hasBar(const string& s) { // Check whether string contains "|"
  return s.find('|') != string::npos;
}
bool containsText(const string& text, const string& word) {
  return toLower(text).find(toLower(word)) != string::npos;
}

// Validation functions 
bool validNustEmail(const string& email) { // Check if the email has "@" and ends with Email endings
  string m = toLower(trim(email));
  int at = 0;
  for (int i = 0; i < (int)m.size(); i++) if (m[i] == '@') at++;
  if (at != 1) return false;
  for (int i = 0; i < 2; i++) if (endsWith(m, EMAIL_ENDINGS[i])) return true;
  return false;
}
bool validDateTime(const string& s) { // Check for the format YYYY-MM-DD HH:MM
  if (s.size() != 16) return false;
  for (int i = 0; i < 16; i++) {
    if (i == 4 || i == 7) { if (s[i] != '-') return false; }
    else if (i == 10) { if (s[i] != ' ') return false; }
    else if (i == 13) { if (s[i] != ':') return false; }
    else if (!isdigit((unsigned char)s[i])) return false;
  }
  int month = atoi(s.substr(5, 2).c_str()), day = atoi(s.substr(8, 2).c_str());
  int hour = atoi(s.substr(11, 2).c_str()), minute = atoi(s.substr(14, 2).c_str());
  return month >= 1 && month <= 12 && day >= 1 && day <= 31 && hour <= 23 && minute <= 59;
}

// Help at input
string readLine(const string& prompt) { // Read the entire line and returns the input
  string line;
  cout << prompt;
  if (!getline(cin, line)) { cout << "\nInput closed. Goodbye.\n"; exit(0); }
  return trim(line);
}
int readInt(const string& prompt, int lo, int hi) { // Keeps asking until the user enter the number between the range of hi and low
  while (true) {
    string s = readLine(prompt);
    bool ok = !s.empty() && s.size() <= 9;
    for (int i = 0; i < (int)s.size(); i++) if (!isdigit((unsigned char)s[i])) ok = false;
    if (ok) { int v = atoi(s.c_str()); if (v >= lo && v <= hi) return v; }
    cout << "Please enter a number from " << lo << " to " << hi << ".\n";
  }
}

// Output control
int splitBar(const string& line, string parts[], int maxParts) { // Split the line at each | into the parts array
  int n = 0; string cur;
  for (int i = 0; i < (int)line.size(); i++) {
    if (line[i] == '|' && n < maxParts - 1) { parts[n++] = cur; cur = ""; }
    else cur += line[i];
  }
  parts[n++] = cur;
  return n;
}
void sortEventsByDate(Event events[], int count) {
  for (int i = 1; i < count; i++) {
    Event key = events[i]; int j = i - 1;
    while (j >= 0 && events[j].date > key.date) { events[j + 1] = events[j]; j--; }
    events[j + 1] = key;
  }
}
void printEvent(const Event& e) {
  cout << "[" << e.id << "] " << e.title << " | " << e.society << " | " << e.category << " | " << e.date << " | " << e.venue
       << " | " << (e.price ? "Rs. " + to_string(e.price) : string("Free")) << " | " << e.capacity - e.sold << " seats left\n";
}
