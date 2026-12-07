#include <iostream>
#include <string>
using namespace std;

struct Incident {
	int id;
	string reporterName;
	string title;
	string category; 
	string severity; // Low, Medium, High, Critical
	string status;   // Open, Investigating, Resolved
	string description;
};

void userMenu();
void adminMenu();
string registerAccount(bool);
string login();
void submitIncidentReport();

int main()
{
	int choice = 0;
	cout << "\n\t====================================="
		 << "\n\t    Cyber Incident Report Tracker    "
		 << "\n\t====================================="
		 << "\n\t1. User "
		 << "\n\t2. Admin "
		 << "\n\t3. Exit "
		 <<"\n\n\tSelect your choice (1-3): ";
	cin >> choice;

	switch (choice){
		case 1:userMenu();break;
		case 2:break;
		case 3:break;
	}

	return 0;
}
//string registerAccount(bool isUser) {
//	string userName;
//	string password;
//	if (isUser)
//	{
//		cout << "\n\t====================================="
//			 << "\n\t Register Account                    "
//			 << "\n\t====================================="
//			 << "\n\tUser name: ";
//		cin >> userName;
//		cout << "\tPassword: ";
//		cin >> password;
//		userMenu(true);
//	}
//	return "a";
//}

// User Menu
// This menu will handle user abilities aur abi ya sirf ui ha (CLI)
void userMenu()
{
		int choice = 0;
		cout << "\n\t====================================="
			<< "\n\t          User Dashboard			  "
			<< "\n\t====================================="
			<< "\n\t1. Submit cyber incident "
			<< "\n\t2. View My report  "
			<< "\n\t3. Update profile "
			<< "\n\t4. Exit "
			<< "\n\n\tSelect your choice (1-3): ";
		cin >> choice;
		switch (choice) {
		case 1: submitIncidentReport();break;
		case 3:break;
		}	
}
// Admin Menu
// These arre just menu --- I know its look too bad because in my opinion the ui work should be in different file --
void adminMenu()
{

}
void submitIncidentReport()
{

	Incident newIncident;
	cout << "Reporter Name: ";
	getline(cin, newIncident.reporterName);
}
