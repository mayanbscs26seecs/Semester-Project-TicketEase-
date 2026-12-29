// The foundation: Defines fix size limits , defines PATH CONSTANTS for files,  
// Here we defines 4 Primary data structures.
// 1. Event 2. Student 3. Society 4. Ticket

#pragma once // Tells the compiler to include this file only once, if more than one file contains "models.h", then compiler will complain about duplicate definitions.
// Constants and structs used by the whole program. Change limits and email endings here.
#include <string>
using namespace std;
const int MAX_EVENTS = 200, MAX_STUDENTS = 500, MAX_SOCIETIES = 60, MAX_TICKETS = 2000; // Pre setting the array sizes.
const string DATA_DIR = "data/", OUT_DIR = "output/", TICKET_PREFIX = "TE-2026-"; // Pre defining the directories as string
const string EMAIL_ENDINGS[2] = {"@student.nust.edu.pk", "@seecs.edu.pk"};
const string CATEGORIES[4] = {"Tech", "Music", "Sports", "Seminar"}; 

struct Event   { int id; string title, society, category, date, venue; int price, capacity, sold; };
struct Student { string name, studentId, email, password; };
struct Society { int id; string name, password; };
struct Ticket  { string code; int eventId, qty; string email, name, studentId; bool checkedIn; };
