//#include <iostream>
//#include <limits>
//#include <string>
//
//using namespace std;
//
//const int MAX_INCIDENTS = 100;
//
//struct Incident {
//    int id;
//    string reporterName;
//    string title;
//    string category;
//    string severity; // Low, Medium, High, Critical
//    string status;   // Open, Investigating, Resolved
//    string description;
//};
//
//int readIntInRange(const string& prompt, int minVal, int maxVal) {
//    int num;
//    while (true) {
//        cout << prompt;
//        if (cin >> num && num >= minVal && num <= maxVal) {
//            cin.ignore(numeric_limits<streamsize>::max(), '\n');
//            return num;
//        }
//        cout << "Ghalat input! " << minVal << " se " << maxVal << " ke darmiyan number likhein.\n";
//        cin.clear();
//        cin.ignore(numeric_limits<streamsize>::max(), '\n');
//    }
//}
//
//string readNonEmptyLine(const string& prompt) {
//    string text;
//    while (true) {
//        cout << prompt;
//        getline(cin, text);
//        if (!text.empty()) {
//            return text;
//        }
//        cout << "Yeh hissa khali nahi chora ja sakta.\n";
//    }
//}
//
//string chooseSeverity() {
//    cout << "Severity chunein:\n"
//        << "1. Low\n"
//        << "2. Medium\n"
//        << "3. High\n"
//        << "4. Critical\n";
//    int choice = readIntInRange("Number likhein (1-4): ", 1, 4);
//
//    if (choice == 1) return "Low";
//    if (choice == 2) return "Medium";
//    if (choice == 3) return "High";
//    return "Critical";
//}
//
//string chooseStatus() {
//    cout << "Status chunein:\n"
//        << "1. Open\n"
//        << "2. Investigating\n"
//        << "3. Resolved\n";
//    int choice = readIntInRange("Number likhein (1-3): ", 1, 3);
//
//    if (choice == 1) return "Open";
//    if (choice == 2) return "Investigating";
//    return "Resolved";
//}
//
//void displayIncident(const Incident& inc) {
//    cout << "----------------------------------------\n"
//        << "ID          : #" << inc.id << "\n"
//        << "Reported By : " << inc.reporterName << "\n"
//        << "Title       : " << inc.title << "\n"
//        << "Category    : " << inc.category << "\n"
//        << "Severity    : " << inc.severity << "\n"
//        << "Status      : " << inc.status << "\n"
//        << "Description : " << inc.description << "\n";
//}
//
//// ---------------- USER SIDE FUNCTIONS ----------------
//void reportIncident(Incident incidents[], int& count, int& nextId) {
//    if (count >= MAX_INCIDENTS) {
//        cout << "\nArray full ho gayi hai! Naya incident add nahi ho sakta.\n";
//        return;
//    }
//
//    Incident newInc;
//    newInc.id = nextId++;
//    newInc.reporterName = readNonEmptyLine("Aapka Naam: ");
//    newInc.title = readNonEmptyLine("Incident Title (e.g., Phishing Email): ");
//    newInc.category = readNonEmptyLine("Category (e.g., Phishing, Malware, Leak): ");
//    newInc.severity = chooseSeverity();
//    newInc.status = "Open";
//    newInc.description = readNonEmptyLine("Tafseel (Description): ");
//
//    incidents[count] = newInc;
//    count++;
//
//    cout << "\nIncident darj ho gaya! Aapka ID hai: #" << newInc.id << "\n";
//}
//
//void checkIncidentById(const Incident incidents[], int count) {
//    if (count == 0) {
//        cout << "\nAbhi koi incident record nahi hai.\n";
//        return;
//    }
//
//    int targetId = readIntInRange("Apna Incident ID likhein: ", 1, 100000);
//    for (int i = 0; i < count; i++) {
//        if (incidents[i].id == targetId) {
//            displayIncident(incidents[i]);
//            return;
//        }
//    }
//    cout << "\nID #" << targetId << " ka koi record nahi mila.\n";
//}
//
//void userSide(Incident incidents[], int& count, int& nextId) {
//    while (true) {
//        cout << "\n--- USER MENU ---\n"
//            << "1. Report Cyber Incident\n"
//            << "2. Check Incident Status by ID\n"
//            << "3. Back to Main Menu\n";
//
//        int choice = readIntInRange("Option chunein (1-3): ", 1, 3);
//        if (choice == 1) {
//            reportIncident(incidents, count, nextId);
//        }
//        else if (choice == 2) {
//            checkIncidentById(incidents, count);
//        }
//        else {
//            break;
//        }
//    }
//}
//
//// ---------------- ADMIN SIDE FUNCTIONS ----------------
//bool adminLogin() {
//    string user, pass;
//    cout << "\n--- ADMIN LOGIN ---\n";
//    user = readNonEmptyLine("Username: ");
//    pass = readNonEmptyLine("Password: ");
//
//    if (user == "admin" && pass == "1234") {
//        cout << "Login kamyab!\n";
//        return true;
//    }
//    cout << "Ghalat username ya password!\n";
//    return false;
//}
//
//void viewAllIncidents(const Incident incidents[], int count) {
//    if (count == 0) {
//        cout << "\nKoi incident record mojood nahi hai.\n";
//        return;
//    }
//
//    for (int i = 0; i < count; i++) {
//        displayIncident(incidents[i]);
//    }
//    cout << "----------------------------------------\n";
//}
//
//void updateIncidentStatus(Incident incidents[], int count) {
//    if (count == 0) {
//        cout << "\nUpdate karne ke liye koi incident nahi hai.\n";
//        return;
//    }
//
//    int targetId = readIntInRange("Kis Incident ID ka status update karna hai? ", 1, 100000);
//    for (int i = 0; i < count; i++) {
//        if (incidents[i].id == targetId) {
//            cout << "Maujooda Status: " << incidents[i].status << "\n";
//            incidents[i].status = chooseStatus();
//            cout << "\nIncident #" << incidents[i].id << " ka status ab '" << incidents[i].status << "' hai.\n";
//            return;
//        }
//    }
//    cout << "\nIncident #" << targetId << " nahi mila.\n";
//}
//
//void deleteIncident(Incident incidents[], int& count) {
//    if (count == 0) {
//        cout << "\nDelete karne ke liye koi incident nahi hai.\n";
//        return;
//    }
//
//    int targetId = readIntInRange("Kis Incident ID ko delete karna hai? ", 1, 100000);
//    for (int i = 0; i < count; i++) {
//        if (incidents[i].id == targetId) {
//            // Baqi elements ko aik step peeche shift karna
//            for (int j = i; j < count - 1; j++) {
//                incidents[j] = incidents[j + 1];
//            }
//            count--;
//            cout << "\nIncident #" << targetId << " delete kar diya gaya.\n";
//            return;
//        }
//    }
//    cout << "\nIncident #" << targetId << " nahi mila.\n";
//}
//
//void adminSide(Incident incidents[], int& count) {
//    while (true) {
//        cout << "\n--- ADMIN MENU ---\n"
//            << "1. View All Incidents\n"
//            << "2. Update Incident Status\n"
//            << "3. Delete Incident\n"
//            << "4. Logout to Main Menu\n";
//
//        int choice = readIntInRange("Option chunein (1-4): ", 1, 4);
//        if (choice == 1) {
//            viewAllIncidents(incidents, count);
//        }
//        else if (choice == 2) {
//            updateIncidentStatus(incidents, count);
//        }
//        else if (choice == 3) {
//            deleteIncident(incidents, count);
//        }
//        else {
//            break;
//        }
//    }
//}
//
//int main() {
//    Incident incidents[MAX_INCIDENTS];
//    int count = 0;
//    int nextId = 101;
//
//    while (true) {
//        cout << "\n============================================\n"
//            << " Cyber Incident Reporting & Tracking System\n"
//            << "============================================\n"
//            << "1. User Side\n"
//            << "2. Admin Side\n"
//            << "3. Exit\n";
//
//        int choice = readIntInRange("Apna role chunein (1-3): ", 1, 3);
//        if (choice == 1) {
//            userSide(incidents, count, nextId);
//        }
//        else if (choice == 2) {
//            if (adminLogin()) {
//                adminSide(incidents, count);
//            }
//        }
//        else {
//            cout << "Program band ho raha hai.\n";
//            break;
//        }
//    }
//
//    return 0;
//}