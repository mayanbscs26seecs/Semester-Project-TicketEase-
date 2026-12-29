// TickeEase (C++ only): console program, classes + structs, data kept in text files.
#include <iostream>
#include <ctime>
#include <cstdlib>
#include "database.h"
#include "student.h"
#include "society.h"
#include "utils.h"

int main() {
  srand((unsigned)time(0));
  Database db;
  if (!db.load()) { cout << "Run the program from the tickease folder (the one that contains data/).\n"; return 1; }
  StudentPortal students(&db);
  SocietyPortal societies(&db);
  cout << "=== TickeEase ===\n";
  while (true) {
    cout << "\n--- Main menu ---\n1 Browse events\n2 Student login\n3 Student signup\n4 Society login\n0 Exit\n";
    int choice = readInt("Choose: ", 0, 4);
    switch (choice) {
      case 0: cout << "Goodbye.\n"; return 0;
      case 1: students.browseEvents(); break;
      case 2: if (students.logIn()) students.menu(); break;
      case 3: students.signUp(); break;
      case 4: if (societies.logIn()) societies.menu(); break;
    }
  }
}
