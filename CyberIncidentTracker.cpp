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
void printHeader(const string&, const char& = '=', const int& = 44);
void printBar(const char& = '=', const int& = 44);
void printDataInBox(const string&, const string&);
void inputString(const string&, string&);			
string stringTruncation(string&);					// This will take title of incident and truncate it to show on screen properly so it will not create more messy output

// Menu functions
void mainMenu();
void adminMenu(string&);
void userMenu();

void loginPage();
void registerPage();

int main()
{
	mainMenu();
	return 0;
}

//	Utility Function Implementation
void printBar(const char& ch, const int& lengthOfBorder)
{
	cout << "\n\t";
	for (int i = 0; i < lengthOfBorder; i++)
	{
		cout << ch;
	}
}
void printHeader(const string& title, const char& ch, const int& lengthOfBorder)
{
	printBar(ch, lengthOfBorder);
	cout << "\n\t\t" << title;
	printBar(ch, lengthOfBorder);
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
string stringTruncation(const string& textToTruncate)
{
	if (textToTruncate.length() <= 35) { return textToTruncate;  }
	//textToTruncate.erase(35,6);
	return textToTruncate;
}

// Data Base 
const int MAX_USERS = 35;
const int MAX_REPORT_SIZE = 35;
user users[MAX_USERS] = {
			{ "0", "0","admin"},
			{ "Ali", "0001","user"},
			{ "Zeeshan Haider","0002","user"},
			{ "Sam Altman", "0003","user"}
};

incidentReport i_reportData[MAX_REPORT_SIZE] = {
	//	ID |reporterName | reportTitle |	threatCategory |  severity 
		{0,"Alberto","Unapproved Admin Login From New IP","Unauthorized Access","High"},
		{1,"Zeeshan Haider","SMS Verification Link Sent to HR","Phishing","Medium"},
		{2,"Abbas Ali Askari","Spyware Extension Found in Browser","Phishing","Medium"},
		{3,"Jensuan Huang","Third-Party Supply Chain Leak & Ransomware Extortion Claims","Ransomware","Medium"},
		{4,"Sam Altman","OpenAI Rogue AI Agent Sandbox Escape & Internal Cluster Compromise","Unauthorized Access","Critical"}
};
int totalUserCount = 4;
int totalReportCount = 5;

//	------------ Menu Functions ------------
void mainMenu()
{
	int choice = 0;

	printHeader("Cyber Incident Report System");
	cout << "\n\t1.Login"
		 << "\n\t2.Register"
		 << "\n\t3.Exit"
		 << "\n\n\tSelect any option: ";
	cin >> choice;

	switch (choice)
	{
		case 1:loginPage();break;
		case 2:break;
		case 3:break;
	}
}

// Login Function
void loginPage() {
	string inputUsername;
	string inputPassword;
	string loggeddInRole;
	int loginTryCount = 0;
	bool isAuthorized = false;

	system("CLS");

	printHeader("Login",'=', 25);
		
	inputString("\n\tUsername: ", inputUsername);
	inputString("\tPassword: ", inputPassword);

	for (int i = 0; i < totalUserCount; i++)
	{
		if ((users[i].userName == inputUsername) && (users[i].password == inputPassword))
		{
			isAuthorized = true;
			loggeddInRole = users[i].role;
			break;
		}
	}		

	if (isAuthorized)
	{
		cout << "Logged in as " << loggeddInRole;
		if (loggeddInRole == "admin") { adminMenu(loggeddInRole); }
		else if (loggeddInRole == "user") { userMenu(); }
	}
	else { printHeader("Invalid Username or password...", '-');system("PAUSE");loginPage(); }

}
void registerPage()
{

}
void adminMenu(string &loggedInRole)
{
	string greeting = "Welcome, " + loggedInRole;
	int choice = 0;
	char editChoice = '0';

	system("CLS");

	printHeader(greeting);
	printDataInBox("Report","15");

	cout << "\n1.View All Reports"
		 << "\n2.User Managmenr"
		 << "\n3.logout"
		 <<"\n\nSelect any option: ";
	cin >> choice;
	incidentReport ir;
	switch (choice)
	{
		// Case 1: ListView of Incident Report and Edit Report Functionality
		case 1:
			ir.displayReport();

			printBar();
			cout << "\n\tSelect any option \n\t[U]-Update Status  [D]-Delete Report  [S]-Search Report\n\tEnter your choice (e.g: D,U,S): ";
			cin >> editChoice;

			switch (toupper(editChoice))
			{
			case 'U':cout << "Delete";break;
			case 'D':cout << "Delete";break;
			case 'S':cout << "Search";break;
			}
			break;
		case 2:break;
		case 3:break;
	}
}
void userMenu() { cout << " \n hi admin lalal \n"; }

void incidentReport::displayReport()
{
	system("CLS");
	
	printHeader("Incident Report List");
	cout << "\n\tID\tReporte Name\tIncident Title\tThreat Category\tSeverity";
	

	for (int i = 0; i < totalReportCount; i++)
	{
		cout << "\n\t" << i_reportData[i].trackingID
			 << "   " << i_reportData[i].reporterName
			 << "\t\t" << i_reportData[i].incidentTitle
			 << "\t\t" << i_reportData[i].threatCategory
			 << "\t\t" << i_reportData[i].severity<<endl;
	}
}