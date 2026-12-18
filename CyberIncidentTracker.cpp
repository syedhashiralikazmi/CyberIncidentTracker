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
	string severity;
	string detailedDescription;
};

struct user {
	string userName;
	string password;
	string role;		// admin or user
};

// Utility Function Prototype/Declaration
void printHeader(const string&);
void printBar(const char& = '=', const int& = 44);
void inputString(const string&, string&);

// Menu functions
void mainMenu();
void adminMenu();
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
void inputString(const string& outputText, string& inputText)
{
	cout << outputText;
	getline(cin >> ws, inputText);
}

//	------------ Menu Functions ------------
void mainMenu()
{
	const int MAX_USERS = 16;
	user users[MAX_USERS] = {
				{ "admin@123", "admin123#","admin"},
				{ "Ali", "0001","user"},
				{ "Zeeshan Haider","0002","user"},
				{ "Ahmed Raza", "0002","user"}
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
		if (loggeddInRole == "admin") { adminMenu(); }
		else if (loggeddInRole == "user") { userMenu(); }
	}
	else { cout << "Not Found"; }

}
void registerUser()
{

}
void adminMenu()
{
	printHeader("Wellcome ");
	cout << "\n1.View All Reports"
		<< "\n2.User Managmenr"
		<< "\n3."
}
void userMenu() { cout << " \n hi admin lalal \n"; }