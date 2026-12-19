/********************************************************************************
*	Cyber Incident Report Tracking System (v1.0.3)
*	Console based SOC incident reporting and tracking
*
*	@Syed Hashir Ali Kazmi
*	Github: https://github.com/syedhashiralikazmi
*	Linkedin: https://www.linkedin.com/in/syed-hashir-ali-kazmi-74648840a/
********************************************************************************/

#include <iostream>
#include <string>
using namespace std;

struct incidentReport {
	int trackingID;
	string reporterName;
	string incidentTitle;
	string threatCategory;
	string severity;		// Low,Medium,High,Critical

	void inputReport();
	void displayReport();
};

struct user {
	string userName;
	string password;
	string role;		// admin or user
};

// Utility Function (Prototype/Declaration)
void printHeader(const string&);
void printBar(const char& = '=', const int& = 44);
void printDataInBox(const string&, const string&);
void inputString(const string&, string&);

// Menu functions
void mainMenu();
void adminMenu(string&);
void userMenu();

void loginPage(const user[], int&);
void registerPage();

int main()
{
	mainMenu();
	return 0;
}

//	Utility Function
void printBar(const char& ch, const int& lengthOfBorder)
{
	cout << endl;
	for (int i = 0; i < lengthOfBorder; i++)
	{
		cout << ch;
	}
}
void printHeader(const string& title)
{
	printBar();
	cout << "\n\t" << title;
	printBar();
}
void printDataInBox(const string& heading,const string& value)
{
	cout << "\n+-----------+"
		 << "\n|"<<heading<<"  | "
		 << "\n|"<< value <<"  |"
		 << "\n+-----------+";
}
void inputString(const string& outputText, string& inputText)
{
	cout << outputText;
	getline(cin >> ws, inputText);
}

//	------------ Menu Functions ------------
void mainMenu()
{
	const int MAX_USERS = 16;
	const int MAX_REPORT_SIZE= 35;
	user users[MAX_USERS] = {
				{ "admin@123", "admin123#","admin"},
				{ "Ali", "0001","user"},
				{ "Zeeshan Haider","0002","user"},
				{ "Ahmed Raza", "0002","user"}
	};

	incidentReport i_reportData[MAX_REPORT_SIZE] = {
	//	ID |reporterName | reportTitle |	threatCategory |  severity 
		{0,"Alberto","Unapproved Admin Login From New IP","Unauthorized Access","High"},
		{1,"Zeeshan Haider","SMS Verification Link Sent to HR","Phishing","Medium"},
		{2,"Abbas Ali Askari","Spyware Extension Found in Browser","Phishing","Medium"},
		{3,"Jensuan Huang","Third-Party Supply Chain Leak & Ransomware Extortion Claims","Ransomware","Medium"},
		{4,"Sam Altman","OpenAI Rogue AI Agent Sandbox Escape & Internal Cluster Compromise","Unauthorized Access","Critical"}
	};
	int userCount = 4;
	int choice = 0;

	printHeader("Cyber Incident Report System");
	cout << "\n1.Login"
		<< "\n2.Register"
		<< "\n\nSelect any option: ";
	cin >> choice;

	switch (choice)
	{
	case 1:loginPage(users, userCount);break;
	case 2:break;
	case 3:break;
	}
}
// Login Function
void loginPage(const user userData[], int& userCount) {

	string inputUsername;
	string inputPassword;
	string loggeddInRole;
	bool isAuthorized = false;

	printHeader("Login");
	inputString("\nUsername: ", inputUsername);
	inputString("Password: ", inputPassword);

	for (int i = 0; i < userCount; i++)
	{
		if ((userData[i].userName == inputUsername) && (userData[i].password == inputPassword))
		{
			isAuthorized = true;
			loggeddInRole = userData[i].role;
			break;
		}
	}
	if (isAuthorized)
	{
		cout << "Logged in as " << loggeddInRole;
		if (loggeddInRole == "admin") { adminMenu(loggeddInRole); }
		else if (loggeddInRole == "user") { userMenu(); }
	}
	else { cout << "Not Found"; }

}
void registerUser()
{

}
void adminMenu(string &loggedInRole)
{
	string greeting = "Welcome, " + loggedInRole;
	int choice = 0;

	system("CLS");

	printHeader(greeting);
	printDataInBox("Report","15");

	cout << "\n1.View All Reports"
		<< "\n2.User Managmenr"
		<< "\n3.logout"
		<<"\n\nSelect any option: ";
	cin >> choice;

	switch (choice)
	{
		case 1:
			cout << "\n[U]-Update Status  [D]-Delete Report  [S]-Search Report";
			break;
		case 2:break;
		case 3:break;
	}
}
void userMenu() { cout << " \n hi admin lalal \n"; }

void incidentReport::displayReport()
{
	for (int i = 0; i < reportCount; i++)
	{

	}
}
