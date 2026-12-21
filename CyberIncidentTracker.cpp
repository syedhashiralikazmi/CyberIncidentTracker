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

	void displayUserList(int&);
	void inputNewUserData();
};

// ====================== Prototypes ============================
// Utility Functions
void printHeader(const string&,const int& = 44, const char& = '=');
void printBar(const int& = 44, const char& = '=');
string inputString(const string&, string&);
int inputInt(const string&, int& );
string truncateText(string, size_t );

// Database Management Functions
void deleteDataFromArray(bool, int);		
void updateSingleReportStatus();			
void updateReportStatusInRange();			
void searchByTrackingID();				
bool isPasswordStrong(string& );
string encryptPassword(string&);
string decryptPassword(string&);

// Menus
void mainMenu();
void adminMenu(const string&);
void userMenu();
void loginMenu();
void registerMenu();
void reportManagment();
void userManagment();
void displayAllReport();
string chooseIncidentStatus();


// ======================== DATA BASE ================================
const int MAX_USERS = 35;
const int MAX_REPORT_SIZE = 35;
user users[MAX_USERS] = {
	// ID,	Username,	password,	role		|| Just revealing these pas to test system
	{ 1,"Sir Osama", "Dgplq&4","s-admin"},		// pass: Admin#1
	{ 2,"Hashir", "Dgplq&5","admin"},			// pass: admin#2
	{ 3,"Alberto", "DoehuwrC3","user"},			// pass: Alberto@0
	{ 4,"Zeeshan Haider","]hhvkdqC4","user"},
	{ 5,"Abbas Ali Askari","DeedvC5","user"},
	{ 6,"Jensuan Huang","Qylgld&4","user"},
	{ 7,"Sam Altman", "RshqDl&5","user"}
};

incidentReport i_reportData[MAX_REPORT_SIZE] = {
	//	ID |reporterName | reportTitle |	threatCategory |  severity |	Status 
		{10010,"Alberto","Unapproved Admin Login From New IP","Unauthorized Access","High","In-Progress"},
		{10011,"Zeeshan Haider","SMS Verification Link Sent to HR","Phishing","Medium","In-Progress"},
		{10012,"Abbas Ali Askari","Spyware Extension Found in Browser","Phishing","Medium","Solved"},
		{10013,"Jensuan Huang","Third-Party Supply Chain Leak & Ransomware Extortion Claims","Ransomware","Medium","Solved"},
		{10014,"Sam Altman","OpenAI Rogue AI Agent Sandbox Escape & Internal Cluster Compromise","Unauthorized Access","Critical","Investigating"}
};
int totalUserCount = 7;
int totalReportCount = 5;
int newTrackingID = 10015;
int newUserID = 5;
string currentLoggedInUser = "";

// ================= MAIN ===================
int main()
{
	mainMenu();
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
string inputString(const string& outputText, string& inputText)
{
	cout << outputText;
	getline(cin >> ws, inputText);
	return inputText;
}
string truncateText(string text, size_t maxLength)
{
	if (text.length() > maxLength)
	{
		return text.substr(0, maxLength - 3) + "...";
	}
	return text;
}
int inputInt(const string& outputText, int& inputIntValue) 
{
	while (true)
	{
		cout << outputText;
		if (cin >> inputIntValue)
		{
			cin.ignore(10000, '\n');
			return inputIntValue;
		}
		else
		{
			cout << "\t[Error] Invalid input! Please enter a valid number.\n";
			cin.clear();
			cin.ignore(10000, '\n');
		}
	}
}

//  ================== Login & Registration =======================
void loginMenu() {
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
		encryptPassword(inputPassword);
		for (int i = 0; i < totalUserCount; i++)
		{
			if ((users[i].userName == inputUsername) && (users[i].password == inputPassword))
			{
				isAuthorized = true;
				loggeddInRole = users[i].role;
				currentLoggedInUser = users[i].userName;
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
void registerMenu()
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

// ========================== MENUS ==============================
void mainMenu()
{
	int choice = 0;
	while (true)
	{
		system("CLS");

		printHeader("Cyber Incident Report System");
		cout << "\n\t1.Login"
			<< "\n\t2.Register"
			<< "\n\t3.Exit";
		inputInt("\n\n\tSelect any option: ", choice);

		switch (choice)
		{
		case 1:loginMenu();break;
		case 2:registerMenu();break;
		case 3:cout << "\n\tExiting system.\n";return;
		default:
			cout << "\n\tInvalid option! Choose 1-3.\n\t";
			system("PAUSE");
		}
	}
}
void adminMenu(const string& loggedInRole)
{
	string greeting = "Welcome, " + currentLoggedInUser + "("+loggedInRole+")";
	int choice = 0;
	
	while (true) {
		system("CLS");
		printHeader(greeting);
		cout << "\n\t1.View All Reports"
			<< "\n\t2.User Managment"
			<< "\n\t3.logout";

		inputInt("\n\n\tSelect any option: ", choice);
		switch (choice)
		{
			// Case 1: ListView of Incident Report and Edit Report Functionality
			case 1:reportManagment();break;
			case 2:userManagment();break;
			case 3:currentLoggedInUser = "";return;
			default:
				cout << "\n\tInvalid choice! Please select 1-3.\n\t";
				system("PAUSE");
		}
	}
}
void userMenu() {
	int choice = 0;
	while (true)
	{
		system("CLS");
		printHeader("User Portal - " + currentLoggedInUser);
		cout << "\n\t1. Submit New Incident Report"
			<< "\n\t2. Search Report by Tracking ID"
			<< "\n\t3. View All Reports "
			<< "\n\t4. Logout";
	
		inputInt("\n\n\tSelect any option: ", choice);
		switch (choice)
		{
		case 1:
			if (totalReportCount < MAX_REPORT_SIZE)
			{
				system("CLS");
				printHeader("Submit New Incident Report");
				i_reportData[totalReportCount].inputReport();
				i_reportData[totalReportCount].reporterName = currentLoggedInUser;
				cout << "\n\tReport Submitted! Your Tracking ID is: [" << i_reportData[totalReportCount].trackingID << "]\n\t";
				totalReportCount++;
			}
			else
			{
				cout << "\n\t[Error] Report storage is full!\n\t";
			}
			system("PAUSE");
			break;
		case 2:searchByTrackingID();break;
		case 3:
			for (int i = 0; i < totalReportCount; i++)
			{
				if (i_reportData[i].reporterName == currentLoggedInUser)
				{
					i_reportData[i].displayReport(i);
				}
			}
			system("PAUSE");
			break;
		case 4:currentLoggedInUser = "";return;
		default:
			cout << "\n\tInvalid choice!\n\t";
			system("PAUSE");
		}
	}
}

// ======================== DISPLAY LIST VIEWS (User/Reports) ====================
void user::displayUserList(int& indexNumber)
{
	cout << "\n\t+----+--------------------+--------------------+--------------+\n";
	cout << "\t| " << left << setw(2) << "ID"
		<< " | " << left << setw(18) << "User Name"
		<< " | " << left << setw(18) << "Passwords"
		<< " | " << left << setw(12) << "Role" << " |\n";
	cout << "\t+----+--------------------+--------------------+--------------+\n";
	cout << "\t| " << left << setw(2) << indexNumber
		<< " | " << left << setw(18) << truncateText(userName, 18)
		<< " | " << left << setw(18) << password
		<< " | " << left << setw(12) << role << " |\n";
	cout << "\t+----+--------------------+--------------------+--------------+\n";

}
void displayAllUserList()
{
	cout << "\n\t+----+--------------------+--------------------+--------------+\n";
	cout << "\t| " << left << setw(2) << "ID"
		<< " | " << left << setw(18) << "User Name"
		<< " | " << left << setw(18) << "Passwords"
		<< " | " << left << setw(12) << "Role" << " |\n";
	cout << "\t+----+--------------------+--------------------+--------------+\n";

	for (int i = 0; i < totalUserCount; i++)
	{
		cout << "\t| " << left << setw(2) << (i + 1)
			<< " | " << left << setw(18) << truncateText(users[i].userName, 18)
			<< " | " << left << setw(18) << users[i].password
			<< " | " << left << setw(12) << users[i].role << " |\n";
	}
	cout << "\t+----+--------------------+--------------------+--------------+\n";

}
void incidentReport::displayReport(const int& indexNumber)
{
	cout << "\n\t+----+--------------------+------------------------------+---------------------+----------+----------------+----------------+\n";
	cout << "\t| " << left << setw(2) << "ID" << " | " << setw(18) << "Reporter Name" << " | " << setw(28) << "Incident Title" << " | " << setw(19) << "Threat Category" << " | " << setw(8) << "Severity" << " | " << setw(14) << "Tracking ID" << " | " << setw(14) << "Status" << " |\n";
	cout << "\t+----+--------------------+------------------------------+---------------------+----------+----------------+----------------+\n";
	cout << "\t| " << left << setw(2) << indexNumber
		<< " | " << setw(18) << truncateText(reporterName, 18)
		<< " | " << setw(28) << truncateText(incidentTitle, 28)
		<< " | " << setw(19) << truncateText(threatCategory, 19)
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
		cout << "\t| " << left << setw(2) << (i + 1)
			<< " | " << setw(18) << truncateText(i_reportData[i].reporterName, 18)
			<< " | " << setw(28) << truncateText(i_reportData[i].incidentTitle, 28)
			<< " | " << setw(19) << truncateText(i_reportData[i].threatCategory, 19)
			<< " | " << setw(8) << i_reportData[i].severityLevel
			<< " | " << setw(14) << i_reportData[i].trackingID
			<< " | " << setw(14) << i_reportData[i].incidentStatus << " |\n";
	}
	cout << "\t+----+--------------------+------------------------------+---------------------+----------+----------------+----------------+\n";
}

// ====================== INPUT FUNCTION (Report/User) =============================
void incidentReport::inputReport() {
	string severity;
	int severityLevelChoice = 0;
	
	reporterName = currentLoggedInUser;
	inputString("\n\tEnter incident title name: ", incidentTitle);
	inputString("\tEnter threat category (Phishing, Unauthorized Access, DDoS, Ransomware): ", threatCategory);
	while (true)
	{
		cout << "\tSelect Severity level:"
			<< "\n\t1. Low"
			<< "\n\t2. Medium"
			<< "\n\t3. High"
			<< "\n\t4. Critical";

		inputInt("\n\tSelect Severity level: ", severityLevelChoice);

		switch (severityLevelChoice)
		{
			case 1:severity = "Low";break;
			case 2:severity = "Medium";break;
			case 3:severity = "High";break;
			case 4:severity = "Critical";break;
			default: cout << "\t[Error] Only from 1 to 4 \n";
				continue;
		}
		break;
	}
	severityLevel = severity;
	trackingID = newTrackingID++;
	incidentStatus = "In-Progress";
}
void user::inputNewUserData()
{
	userID = newUserID++;
	while (true)
	{
		inputString("\n\tEnter Username: ", userName);
		bool exists = false;
		for (int i = 0; i < totalUserCount; i++)
		{
			if (users[i].userName == userName)
			{
				exists = true;
				break;
			}
		}
		if (exists)
		{
			cout << "\t[Error] Username already exists! Try another.\n";
		}
		else
		{
			break;
		}
	}
	while (true)
	{
		inputString("\tEnter Password: ", password);
		if (!isPasswordStrong(password))
		{
			cout << "\n\t[Week Password] Full fill these instruction"
				<< "\n\t1. At least 1 upper case letter"
				<< "\n\t2. At least 1 lower case letter"
				<< "\n\t3. At least 1 symbol @#$"
				<< "\n\t4. At least 1 digit 1,2,7\n";
		}
		else {
			encryptPassword(password);
			break;
		}
	}
}

// =========================== ADMIN MANAGMENT ======================================
void reportManagment()
{
	int userEditChoice = 0;
	int selectUserID = 0;
	char editChoice = '0';

	while (true) {
		system("CLS");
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
				<< "\n\t2.Update User Status From Range (e.g: 3~N)";
			inputInt("\n\n\tSelect your option: ", userEditChoice);
			
			// Switch 2 (inner-switch) : This switch is use to perform update status task in 2 diff ways case 1: case 2: is handling these two methods
			if (userEditChoice == 1) updateSingleReportStatus();
			else if (userEditChoice == 2) updateReportStatusInRange();
			else { cout << "\n\tInvalid option!\n\t"; system("PAUSE"); }
			
			break;
		// [D] Delete user report from list
		case 'D':
			inputInt("\tEnter any User - ID to Delete :", selectUserID);

			cout << "\n\t\t\t\tAre you sure?\n\t\tYou want to delete IncidentReport-ID \'" << selectUserID << "\' \n\t\t\tYes or No [y/N] : ";
			cin >> editChoice;

			if (tolower(editChoice) == 'y') { deleteDataFromArray(false, selectUserID); }
			else if (tolower(editChoice) == 'n') { break; }

			break;
		// [S] Search Report with differnt filters (By status, By tracking-ID)
		case 'S':searchByTrackingID();break;
		// [A] Add new report to array
		case 'A':
			if (totalReportCount >= MAX_REPORT_SIZE)
			{
				cout << "\n\t[Error] Report limit reached!\n\t";
				system("PAUSE");
				break;
			}
			i_reportData[totalReportCount].inputReport();
			totalReportCount++;
			cout << "\n\t[Done] New Report Added!\n\t";
			system("PAUSE");
			break;

		// [E]  Exit to previous menu
		case 'E':return;

		// [Default] if there is wrong input 
		default:
			cout << "\t\tInvalid choice, Kindly select available options (D,U,S,E)\n\t";
			system("PAUSE");
			break;

		}
	}
}
void userManagment()
{
	char editChoice;
	int selectUserID;
	char choice = '0';
	int roleChoice;

	while (true) {
		system("CLS");
		printHeader("\t\tUser Managment", 63, '=');
		displayAllUserList();
		cout << "\n\t[D] Delete user  [A] Add New User  [E] Back to Menu";
		printBar(63);
		cout << "\n\tSelect any option: ";
		cin >> editChoice;

		switch (toupper(editChoice))
		{
		case 'D':
			cout << "\n\tEnter user ID to Delete: ";
			cin >> selectUserID;

			if (selectUserID < 1 || selectUserID > totalUserCount)
			{
				cout << "\n\t[Error] Invalid User ID!\n\t";
				system("PAUSE");
				break;
			}
			cout << "\n\tDelete user '" << users[selectUserID - 1].userName << "'? [y/N]: ";
			cin >> choice;
			if (tolower(choice) == 'y')
			{
				deleteDataFromArray(true, selectUserID);
			}
			break;
		case 'A':
			if (totalUserCount >= MAX_USERS)
			{
				cout << "\n\t[Error] Max users reached!\n\t";
				system("PAUSE");
				break;
			}
			users[totalUserCount].inputNewUserData();
			cout << "\tSelect Role (1. Admin  2. User): ";
			cin >> roleChoice;
			users[totalUserCount].role = (roleChoice == 1) ? "admin" : "user";
			totalUserCount++;
			cout << "\n\tUser created successfully!\n\t";
			system("PAUSE");
			break;
		case 'E':return;
		default:
			cout << "\n\tInvalid option!\n\t";
			system("PAUSE");
		}
	}
}

// =========================== DBMF - Data Base(Arrays) Managment Functions ========================
void deleteDataFromArray(bool isRepoterProfile, int indexNumber)
{
	if (isRepoterProfile)
	{
		bool isDeleteSelfAccount = users[indexNumber - 1].userName == currentLoggedInUser;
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
			if (isDeleteSelfAccount)
			{
				mainMenu();
			}
			totalUserCount--;
		}
		return;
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
		return;
	}

}
string chooseIncidentStatus() {
	int statusOption = 0;

	while (true)
	{
		cout << "\n\tChange Status to:\n"
			<< "\n\t1. In-Progress"
			<< "\n\t2. Investigating"
			<< "\n\t3. Solved";
		inputInt("\n\n\tSelect any option: ",statusOption);

		switch (statusOption)
		{
			case 1:return "In-Progress";break;
			case 2:return "Investigating";break;
			case 3:return "Solved";break;
			default:
				cout << "\n\t\tInvalid option Try Again.....";
				continue;
		}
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

	inputInt("\nEnter first User-ID : ", firstUserReportIndex);
	inputInt("\nEnter last User-ID : ", lastUserReportIndex);

	if (firstUserReportIndex < 1 || lastUserReportIndex > totalReportCount || firstUserReportIndex > lastUserReportIndex)
	{
		cout << "\n\tInvalid Range";
		system("PAUSE");
		return;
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
	inputInt("\n\tEnter Tracking-ID: ", trackingIdToSearch);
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
bool isPasswordStrong(string& password)
{
	bool hasUpper  = false;
	bool hasLower  = false;
	bool hasSymbol = false;
	bool hasNumber =false;

	if (password.length() < 6)
	{	
		return false;
	}
	for (int i = 0; i < password.length(); i++)
	{
		if (isupper(password[i])) { hasUpper = true; }
		if (islower(password[i])) { hasLower = true; }
		if (islower(password[i])) { hasSymbol = true;}
		if (islower(password[i])) { hasNumber = true;}
	}
	return hasUpper && hasLower && hasSymbol && hasNumber;

}
string encryptPassword(string& passwordToEncrypt)
{
	int key = 3;
	for (int i = 0; i < passwordToEncrypt.length(); i++)
	{
		passwordToEncrypt[i] += key;
	}
	return passwordToEncrypt;
}
// [Helper Function / Only for system devloper]
string decryptPassword(string& passwordToDecrypt)
{
	int key = 3;
	for (int i = 0; i < passwordToDecrypt.length(); i++)
	{
		passwordToDecrypt[i] -= key;
	}
	return passwordToDecrypt;
}