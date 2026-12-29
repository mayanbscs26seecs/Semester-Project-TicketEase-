#pragma once
#include "database.h"
// Everything a society team can do. Holds a pointer to the shared Database and to the logged-in society.
class SocietyPortal {
 private:
  Database* db;
  Society* current;
  Event* chooseOwnEvent();
  int totalRevenue(int count) const;   // recursive
  void createEvent();
  void dashboard() const;
  void attendees();
  void checkIn();
  void exportCsv();
 public:
  SocietyPortal(Database* database);
  bool logIn();                        // numbered list + password
  void menu();
};
