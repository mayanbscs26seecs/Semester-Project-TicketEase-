#include <iostream>
#include <cstdlib>
#include "student.h"
#include "utils.h"

StudentPortal::StudentPortal(Database* database) { db = database; current = nullptr; }

string StudentPortal::newTicketCode() const {
  string code;
  do { code = TICKET_PREFIX + to_string(1000 + rand() % 9000); } while (db->codeExists(code));
  return code;
}
void StudentPortal::signUp() {
  cout << "\n--- Student signup ---\n";
  if (db->studentCount >= MAX_STUDENTS) { cout << "Sorry, no more accounts can be created.\n"; return; }
  Student s;
  s.name = readLine("Full name: ");
  s.studentId = readLine("Student ID: ");
  s.email = toLower(readLine("NUST student email: "));
  s.password = readLine("Password (at least 6 characters): ");
  if (s.name == "" || s.studentId == "") { cout << "Error: name and student ID are required.\n"; return; }
  if (hasBar(s.name) || hasBar(s.studentId) || hasBar(s.email) || hasBar(s.password)) { cout << "Error: the | character is not allowed.\n"; return; }
  if (!validNustEmail(s.email)) { cout << "Error: use your NUST student email.\n"; return; }
  if (s.password.size() < 6) { cout << "Error: password is too short.\n"; return; }
  if (db->findStudent(s.email) != nullptr) { cout << "Error: an account with this email already exists.\n"; return; }
  db->students[db->studentCount++] = s;
  if (db->saveStudents()) cout << "Account created. You can log in now.\n";
}
bool StudentPortal::logIn() {
  cout << "\n--- Student login ---\n";
  string email = toLower(readLine("Email: ")), password = readLine("Password: ");
  Student* s = db->findStudent(email);
  if (s != nullptr && s->password == password) { current = s; return true; }
  cout << "Wrong email or password.\n";
  return false;
}
void StudentPortal::browseEvents() const {
  while (true) {
    cout << "\n--- Browse events ---\n1 All events\n2 Filter by category\n3 Search by event or society\n0 Back\n";
    int choice = readInt("Choose: ", 0, 3);
    if (choice == 0) return;
    string category = "", word = "";
    if (choice == 2) {
      for (int i = 0; i < 4; i++) cout << i + 1 << " " << CATEGORIES[i] << "\n";
      category = CATEGORIES[readInt("Category: ", 1, 4) - 1];
    }
    if (choice == 3) word = readLine("Search for: ");
    int shown = 0;
    for (int i = 0; i < db->eventCount; i++) {
      const Event& e = db->events[i];
      if (category != "" && e.category != category) continue;
      if (word != "" && !containsText(e.title, word) && !containsText(e.society, word)) continue;
      printEvent(e); shown++;
    }
    if (shown == 0) cout << "No events match.\n";
  }
}
void StudentPortal::bookTicket() {
  cout << "\n--- Book tickets ---\n";
  for (int i = 0; i < db->eventCount; i++) printEvent(db->events[i]);
  int id = readInt("Event ID to book (0 to cancel): ", 0, 1000000);
  if (id == 0) return;
  Event* e = db->findEvent(id);
  if (e == nullptr) { cout << "No event with that ID.\n"; return; }
  int left = e->capacity - e->sold;
  if (left < 1) { cout << "Sorry, this event is sold out.\n"; return; }
  int qty = readInt("How many tickets (1-10)? ", 1, 10);
  if (qty > left) { cout << "Only " << left << " seats are left.\n"; return; }
  if (db->ticketCount >= MAX_TICKETS) { cout << "Sorry, the ticket list is full.\n"; return; }
  Ticket& t = db->tickets[db->ticketCount];
  t.code = newTicketCode(); t.eventId = id; t.qty = qty; t.email = current->email;
  t.name = current->name; t.studentId = current->studentId; t.checkedIn = false;
  db->ticketCount++;
  e->sold += qty;
  db->saveTickets(); db->saveEvents();
  string path;
  if (db->exportTicket(t, *e, path)) cout << "Booked! Ticket code " << t.code << ". E-ticket file: " << path << "\n";
  else cout << "Booked! Ticket code " << t.code << ", but the e-ticket file could not be written.\n";
}
void StudentPortal::myTickets() const {
  cout << "\n--- My tickets ---\n";
  int list[MAX_TICKETS], n = 0;                       // positions of this student's tickets
  for (int i = 0; i < db->ticketCount; i++)
    if (db->tickets[i].email == current->email) list[n++] = i;
  if (n == 0) { cout << "You have no tickets yet.\n"; return; }
  for (int k = 0; k < n; k++) {
    const Ticket& t = db->tickets[list[k]];
    Event* e = db->findEvent(t.eventId);
    cout << k + 1 << ") " << t.code << " | " << (e ? e->title : string("(event removed)")) << " | tickets: " << t.qty << "\n";
  }
  int pick = readInt("Number to re-create its e-ticket file (0 to go back): ", 0, n);
  if (pick == 0) return;
  const Ticket& t = db->tickets[list[pick - 1]];
  Event* e = db->findEvent(t.eventId);
  if (e == nullptr) { cout << "That event no longer exists.\n"; return; }
  string path;
  if (db->exportTicket(t, *e, path)) cout << "E-ticket file: " << path << "\n";
  else cout << "Error: could not write the e-ticket file.\n";
}
void StudentPortal::menu() {
  while (true) {
    cout << "\n--- Student menu: " << current->name << " ---\n1 Browse events\n2 Book tickets\n3 My tickets\n0 Log out\n";
    int choice = readInt("Choose: ", 0, 3);
    if (choice == 0) { current = nullptr; return; }
    if (choice == 1) browseEvents();
    else if (choice == 2) bookTicket();
    else myTickets();
  }
}
