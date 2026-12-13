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
};

struct userLoginData {
	user users[4][2] = {
				{ "admin@123", "admin123#"},
				{ "Ali", "0001"},
				{ "Zeeshan Haider","0002" },
				{ "Ahmed Raza", "0002"},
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

	string userName;
	string password;

	cout << "\n=========="
		 << "\n  Login   "
		 << "\n=========="
		 << "\nUser Name: ";
	getline(cin, userName);
	cin.ignore();

	cout << "Password: ";

	getline(cin, password);
	cin.ignore();

	bool isAuthorized = false;
	for (int i = 0; i < 16; i++) {
		if (users[i][0].userNames == userName && users[i][1].passwords == password)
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
