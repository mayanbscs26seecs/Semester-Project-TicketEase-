// The data engine: Responsible for managing all data files.

#pragma once
// The Database class owns all data (fixed-size arrays) and all file handling.
#include "models.h"
class Database {
  private:
  void loadEvents();
  void loadStudents();
  void loadSocieties();
  void loadTickets();
  public:
  
  // Contains fixed sized arrays. Counting maximum number of events.
  Event events[MAX_EVENTS];         
  Student students[MAX_STUDENTS];   
  Society societies[MAX_SOCIETIES]; 
  Ticket tickets[MAX_TICKETS];

  int eventCount;
  int studentCount;
  int societyCount;
  int ticketCount;
  
  Database(); // Constructor
  
  bool load();                      // reads every file in data/
  bool saveEvents() const;
  bool saveStudents() const;
  bool saveTickets() const;
  Event* findEvent(int id);         // pointer to the event, or nullptr
  Student* findStudent(const string& email);
  bool codeExists(const string& code) const;
  int nextEventId() const;
  bool exportTicket(const Ticket& t, const Event& e, string& path) const;  // writes a text e-ticket
};
