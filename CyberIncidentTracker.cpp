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
	user users[16][2] = { "admin@123", "Ali","Zeeshan Haider","Ahmed Raza" };
	string userNames = 
	string passwords[16] = { "admin123#", "0001","0002","0003" };
	void loginPage();
};

int main()
{
	int choice = 0;
	userLoginData i_userLoginData;

	cout << "\n================================"
		 << "\n  Cyber Incident Report System  "
		 << "\n================================"
		 << "\n1. Admin \n2.User \n3.Exit";
	cin >> choice;
	switch (choice)
	{
		case 1:i_userLoginData.loginPage();break;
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
	cin >> userName;

	cout << "Password: ";
	cin >> password;

	if (userName == userNames && password == passwords)
	{
		//adminMenu();
		cout << "Login..";
	}
	else if (userName == )
	{

	}
	else {
		cout << "Invalid username or password!";
	}
}
