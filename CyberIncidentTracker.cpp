/********************************************************************************
*	Cyber Incident Report Tracking System (v1.0.3)
*	Console based SOC incident reporting and tracking
*
*	@Syed Hashir Ali Kazmi
*	Github: https://github.com/syedhashiralikazmi
*	Linkedin: https://www.linkedin.com/in/syed-hashir-ali-kazmi-74648840a/
********************************************************************************/
#include <iostream>
#include<iomanip>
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
	int userID;
	string userName;
	string password;
	string role;		// admin or user

	void displayUserList();
	void inputNewUserData();
};

// Utility Function (Prototype/Declaration)
void printHeader(const string&,const int& = 44, const char& = '=');
void printBar(const int& = 44, const char& = '=');
void printDataInBox(const string&, const string&);
void inputString(const string&, string&);
void stringTruncation(const incidentReport[], const int&);					// This will take title of incident and truncate it to show on screen properly so it will not create more messy output

// DBMF Declaration 
void deleteDataFromArray(bool, int);

// Menu functions
void mainMenu();
void adminMenu(const string&);
void userMenu();

void loginPage();
void registerPage();
void displayAllReport();

// Data Base 
const int MAX_USERS = 35;
const int MAX_REPORT_SIZE = 35;
user users[MAX_USERS] = {
			{ 0,"0", "0","admin"},
			{ 1,"Ali", "0001","user"},
			{ 2,"Zeeshan Haider","0002","user"},
			{ 3,"Sam Altman", "0003","user"}
};

incidentReport i_reportData[MAX_REPORT_SIZE] = {
	//	ID |reporterName | reportTitle |	threatCategory |  severity 
		{10010,"Alberto","Unapproved Admin Login From New IP","Unauthorized Access","High"},
		{10011,"Zeeshan Haider","SMS Verification Link Sent to HR","Phishing","Medium"},
		{10012,"Abbas Ali Askari","Spyware Extension Found in Browser","Phishing","Medium"},
		{10013,"Jensuan Huang","Third-Party Supply Chain Leak & Ransomware Extortion Claims","Ransomware","Medium"},
		{10014,"Sam Altman","OpenAI Rogue AI Agent Sandbox Escape & Internal Cluster Compromise","Unauthorized Access","Critical"}
};
int totalUserCount = 4;
int totalReportCount = 5;

int main()
{
	//mainMenu();
	adminMenu("admin");
	return 0;
}

//	Utility Function Implementation
void printBar(const int& lengthOfBorder, const char& ch)
{
	cout << "\n\t";
	for (int i = 0; i < lengthOfBorder; i++)
	{
		cout << ch;
	}
}
void printHeader(const string& title, const int& lengthOfBorder, const char& ch)
{
	printBar(lengthOfBorder, ch);
	cout << "\n\t\t" << title;
	printBar(lengthOfBorder, ch);
}
void printDataInBox(const string& heading, const string& value)
{
	cout << "\n+-----------+"
		<< "\n|" << heading << "  | "
		<< "\n|" << value << "  |"
		<< "\n+-----------+";
}
void inputString(const string& outputText, string& inputText)
{
	cout << outputText;
	getline(cin >> ws, inputText);
}
void stringTruncation(const incidentReport reports[], const int& indexNumber)
{
	if (reports[indexNumber].incidentTitle.length() >= 25)
	{
		i_reportData[indexNumber].incidentTitle.erase(25) += "...";
	}
}

// --------- Login/Registration Function ------
void loginPage() {
	string inputUsername;
	string inputPassword;
	string loggeddInRole;
	int loginTryCount = 0;
	bool isAuthorized = false;

	system("CLS");

	printHeader("Login",25, '=');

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

void adminMenu(const string& loggedInRole)
{
	string greeting = "Welcome, " + loggedInRole;
	int choice = 0;
	int selectUserID = 0;
	int userEditChoice = 0;
	char editChoice = '0';

	while (true) {
		system("CLS");
		printHeader(greeting);
		//printDataInBox("Report","15");
		cout << "\n1.View All Reports"
			<< "\n2.User Managment"
			<< "\n3.logout"
			<< "\n\nSelect any option: ";
		cin >> choice;

		switch (choice)
		{
			// Case 1: ListView of Incident Report and Edit Report Functionality
		case 1:
			while(true){
				system("CLS");

				printHeader("\t\t\t\tIncident Report List",108,'=');
				displayAllReport();
				cout << "\n\t\t\t[U] Update Status  [D] Delete Report  [S] Search Report  [E] Back to Menu";
				printBar(108);

				// Taking choice from user(admin) to perform edit task like D,S,U,E
				cout << "\n\tSelect any option:";
				cin >> editChoice;
		
				switch (toupper(editChoice))
				{
					case 'U':
						cout << "Delete";break;
					case 'D':
						cout << "\tEnter any User-ID to Delete: ";
						cin >> selectUserID;
						deleteDataFromArray(false, 3);
						break;
					case 'S':cout << "Search";break;
					case 'E':adminMenu("admin");break;
					default:
						cout << "\t\tInvalid choice, Kindly select available options (D,U,S,E)\n\t";
						system("PAUSE");
						break;
				}
			}
			break;
		case 2:
			for (int i = 0; i < totalUserCount; i++)
			{
				users[i].displayUserList();
			}
			cout << "\n\tEnter any user id to edit: ";
			cin >> selectUserID;

			cout << "\nSelected User ID: " << selectUserID << " User Name: " << users[selectUserID].userName;
			cout << "\n1.Delete User"
				<< "\n2.Change Password";
			cin >> userEditChoice;

			switch (userEditChoice)
			{
			case 1:deleteDataFromArray(true, selectUserID);break;
			case 2:break;
			case 3:break;
			}
			break;
		case 3:loginPage();break;
		}
	}
}
void userMenu() { cout << " \n hi admin lalal \n"; }

void user::displayUserList()
{
	cout << "\n" << userName
		<< "\t" << password
		<< "\t" << role;
}

void incidentReport::displayReport()
{
	cout << "\t| " << left << setw(2) <<1
		<< " | " << setw(18) << reporterName
		<< " | " << setw(28) << incidentTitle
		<< " | " << setw(19) << threatCategory
		<< " | " << setw(8) << severity
		<< " | " << setw(14) <<trackingID << " |\n";
	cout << "\t+----+--------------------+------------------------------+---------------------+----------+----------------+\n";
} 
void displayAllReport() {
	cout << "\n\t+----+--------------------+------------------------------+---------------------+----------+----------------+\n";
	cout << "\t| " << left << setw(2) << "ID" << " | " << setw(18) << "Reporter Name" << " | " << setw(28) << "Incident Title" << " | " << setw(19) << "Threat Category" << " | " << setw(8) << "Severity" << " | " << setw(14) << "Tracking ID" << " |\n";
	cout << "\t+----+--------------------+------------------------------+---------------------+----------+----------------+\n";
	for (int i = 0; i < totalReportCount; i++)
	{
		stringTruncation(i_reportData, i);
		cout << "\t| " << left << setw(2) << i + 1
			<< " | " << setw(18) << i_reportData[i].reporterName
			<< " | " << setw(28) << i_reportData[i].incidentTitle
			<< " | " << setw(19) << i_reportData[i].threatCategory
			<< " | " << setw(8) << i_reportData[i].severity
			<< " | " << setw(14) << i_reportData[i].trackingID << " |\n";
	}
	cout << "\t+----+--------------------+------------------------------+---------------------+----------+----------------+\n";
}


// DBMF - Data Base(Arrays) Managment Functions
void deleteDataFromArray(bool isRepoterProfile, int indexNumber)
{
	if (isRepoterProfile)
	{
		// Removing Index(replacing data with null values)
		users[indexNumber - 1].password = "";
		users[indexNumber - 1].role = "";
		users[indexNumber - 1].userName = "";
		// Shifting next-index data to upper index ( which we remove)
		users[indexNumber - 1].password = users[indexNumber + 1].password;
		users[indexNumber - 1].role = users[indexNumber + 1].role;
		users[indexNumber - 1].userName = users[indexNumber + 1].userName;
		totalUserCount--;
	}
	else {
		// Removing Index (replacing data with null values)
		i_reportData[indexNumber - 1].trackingID = -1;
		i_reportData[indexNumber - 1].reporterName = "";
		i_reportData[indexNumber - 1].incidentTitle = "";
		i_reportData[indexNumber - 1].threatCategory = "";
		i_reportData[indexNumber - 1].severity = "";

		// Shifting next-index data to upper index ( which we remove)
		for (int i = indexNumber - 1; i < totalReportCount; i++) {
			i_reportData[i].trackingID = i_reportData[i + 1].trackingID;
			i_reportData[i].reporterName = i_reportData[i + 1].reporterName;
			i_reportData[i].incidentTitle = i_reportData[i + 1].incidentTitle;
			i_reportData[i].threatCategory = i_reportData[i + 1].threatCategory;
			i_reportData[i].severity = i_reportData[i + 1].severity;
		}
		totalReportCount--;
	}

}
