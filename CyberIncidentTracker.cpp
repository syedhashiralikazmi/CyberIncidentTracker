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
};

struct userLoginData {
	user users[16] = {
				{ "admin@123", "admin123#","admin"},
				{ "Ali", "0001","admin"},
				{ "Zeeshan Haider","0002","admin"},
				{ "Ahmed Raza", "0002","admin"},
	};
	void loginPage();
};

int main()
{
	int choice = 0;
	userLoginData auth;

	cout << "\n================================"
		 << "\n  Cyber Incident Report System  "
		 << "\n================================"
		 << "\n1. Admin \n2.User \n3.Exit";
	cin >> choice;
	switch (choice)
	{
		case 1:auth.loginPage();break;
		case 2:break;
		case 3:break;

	}
}


void userLoginData::loginPage() {

	string inputUsername;
	string inputPassword;
	string name;
	bool isAuthorized = false;
	string role;

	cout << "\n=========="
		 << "\n  Login   "
		 << "\n=========="
		 << "\nUser Name: ";
	getline(cin, inputUsername);
	cin.ignore();

	cout << "Password: ";
	getline(cin, inputPassword);
	cin.ignore();

	
	for (int i = 0; i < 16; i++) {
		if (users[i].userNames == inputUsername && users[i].passwords == inputPassword)
		{
			isAuthorized = true;

			break;
		}
		else {
			cout << "Invalid username or password!";
		}
	}

	if (isAuthorized)
	{
		//adminMenu();
		cout << "Login..";
	}
}
