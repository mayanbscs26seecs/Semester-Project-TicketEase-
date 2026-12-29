#include <iostream>
#include <fstream>
#include "society.h"
#include "utils.h"

SocietyPortal::SocietyPortal(Database* database) { db = database; current = nullptr; }

// Recursive: adds up price x tickets sold for this society's events, one array slot per call.
int SocietyPortal::totalRevenue(int count) const {
  if (count == 0) return 0;
  const Event& e = db->events[count - 1];
  int mine = (e.society == current->name) ? e.price * e.sold : 0;
  return mine + totalRevenue(count - 1);
}
static string csvField(const string& s) {
  string r = "\"";
  for (int i = 0; i < (int)s.size(); i++) { if (s[i] == '"') r += "\"\""; else r += s[i]; }
  return r + "\"";
}
Event* SocietyPortal::chooseOwnEvent() {
  int shown = 0;
  for (int i = 0; i < db->eventCount; i++)
    if (db->events[i].society == current->name) {
      cout << "[" << db->events[i].id << "] " << db->events[i].title << " (" << db->events[i].date << ")\n"; shown++;
    }
  if (shown == 0) { cout << "Your society has no events yet.\n"; return nullptr; }
  int id = readInt("Event ID (0 to cancel): ", 0, 1000000);
  if (id == 0) return nullptr;
  Event* e = db->findEvent(id);
  if (e == nullptr || e->society != current->name) { cout << "That is not one of your events.\n"; return nullptr; }
  return e;
}
bool SocietyPortal::logIn() {
  cout << "\n--- Society login ---\n";
  if (db->societyCount == 0) { cout << "No societies found in data/societies.txt.\n"; return false; }
  for (int i = 0; i < db->societyCount; i++) cout << db->societies[i].id << ") " << db->societies[i].name << "\n";
  int id = readInt("Society number (0 to cancel): ", 0, 1000);
  if (id == 0) return false;
  for (int i = 0; i < db->societyCount; i++)
    if (db->societies[i].id == id) {
      if (db->societies[i].password == "") { cout << "No password has been set for this society yet.\n"; return false; }
      if (readLine("Password: ") == db->societies[i].password) { current = &db->societies[i]; return true; }
      cout << "Wrong password.\n"; return false;
    }
  cout << "No society with that number.\n";
  return false;
}
void SocietyPortal::createEvent() {
  cout << "\n--- Create event ---\n";
  if (db->eventCount >= MAX_EVENTS) { cout << "The event list is full.\n"; return; }
  Event e;
  e.title = readLine("Title: ");
  for (int i = 0; i < 4; i++) cout << i + 1 << " " << CATEGORIES[i] << "\n";
  e.category = CATEGORIES[readInt("Category: ", 1, 4) - 1];
  e.date = readLine("Date and time (YYYY-MM-DD HH:MM): ");
  e.venue = readLine("Venue: ");
  e.price = readInt("Ticket price in Rs. (0 = free): ", 0, 1000000);
  e.capacity = readInt("Total seats: ", 1, 100000);
  if (e.title == "" || e.venue == "") { cout << "Error: title and venue are required.\n"; return; }
  if (hasBar(e.title) || hasBar(e.venue)) { cout << "Error: the | character is not allowed.\n"; return; }
  if (!validDateTime(e.date)) { cout << "Error: use the format YYYY-MM-DD HH:MM.\n"; return; }
  e.id = db->nextEventId(); e.society = current->name; e.sold = 0;
  db->events[db->eventCount++] = e;
  sortEventsByDate(db->events, db->eventCount);
  if (db->saveEvents()) cout << "Event created with ID " << e.id << ".\n";
}
void SocietyPortal::dashboard() const {
  cout << "\n--- Dashboard: " << current->name << " ---\n";
  string path = OUT_DIR + "society_" + to_string(current->id) + ".txt";
  ofstream report(path.c_str());
  int n = 0, sold = 0, left = 0;
  for (int i = 0; i < db->eventCount; i++) {
    const Event& e = db->events[i];
    if (e.society != current->name) continue;
    string line = "[" + to_string(e.id) + "] " + e.title + " | sold " + to_string(e.sold) + "/" + to_string(e.capacity)
                + " | left " + to_string(e.capacity - e.sold) + " | revenue Rs. " + to_string(e.price * e.sold);
    cout << line << "\n"; report << line << "\n";
    n++; sold += e.sold; left += e.capacity - e.sold;
  }
  if (n == 0) cout << "No events yet.\n";
  string total = "Tickets sold: " + to_string(sold) + " | Seats remaining: " + to_string(left)
               + " | Total revenue: Rs. " + to_string(totalRevenue(db->eventCount));
  cout << total << "\n";
  if (report) { report << total << "\n"; cout << "Report saved: " << path << "\n"; }
  else cout << "Error: could not write the report file.\n";
}
void SocietyPortal::attendees() {
  Event* e = chooseOwnEvent();
  if (e == nullptr) return;
  int shown = 0;
  for (int i = 0; i < db->ticketCount; i++) {
    const Ticket& t = db->tickets[i];
    if (t.eventId != e->id) continue;
    cout << t.code << " | " << t.name << " | " << t.studentId << " | " << t.email << " | tickets: " << t.qty
         << " | " << (t.checkedIn ? "Checked in" : "Not yet") << "\n";
    shown++;
  }
  if (shown == 0) cout << "No tickets sold for this event yet.\n";
}
void SocietyPortal::checkIn() {
  string code = readLine("Ticket code: ");
  for (int i = 0; i < db->ticketCount; i++)
    if (toLower(db->tickets[i].code) == toLower(code)) {
      Ticket& t = db->tickets[i];
      Event* e = db->findEvent(t.eventId);
      if (e == nullptr || e->society != current->name) { cout << "This ticket is not for one of your events.\n"; return; }
      if (t.checkedIn) { cout << "Already checked in: " << t.name << ".\n"; return; }
      t.checkedIn = true;
      db->saveTickets();
      cout << "Checked in " << t.name << " (" << t.qty << " ticket(s)) for " << e->title << ".\n";
      return;
    }
  cout << "No ticket with that code.\n";
}
void SocietyPortal::exportCsv() {
  Event* e = chooseOwnEvent();
  if (e == nullptr) return;
  string path = OUT_DIR + "attendees_" + to_string(e->id) + ".csv";
  ofstream out(path.c_str());
  if (!out) { cout << "Error: could not write " << path << "\n"; return; }
  out << "Ticket code,Name,Student ID,Email,Tickets,Checked in\n";
  int rows = 0;
  for (int i = 0; i < db->ticketCount; i++) {
    const Ticket& t = db->tickets[i];
    if (t.eventId != e->id) continue;
    out << csvField(t.code) << ',' << csvField(t.name) << ',' << csvField(t.studentId) << ',' << csvField(t.email)
        << ',' << t.qty << ',' << (t.checkedIn ? "Yes" : "No") << '\n';
    rows++;
  }
  cout << "Saved " << rows << " attendee(s) to " << path << "\n";
}
void SocietyPortal::menu() {
  while (true) {
    cout << "\n--- Society menu: " << current->name << " ---\n1 Create event\n2 Dashboard\n3 Attendee list\n4 Check in a ticket\n5 Export attendees (CSV)\n0 Log out\n";
    int choice = readInt("Choose: ", 0, 5);
    if (choice == 0) { current = nullptr; return; }
    if (choice == 1) createEvent();
    else if (choice == 2) dashboard();
    else if (choice == 3) attendees();
    else if (choice == 4) checkIn();
    else exportCsv();
  }
}
