# Cyber Incident Report Tracking System (v1.0.3)

A simple console-based C++ project made for first-semester Programming Fundamentals. It simulates basic SOC incident reporting, login/registration, and admin management using structs, arrays, functions, and loops.

## Features
- Login and registration with a 3-attempt limit
- Role-based menus for s-admin/admin and user
- Simple Caesar-cipher style password encryption (shift key 3)
- Submit new incident reports with tracking IDs (starting from 10015)
- Search incident reports by tracking ID
- Admin report management: view all reports, add, delete, search, and update status (single or range)
- Admin user management: view users, add new users, and delete users (protects s-admin)

## Project Structure
- `CyberIncidentTracker.cpp` : Main source file containing structs, menus, arrays, and helper functions

## How to Compile and Run (Windows)
1. Open the project in Visual Studio or use g++ in Command Prompt.
2. Compile with g++:
   `g++ CyberIncidentTracker.cpp -o CyberIncidentTracker.exe`
3. Run:
   `CyberIncidentTracker.exe`

Note: This program uses `system("CLS")` and `system("PAUSE")`, so it is meant for Windows console environments.

## Sample Accounts (from code comments)
- Sir Osama (s-admin) : `Admin#1`
- Hashir (admin) : `admin#2`
- Alberto (user) : `Alberto@0`

## Limitations (1st Semester Scope)
- Data is stored in memory arrays (`MAX_USERS = 35`, `MAX_REPORT_SIZE = 35`) and resets when the program closes.
- Passwords and sample data are hardcoded for testing.

## Author
Syed Hashir Ali Kazmi

Powered by : SPORIMEstudio

<p align="center">
  <a href="https://github.com/syedhashiralikazmi">
    <img src="https://img.shields.io/badge/GitHub-181717?style=for-the-badge&logo=github&logoColor=white" alt="GitHub" />
  </a>
  <a href="https://www.linkedin.com/in/syed-hashir-ali-kazmi-74648840a/">
    <img src="https://img.shields.io/badge/LinkedIn-0A66C2?style=for-the-badge&logo=linkedin&logoColor=white" alt="LinkedIn" />
  </a>
</p>
