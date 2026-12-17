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
	string userNames;
	string passwords;
	string role;		// admin or user
	void loginPage(user []);
};

// Utility Function Prototype/Declaration
void printHeader(string);
void printBar(char = '=',int = 44);

void inputString(string,string);

int main()
{
	user users[16] = {
				{ "admin@123", "admin123#","admin"},
				{ "Ali", "0001","admin"},
				{ "Zeeshan Haider","0002","admin"},
				{ "Ahmed Raza", "0002","admin"},
	};
	int choice = 0;

	printHeader("Cyber Incident Report System");
	cout<< "\n1.Login"
		<< "\n2.Register"
		<< "\n\nSelect any option: ";
	cin>>choice;

	switch (choice)
	{
	case 1:user::loginPage(users);break;
	case 2:break;
	case 3:break;
	}

}

//	Utility Function

void printBar(char ch, int lengthOfBorder)
{
	cout << endl;
	for (int i = 0; i < lengthOfBorder; i++)
	{
		cout << ch;
	}
}
void printHeader(string title)
{
	printBar();
	cout << "\n\t" << title;
	printBar();
}
void inputString(string& outputText, string& inputText)
{
	cout << outputText;
	getline(cin >> ws, inputText);
}

// Login Function
void user::loginPage(user userData[]) {

	string inputUsername;
	string inputPassword;
	bool isAuthorized = false;

	printHeader("Login");
	inputString("User name: ", inputUsername);
	inputString("Password: ", inputPassword);

	
	//for (int i = 0; i < 16; i++) {
	//	if (users[i].userNames == inputUsername && users[i].passwords == inputPassword)
	//	{
	//		isAuthorized = true;

	//		break;
	//	}
	//	else {
	//		cout << "Invalid username or password!";
	//	}
	//}

	//if (isAuthorized)
	//{
	//	//adminMenu();
	//	cout << "Login..";
	//}
}
