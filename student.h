#pragma once
#include "database.h"
// Everything a student can do. Holds a pointer to the shared Database and to the logged-in student.
// Managing all the student actions. 

class StudentPortal {
 private:
  Database* db;
  Student* current;
  string newTicketCode() const;
 public:
  StudentPortal(Database* database);
  void signUp();
  bool logIn();                  // true if login worked
  void browseEvents() const;
  void bookTicket();
  void myTickets() const;
  void menu();                   // student menu after login
};
