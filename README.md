# C++ Authentication Log Analyzer

**Author:** Abdou Demba

## Project Overview

A C++ command-line application that analyzes authentication logs to identify suspicious login activity. It tracks successful and failed login attempts, detects IP addresses with repeated failed login attempts, and generates and exports a security report to a file.

## Features

- **Log Loading:** Read authentication logs from CSV files.
- **Log Display:** View login records in an organized format.
- **Login Statistics:** Calculate successful and failed login attempts.
- **Suspicious IP Detection:** Identify IP addresses with repeated failed login attempts.
- **Report Generation:** Export analysis results to a text file.
- **Error Handling:** Handle missing files and invalid entries.

## Technologies Used

- **Language:** C++
- **Concepts:** Object-Oriented Programming and File Handling
- **Libraries:** C++ Standard Library (STL)
- **Compiler:** g++
- **Tools:** Git and GitHub

## How to Run

**Compile the program:**

```bash
g++ -Wall main.cpp AuthenticationLog.cpp LogAnalyzer.cpp -o log_analyzer.exe
```

**Run the application:**

```bash
./log_analyzer.exe
```

## What I Learned

- Building a C++ application using multiple classes.
- Reading and processing data from files.
- Analyzing authentication records.
- Identifying potentially suspicious login activity.
- Debugging and improving a program.
