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


// ====================== Structs =======================
struct incidentReport {
	int trackingID;
	string reporterName;
	string incidentTitle;
	string threatCategory;
	string severityLevel;	// Low,Medium,High,Critical
	string incidentStatus;	// In-progress,Investigating,Solved

	void inputReport();
	void displayReport(const int&);
};

struct user {
	int userID;
	string userName;
	string password;
	string role;		// s-admin/admin or user

	void displayUserList();
	void inputNewUserData();
};

// ====================== Prototypes ============================
// Utility Functions
void printHeader(const string&,const int& = 44, const char& = '=');
void printBar(const int& = 44, const char& = '=');
void printDataInBox(const string&, const string&);
void inputString(const string&, string&);
void stringTruncation(const int&);				

// Database Management Functions
void deleteDataFromArray(bool, int);		
void updateSingleReportStatus();			
void updateReportStatusInRange();			
void searchByTrackingID();				

// Menus
void mainMenu();
void adminMenu(const string&);
void userMenu();
void loginPage();
void registerPage();
void reportManagment();
void userManagment();
void displayAllReport();
string chooseIncidentStatus();


// ======================== DATA BASE ================================
const int MAX_USERS = 35;
const int MAX_REPORT_SIZE = 35;
user users[MAX_USERS] = {
			{ 1,"0", "0","s-admin"},
			{ 2,"Ali", "0001","user"},
			{ 3,"Zeeshan Haider","0002","user"},
			{ 4,"Sam Altman", "0003","user"}
};

incidentReport i_reportData[MAX_REPORT_SIZE] = {
	//	ID |reporterName | reportTitle |	threatCategory |  severity |	Status 
		{10010,"Alberto","Unapproved Admin Login From New IP","Unauthorized Access","High","In-Progress"},
		{10011,"Zeeshan Haider","SMS Verification Link Sent to HR","Phishing","Medium","In-Progress"},
		{10012,"Abbas Ali Askari","Spyware Extension Found in Browser","Phishing","Medium","Solved"},
		{10013,"Jensuan Huang","Third-Party Supply Chain Leak & Ransomware Extortion Claims","Ransomware","Medium","Solved"},
		{10014,"Sam Altman","OpenAI Rogue AI Agent Sandbox Escape & Internal Cluster Compromise","Unauthorized Access","Critical","Investigating"}
};
int totalUserCount = 4;
int totalReportCount = 5;
int newTrackingID = 10015;
int newUserID = 5;
string currentLoggedInUser = "";

// ================= MAIN ===================
int main()
{
	//mainMenu();
	adminMenu("admin");
	return 0;
}

// =============== UTILITY FUNCTION IMPLEMENTATION ================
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
void stringTruncation(const int& indexNumber)
{
	if (i_reportData[indexNumber].incidentTitle.length() >= 25)
	{
		i_reportData[indexNumber].incidentTitle.erase(25) += "...";
	}
	if (i_reportData[indexNumber].reporterName.length() >= 15) {
		i_reportData[indexNumber].reporterName.erase(15) += "...";
	}
	if (i_reportData[indexNumber].threatCategory.length() >= 20)
	{
		i_reportData[indexNumber].threatCategory.erase(20);
	}
}

//  ================== Login & Registration =======================
void loginPage() {
	string inputUsername;
	string inputPassword;
	string loggeddInRole;
	int loginTryCount = 0;
	bool isAuthorized = false;

	while (loginTryCount < 3)
	{
		system("CLS");

		printHeader("Login", 25, '=');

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
			if (loggeddInRole == "admin" || loggeddInRole == "s-admin") { adminMenu(loggeddInRole); }
			else if (loggeddInRole == "user") { userMenu(); }
			return;
		}
		else
		{
			loginTryCount++;
			printHeader("Invalid Username or Password!", 35, '-');
			cout << "\n\tAttempts remaining: " << (3 - loginTryCount) << "\n\t";
			system("PAUSE");
		}
	}
	cout << "\n\tToo many failed attempts. Returning to Main Menu...\n\t";
	system("PAUSE");

}
void registerPage()
{
	if (totalUserCount >= MAX_USERS)
	{
		cout << "\n\t[Error] Maximum user limit reached!\n\t";
		system("PAUSE");
		return;
	}

	system("CLS");
	printHeader("Register New Account", 35, '=');
	users[totalUserCount].inputNewUserData();
	users[totalUserCount].role = "user"; 
	totalUserCount++;

	cout << "\n\tAccount registered successfully! You can now login.\n\t";
	system("PAUSE");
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
	default:
		cout << "\n\tInvalid option! Choose 1-3.\n\t";
		system("PAUSE");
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
		cout << "\n\t1.View All Reports"
			<< "\n\t2.User Managment"
			<< "\n\t3.logout"
			<< "\n\n\tSelect any option: ";
		cin >> choice;

		switch (choice)
		{
			// Case 1: ListView of Incident Report and Edit Report Functionality
			case 1:reportManagment();break;
			case 2:userManagment();break;
			case 3:loginPage();break;
		}
	}
}
void userMenu() { cout << " \n hi admin lalal \n"; }

// ------------ Display ListView (users/reports) ------------------
void user::displayUserList()
{
	
	cout << "\n\t+----+--------------------+--------------------+--------------+\n";
	cout << "\t| "<< " | " << left << setw(18) << "User Name"
		<< " | " << left << setw(18) << "Passwords"
		<< " | " << left << setw(12) << "Role"<< " |\n";
	cout << "\t+----+--------------------+--------------------+--------------+\n";

	cout << "\t| " << " | " << left << setw(18) << userName
		<< " | " << left << setw(18) <<password
		<< " | " << left << setw(12) <<role << " |\n";

	cout << "\t+----+--------------------+--------------------+--------------+\n";

}
void displayAllUserList()
{
	cout << "\n\t+----+--------------------+--------------------+--------------+\n";
	cout << "\t| " << left << setw(2) << "ID"
		<< " | " << left << setw(18) << "User Name"
		<< " | " << left << setw(18) << "Passwords"
		<< " | " << left << setw(12) << "Role"<< " |\n";
	cout << "\t+----+--------------------+--------------------+--------------+\n";
	
	for (int i = 0; i < totalUserCount; i++)
	{
		cout << "\t| " << left << setw(2) << (i + 1)
			<< " | " << left << setw(18) << users[i].userName
			<< " | " << left << setw(18) << users[i].password
			<< " | " << left << setw(12) << users[i].role<< " |\n";
	}
	cout << "\t+----+--------------------+--------------------+--------------+\n";

}

void incidentReport::displayReport(const int& indexNumber)
{
	cout << "\n\t+----+--------------------+------------------------------+---------------------+----------+----------------+----------------+\n";
	cout << "\t| " << left << setw(2) << "ID" << " | " << setw(18) << "Reporter Name" << " | " << setw(28) << "Incident Title" << " | " << setw(19) << "Threat Category" << " | " << setw(8) << "Severity" << " | " << setw(14) << "Tracking ID" << " | " << setw(14) << "Status" << " |\n";
	cout << "\t+----+--------------------+------------------------------+---------------------+----------+----------------+----------------+\n";
	cout << "\t| " << left << setw(2) << indexNumber
		<< " | " << setw(18) << reporterName
		<< " | " << setw(28) << incidentTitle
		<< " | " << setw(19) << threatCategory
		<< " | " << setw(8) << severityLevel
		<< " | " << setw(14) << trackingID
		<< " | " << setw(14) << incidentStatus << " |\n";
	cout << "\t+----+--------------------+------------------------------+---------------------+----------+----------------+----------------+\n";
} 
void displayAllReport() {
	cout << "\n\t+----+--------------------+------------------------------+---------------------+----------+----------------+----------------+\n";
	cout << "\t| " << left << setw(2) << "ID" << " | " << setw(18) << "Reporter Name" << " | " << setw(28) << "Incident Title" << " | " << setw(19) << "Threat Category" << " | " << setw(8) << "Severity" << " | " << setw(14) << "Tracking ID" <<" | " << setw(14) << "Status" << " |\n";
	cout << "\t+----+--------------------+------------------------------+---------------------+----------+----------------+----------------+\n";
	for (int i = 0; i < totalReportCount; i++)
	{
		stringTruncation(i);
		cout << "\t| " << left << setw(2) << i + 1
			<< " | " << setw(18) << i_reportData[i].reporterName
			<< " | " << setw(28) << i_reportData[i].incidentTitle
			<< " | " << setw(19) << i_reportData[i].threatCategory
			<< " | " << setw(8)  << i_reportData[i].severityLevel
			<< " | " << setw(14) << i_reportData[i].trackingID
			<< " | " << setw(14) << i_reportData[i].incidentStatus << " |\n";
	}
	cout << "\t+----+--------------------+------------------------------+---------------------+----------+----------------+----------------+\n";
}

// ------------  Input Function (Report/User) -----------------
void incidentReport::inputReport() {
	string severity;
	char severityLevelChoice = 0;
	
	inputString("\tEnter reporter name: ", reporterName);
	inputString("\tEnter incident title name: ", incidentTitle);
	inputString("\tEnter threat category name like:\n\tPhishing,\n\tUnauthorized access\n\tDDos\n\tRansomware\n\tEnter your : ", threatCategory);
	while (true)
	{
		cout << "\n\tSelect Severity level:"
			<< "\n\t1. Low"
			<< "\n\t2. Medium"
			<< "\n\t3. High"
			<< "\n\t4. Critical"
			<< "\n\t Select Severity level: ";
		cin >> severityLevelChoice;

		if (isalpha(severityLevelChoice))
		{
			continue;
		}
		switch (severityLevelChoice)
		{
		case '1':severity = "Low";break;
		case '2':severity = "Medium";break;
		case '3':severity = "High";break;
		case '4':severity = "Critical";break;
		default: continue;
		}
		break;
	}
	severityLevel = severity;
	trackingID = newTrackingID;
	newTrackingID++;
	incidentStatus = "In-Progress";
}

// Admin Functions 
void reportManagment()
{
	int userEditChoice = 0;
	int selectUserID = 0;
	char editChoice = '0';

	while (true) {
		system("CLS");
		//TODO: Delete this output line
		cout << totalReportCount;

		// Header and listView
		printHeader("\t\t\t\t\tIncident Report List", 125, '=');
		displayAllReport();
		cout << "\n\t\t\t[U] Update Status  [D] Delete Report  [S] Search Report [A] Add New Report  [E] Back to Menu";
		printBar(125);

		// Taking choice from user(admin) to perform edit task like D,S,U,E
		cout << "\n\tSelect any option:";
		cin >> editChoice;

		switch (toupper(editChoice))
		{
		// [U] Update: This case update status od incident report
		case 'U':
			printHeader("\t\t\t\t\tUpdate User Report Status", 125, '=');
			cout << "\n\tSelect action you want to perform: "
				 << "\n\n\t1.Update Single User Status"
				 << "\n\t2.Update User Status From Range (e.g: 3~N)"
				 << "\n\n\tSelect your option: ";
			cin >> userEditChoice;

			// Switch 2 (inner-switch) : This switch is use to perform update status task in 2 diff ways case 1: case 2: is handling these two methods
			switch (userEditChoice)
			{
				case 1:updateSingleReportStatus();break;
				case 2:updateReportStatusInRange();break;
			}
			break;
		// [D] Delete user report from list
		case 'D':
			cout << "\tEnter any User-ID to Delete: ";
			cin >> selectUserID;

			cout << "\n\t\t\t\tAre you sure?\n\t\tYou want to delete IncidentReport-ID \'" << selectUserID << "\' \n\t\t\tYes or No [y/N] : ";
			cin >> editChoice;

			if (tolower(editChoice) == 'y') { deleteDataFromArray(false, selectUserID); }
			else if (tolower(editChoice) == 'n') { break; }

			break;
		// [S] Search Report with differnt filters (By status, By tracking-ID)
		case 'S':searchByTrackingID();break;
		// [A] Add new report to array
		case 'A':
			i_reportData[totalReportCount].inputReport();
			totalReportCount++;
			break;

		// [E]  Exit to previous menu
		case 'E':adminMenu("admin");break;

		// [Default] if there is wrong input 
		default:
			cout << "\t\tInvalid choice, Kindly select available options (D,U,S,E)\n\t";
			system("PAUSE");
			reportManagment();
			break;

		}
		break;
	}
}
void userManagment()
{
	int selectUserID;
	int userEditChoice;
	system("CLS");
	printHeader("\t\tUser Managment", 63, '=');
	displayAllUserList();
	cout << "\n\t[U] Update Status  [D] Delete user  [A] Add New User  [E] Back to Menu";
	cout << "\n\tEnter any user id to edit: ";
	cin >> selectUserID;

	cout << "\n\tSelected User ID: " << selectUserID << " User Name: " << users[selectUserID - 1].userName;
	cout << "\n\t1.Delete User"
		 << "\n\t2.Add New User";
	cin >> userEditChoice;

	switch (userEditChoice)
	{
	case 1:
		deleteDataFromArray(true, selectUserID);break;
	case 2:break;
	case 3:break;
	}
}
// DBMF - Data Base(Arrays) Managment Functions
void deleteDataFromArray(bool isRepoterProfile, int indexNumber)
{
	if (isRepoterProfile)
	{
		if (users[indexNumber - 1 ].role == "s-admin" || indexNumber-1 == 0) {
			cout << "\n\t[WARNING] Access Denied! Main Admin account cannot be deleted.\n";
			system("PAUSE");
			return;
		}
		else {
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
		
		
	}
	else {
		// Removing Index (replacing data with null values)
		i_reportData[indexNumber - 1].trackingID = -1;
		i_reportData[indexNumber - 1].reporterName = "";
		i_reportData[indexNumber - 1].incidentTitle = "";
		i_reportData[indexNumber - 1].threatCategory = "";
		i_reportData[indexNumber - 1].severityLevel = "";
		i_reportData[indexNumber - 1].incidentStatus = "";

		// Shifting next-index data to upper index (which we removed)
		for (int i = indexNumber - 1; i < totalReportCount; i++) {
			i_reportData[i].trackingID = i_reportData[i + 1].trackingID;
			i_reportData[i].reporterName = i_reportData[i + 1].reporterName;
			i_reportData[i].incidentTitle = i_reportData[i + 1].incidentTitle;
			i_reportData[i].threatCategory = i_reportData[i + 1].threatCategory;
			i_reportData[i].severityLevel = i_reportData[i + 1].severityLevel;
			i_reportData[i].incidentStatus = i_reportData[i + 1].incidentStatus;

		}
		totalReportCount--;
		reportManagment();

	}

}
string chooseIncidentStatus() {
	int statusOption = 0;

	cout << "\n\tChange Status to:\n"
		<< "\n\t1. In-Progress"
		<< "\n\t2. Investigating"
		<< "\n\t3. Solved"
		<< "\n\n\tSelect any option: ";
	cin >> statusOption;

	switch (statusOption)
	{
	case 1:return "In-Progress";break;
	case 2:return "Investigating";break;
	case 3:return "Solved";break;
	default:
		cout << "Invalid option Update Canceled.....";
		return "";
	}
	
}
void updateSingleReportStatus()
{
	int selectUserID = 0;

	cout << "\tEnter any User-ID to Update status: ";
	cin >> selectUserID;
	if (selectUserID < 1 || selectUserID > totalReportCount)
	{
		cout << "\n\tInvalid User ID.\n";
		system("PAUSE");
		return;
	}
	i_reportData[selectUserID - 1].displayReport(selectUserID);
	
	string newStatus = chooseIncidentStatus();
	if (!newStatus.empty())
	{
		i_reportData[selectUserID - 1].incidentStatus = newStatus;
		cout << "\n\t\tStatus updated successfully!\n";
	}
	system("PAUSE");
}
void updateReportStatusInRange()
{
	int firstUserReportIndex, lastUserReportIndex;
	string newStatus = chooseIncidentStatus();
	
	cout << "Enter first User-ID : ";
	cin >> firstUserReportIndex;
	cout << "Enter last User-ID:";
	cin >> lastUserReportIndex;

	if (firstUserReportIndex < 1 || lastUserReportIndex > totalReportCount || firstUserReportIndex > lastUserReportIndex)
	{
		cout << "\n\tInvalid Range";
		system("PAUSE");
		reportManagment();
	}
	else {
		for (int i = firstUserReportIndex - 1; i <= lastUserReportIndex - 1; i++)
		{
			i_reportData[i].incidentStatus = newStatus;
			i_reportData[i].displayReport(i+1);

		}
		cout << "\n\tGIven lists status updated successfully!\n";
		system("PAUSE");
	}
}
void searchByTrackingID()
{
	int trackingIdToSearch=0;
	bool isFound = false;
	printHeader("\t\t\tSearch By Tracking ID", 125);
	cout << "\n\tEnter Tracking-ID: ";
	cin >> trackingIdToSearch;
	for (int i = 0; i < totalReportCount; i++)
	{
		if (i_reportData[i].trackingID == trackingIdToSearch)
		{
			i_reportData[i].displayReport(i+1);
			isFound = true;
			system("PAUSE");
			break;
		}
	}
	if (!isFound)
	{
		cout << "\n\tData Not found with Tracking ID: " << trackingIdToSearch;
		system("PAUSE");
	}	

}