# 🎟️ TickeEase — Campus Event Management System

A decoupled campus event ticketing system featuring a standard C++ backend engine integrated with a modern Streamlit Python web dashboard.

## 🏗️ System Architecture
- **Backend (C++)**: Struct definitions (`models.h`), central memory database (`database.cpp`), file persistence (`data/*.txt`), Insertion Sort for events, and recursive revenue calculation.
- **Frontend (Streamlit)**: Interactive web dashboard (`app.py`) for student registration, ticket purchasing with e-ticket export, and society management dashboards.

## 🚀 How to Run Locally

### 1. Web Frontend (Streamlit)
```bash
pip install -r requirements.txt
python -m streamlit run app.py
```

### 2. Core C++ Backend
```bash
# Windows
g++ -std=c++11 main.cpp database.cpp student.cpp society.cpp utils.cpp -o tickease.exe
.\tickease.exe

# Linux / macOS
g++ -std=c++11 main.cpp database.cpp student.cpp society.cpp utils.cpp -o tickease
./tickease
```
