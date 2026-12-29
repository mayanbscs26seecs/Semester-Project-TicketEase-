#include <fstream>
#include <iostream>
#include <cstdlib>
#include "database.h"
#include "utils.h"

Database::Database() { eventCount = studentCount = societyCount = ticketCount = 0; }

// Each data file has one record per line, fields separated by '|'.
void Database::loadEvents() {
  ifstream in((DATA_DIR + "events.txt").c_str());
  string line, p[9];
  while (eventCount < MAX_EVENTS && getline(in, line)) {
    line = trim(line);
    if (line.empty()) continue;
    if (splitBar(line, p, 9) < 9) { cout << "Skipped a bad line in events.txt\n"; continue; }
    Event& e = events[eventCount++];
    e.id = atoi(p[0].c_str()); e.title = p[1]; e.society = p[2]; e.category = p[3]; e.date = p[4];
    e.venue = p[5]; e.price = atoi(p[6].c_str()); e.capacity = atoi(p[7].c_str()); e.sold = atoi(p[8].c_str());
  }
}
void Database::loadStudents() {
  ifstream in((DATA_DIR + "users.txt").c_str());
  string line, p[4];
  while (studentCount < MAX_STUDENTS && getline(in, line)) {
    line = trim(line);
    if (line.empty() || splitBar(line, p, 4) < 4) continue;
    Student& s = students[studentCount++];
    s.name = p[0]; s.studentId = p[1]; s.email = p[2]; s.password = p[3];
  }
}
void Database::loadSocieties() {
  ifstream in((DATA_DIR + "societies.txt").c_str());
  string line, p[3];
  while (societyCount < MAX_SOCIETIES && getline(in, line)) {
    line = trim(line);
    if (line.empty() || splitBar(line, p, 3) < 3) continue;
    Society& s = societies[societyCount++];
    s.id = atoi(p[0].c_str()); s.name = p[1]; s.password = p[2];
  }
}
void Database::loadTickets() {
  ifstream in((DATA_DIR + "tickets.txt").c_str());
  string line, p[7];
  while (ticketCount < MAX_TICKETS && getline(in, line)) {
    line = trim(line);
    if (line.empty() || splitBar(line, p, 7) < 7) continue;
    Ticket& t = tickets[ticketCount++];
    t.code = p[0]; t.eventId = atoi(p[1].c_str()); t.email = p[2]; t.name = p[3];
    t.studentId = p[4]; t.qty = atoi(p[5].c_str()); t.checkedIn = (p[6] == "1");
  }
}
bool Database::load() {
  ifstream test((DATA_DIR + "events.txt").c_str());
  if (!test) { cout << "Cannot open data/events.txt\n"; return false; }
  test.close();
  loadEvents(); loadStudents(); loadSocieties(); loadTickets();
  sortEventsByDate(events, eventCount);
  return true;
}
bool Database::saveEvents() const {
  ofstream out((DATA_DIR + "events.txt").c_str());
  if (!out) { cout << "Error: could not save events.txt\n"; return false; }
  for (int i = 0; i < eventCount; i++) {
    const Event& e = events[i];
    out << e.id << '|' << e.title << '|' << e.society << '|' << e.category << '|' << e.date << '|'
        << e.venue << '|' << e.price << '|' << e.capacity << '|' << e.sold << '\n';
  }
  return true;
}
bool Database::saveStudents() const {
  ofstream out((DATA_DIR + "users.txt").c_str());
  if (!out) { cout << "Error: could not save users.txt\n"; return false; }
  for (int i = 0; i < studentCount; i++)
    out << students[i].name << '|' << students[i].studentId << '|' << students[i].email << '|' << students[i].password << '\n';
  return true;
}
bool Database::saveTickets() const {
  ofstream out((DATA_DIR + "tickets.txt").c_str());
  if (!out) { cout << "Error: could not save tickets.txt\n"; return false; }
  for (int i = 0; i < ticketCount; i++) {
    const Ticket& t = tickets[i];
    out << t.code << '|' << t.eventId << '|' << t.email << '|' << t.name << '|' << t.studentId << '|'
        << t.qty << '|' << (t.checkedIn ? 1 : 0) << '\n';
  }
  return true;
}
Event* Database::findEvent(int id) {
  for (int i = 0; i < eventCount; i++) if (events[i].id == id) return &events[i];
  return nullptr;
}
Student* Database::findStudent(const string& email) {
  for (int i = 0; i < studentCount; i++) if (students[i].email == email) return &students[i];
  return nullptr;
}
bool Database::codeExists(const string& code) const {
  for (int i = 0; i < ticketCount; i++) if (tickets[i].code == code) return true;
  return false;
}
int Database::nextEventId() const {
  int maxId = 0;
  for (int i = 0; i < eventCount; i++) if (events[i].id > maxId) maxId = events[i].id;
  return maxId + 1;
}
bool Database::exportTicket(const Ticket& t, const Event& e, string& path) const {
  path = OUT_DIR + "ticket_" + t.code + ".txt";
  ofstream out(path.c_str());
  if (!out) return false;
  out << "==============================\n       TICKEASE E-TICKET\n==============================\n"
      << "Ticket code : " << t.code << "\nEvent       : " << e.title << "\nSociety     : " << e.society
      << "\nDate        : " << e.date << "\nVenue       : " << e.venue << "\nHolder      : " << t.name
      << " (" << t.studentId << ")\nAdmits      : " << t.qty << "\n==============================\n";
  return true;
}
