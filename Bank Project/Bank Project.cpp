#include <iostream>
#include <vector>
#include <iomanip>
#include <fstream>
#include <string>
using namespace std;

const string ClientsFileName = "Clients.txt";
const string UsersFileName = "Users.txt";
void ShowHeader(string HeadLine);
void StartProgram();
void GoBackToMainMenuScreen();
void PerformTransactionsProgram();
void PerformMangeUsersProgram();
void Login();

struct sClient
{
	string AccountNumber;
	string PINCode;
	string Name;
	string Phone;
	double Balance;
	bool MarkClientForDelete = false;
};

struct sUser
{
	string Username;
	string Password;
	short Permissions = 0;
	bool MarkUserForDelete = false;
};

enum eMainMenu { eShowList = 1, eAddNew = 2, eDelete = 3, eUpdate = 4, eFind = 5, eTransactions = 6, eMangeUsers = 7, eLogout = 8 };
enum eTransactionsMenu { eDeposit = 1, eWithdraw = 2, eTotalBalances = 3, eBackToMainMenuFromT = 4 };
enum eMangeUsersMenu { eUsersList = 1, eAddNewUser = 2, eDeleteUser = 3, eUpdateUser = 4, eFindUser = 5, eBackToMainMenuFromU = 6 };
enum ePermissions {pAll = -1, pClientsList = 1, pAddNewClients = 2, pDeleteClients = 4, pUpdateClients = 8, pFindClients = 16, pTransactions = 32, pMangeUsers = 64};

sUser CurrentUser;

string ReadString(string Message)
{
	string S;

	cout << Message;
	getline(cin >> ws, S);

	return S;
}

eMainMenu ReadMainMenuUserChoice()
{
	short Number;

	do
	{
		cout << "Choose what do you want to do? [1 to 8]: ";
		cin >> Number;

	} while (Number < 1 || Number > 8);

	return (eMainMenu)Number;
}

eTransactionsMenu ReadTransactionsMenuUserChoice()
{
	short Number;

	do
	{
		cout << "Choose what do you want to do? [1 to 4]: ";
		cin >> Number;

	} while (Number < 1 || Number > 4);

	return (eTransactionsMenu)Number;
}

eMangeUsersMenu ReadMangeUsersMenuUserChoice()
{
	short Number;

	do
	{
		cout << "Choose what do you want to do [1 to 6]: ";
		cin >> Number;

	} while (Number < 1 || Number > 6);

	return (eMangeUsersMenu)Number;
}

sClient ReadUpdateToClientData(string AccountNumber)
{
	sClient Client;

	Client.AccountNumber = AccountNumber;

	cout << "Enter client data: \n\n";

	cout << "Enter PIN code: ";
	getline(cin >> ws, Client.PINCode);

	cout << "Enter name    : ";
	getline(cin, Client.Name);

	cout << "Enter phone   : ";
	getline(cin, Client.Phone);

	cout << "Enter Balance : ";
	cin >> Client.Balance;

	return Client;
}

vector<string> SplitString(string Line, string Delim = "#//#")
{
	short Pos = 0;
	string Word = "";
	vector<string> vWords;

	while ((Pos = Line.find(Delim)) != Line.npos)
	{
		Word = Line.substr(0, Pos);

		if (Word != "")
			vWords.push_back(Word);

		Line.erase(0, Pos + Delim.length());
	}

	if (Line != "")
		vWords.push_back(Line);

	return vWords;
}

string ConvertRecordToLine(sClient Client, string Delim = "#//#")
{
	return (Client.AccountNumber + Delim + Client.PINCode + Delim + Client.Name + Delim + Client.Phone + Delim + to_string(Client.Balance));
}

string ConvertRecordToLine(sUser User, string Delim = "#//#")
{
	return User.Username + Delim + User.Password + Delim + to_string(User.Permissions);
}

sClient ConvertLineToClientRecord(string Line)
{
	vector<string> vWords = SplitString(Line);
	sClient Client;

	Client.AccountNumber = vWords[0];
	Client.PINCode = vWords[1];
	Client.Name = vWords[2];
	Client.Phone = vWords[3];
	Client.Balance = stod(vWords[4]);

	return Client;
}

sUser ConvertLineToUserRecord(string Line)
{
	vector<string> vString = SplitString(Line);
	sUser User;

	User.Username = vString[0];
	User.Password = vString[1];
	User.Permissions = stod(vString[2]);

	return User;
}

vector<sClient> LoadClientsDataFromClientsFile(string FileName)
{
	string Line;

	sClient Client;

	vector<sClient> vClients;

	fstream ClientsFile;
	ClientsFile.open(FileName, ios::in);

	if (ClientsFile.is_open())
	{
		while (getline(ClientsFile, Line))
		{
			Client = ConvertLineToClientRecord(Line);
			vClients.push_back(Client);
		}

		ClientsFile.close();
	}

	return vClients;
}

vector<sUser> LoadUsersDateFromUsersFile(string FileName)
{
	vector<sUser> vUsers;
	string Line;
	sUser User;

	fstream UsersFile;
	UsersFile.open(FileName, ios::in);

	if (UsersFile.is_open())
	{
		while (getline(UsersFile, Line))
		{
			User = ConvertLineToUserRecord(Line);
			vUsers.push_back(User);
		}

		UsersFile.close();
	}

	return vUsers;
}

bool FindClientByAccountNumber(string AccountNumber, sClient& Client, vector<sClient>& vClients)
{
	for (sClient& C : vClients)
	{
		if (AccountNumber == C.AccountNumber)
		{
			Client = C;
			return true;
		}
	}

	return false;
}

bool FindUserByUsernameAndPassword(string Username, string Password, sUser& User)
{
	vector<sUser> vUsers = LoadUsersDateFromUsersFile(UsersFileName);

	for (sUser& TempUser : vUsers)
	{
		if (TempUser.Username == Username && TempUser.Password == Password)
		{
			User = TempUser;
			return true;
		}
	}

	return false;
}

double SumOfClientsBalances(vector<sClient> vClients)
{
	double Sum = 0;

	for (sClient& Client : vClients)
	{
		Sum += Client.Balance;
	}

	return Sum;
}

void ShowAccessDeniedMessage()
{
	cout << "----------------------------------------\n";
	cout << "Access denied,\nYou don`t have permissions to do this,\nPlease contact you admin.\n";
	cout << "----------------------------------------\n";
}

bool CheckAccessToPermission(ePermissions Permission)
{
	if (CurrentUser.Permissions == ePermissions::pAll)
		return true;

	if ((Permission & CurrentUser.Permissions) == Permission)
		return true;
	else
		return false;
}

void UpdateClient(string AccountNumber, vector<sClient>& vClients)
{
	for (sClient& Client : vClients)
	{
		if (Client.AccountNumber == AccountNumber)
		{
			Client = ReadUpdateToClientData(AccountNumber);
			return;
		}
	}
}

void MarkClientForDelete(string AccountNumber, vector<sClient>& vClients)
{
	for (sClient& Client : vClients)
	{
		if (Client.AccountNumber == AccountNumber)
		{
			Client.MarkClientForDelete = true;
			break;
		}

	}
}

void MarkUserForDelete(string Username, vector<sUser>& vUsers)
{
	for (sUser& TempUser : vUsers)
	{
		if (TempUser.Username == Username)
		{
			TempUser.MarkUserForDelete = true;
			break;
		}
	}
}

void PrintClientCard(sClient Client)
{
	cout << "\nThe following are the client details: \n";
	cout << "------------------------------------\n";
	cout << "Account number: " << Client.AccountNumber << endl;
	cout << "PIN Code      : " << Client.PINCode << endl;
	cout << "Name          : " << Client.Name << endl;
	cout << "Phone         : " << Client.Phone << endl;
	cout << "Balance       : " << Client.Balance << endl;
	cout << "------------------------------------\n";
}

void PrintUserCard(sUser User)
{
	cout << "\nThe following are the user details: \n";
	cout << "------------------------------------\n";
	cout << "Username   : " << User.Username << endl;
	cout << "Password   : " << User.Password << endl;
	cout << "Permissions: " << User.Permissions << endl;
	cout << "------------------------------------\n";
}

void SaveDataLineToFile(vector<sClient>& vClients)
{
	string Line;
	fstream ClientsFile;

	ClientsFile.open(ClientsFileName, ios::out);

	if (ClientsFile.is_open())
	{
		for (sClient& C : vClients)
		{
			if (C.MarkClientForDelete == false)
			{
				Line = ConvertRecordToLine(C);
				ClientsFile << Line << endl;
			}
		}

		ClientsFile.close();
	}

}

void SaveDataLineToFile(vector<sUser>& vUsers)
{
	string Line;

	fstream UsersFile;
	UsersFile.open(UsersFileName, ios::out);

	if (UsersFile.is_open());
	{
		for (sUser& TempUser : vUsers)
		{
			if (TempUser.MarkUserForDelete == false)
			{
				Line = ConvertRecordToLine(TempUser);
				UsersFile << Line << endl;
			}
		}

		UsersFile.close();
	}
}

void DeleteClientByAccountNumber(vector<sClient>& vClients)
{
	if (!CheckAccessToPermission(ePermissions::pDeleteClients))
	{
		ShowAccessDeniedMessage();
		GoBackToMainMenuScreen();
		return;
	}

	sClient Client;
	char Confermaion;

	ShowHeader("Delete Client Screen");

	string AccountNumber = ReadString("Enter AccountNumber: ");

	if (FindClientByAccountNumber(AccountNumber, Client, vClients))
	{
		PrintClientCard(Client);

		cout << "Are you sure you want to delete this client? Y/N: ";
		cin >> Confermaion;

		if (toupper(Confermaion) == 'Y')
		{
			MarkClientForDelete(AccountNumber, vClients);
			SaveDataLineToFile(vClients);
			cout << "Client deleted successfully.\n";
		}
	}
	else
		cout << "Client with account number [" << AccountNumber << "] is not found.\n";
}

void UpdateClientByAccountNumber(vector<sClient>& vClients)
{
	if (!CheckAccessToPermission(ePermissions::pUpdateClients))
	{
		ShowAccessDeniedMessage();
		GoBackToMainMenuScreen();
		return;
	}

	sClient Client;
	char Confermation;

	ShowHeader("Update Client Info Screen");

	string AccountNumber = ReadString("Enter AccountNumber: ");

	if (FindClientByAccountNumber(AccountNumber, Client, vClients))
	{
		PrintClientCard(Client);

		cout << "Are you sure you want to update this client? Y/N: ";
		cin >> Confermation;

		if (toupper(Confermation) == 'Y')
		{
			UpdateClient(AccountNumber, vClients);
			SaveDataLineToFile(vClients);
			cout << "Clients updated successfully.\n";
		}
	}
	else
		cout << "Client with account number[" << AccountNumber << "] Is not found.\n";
}

void ShowHeader(string HeadLine)
{
	cout << "================================================================\n";
	cout << "\t\t\t" << HeadLine << "\n";
	cout << "================================================================\n";
}

void AddNewClients(vector<sClient>& vClients)
{
	if (!CheckAccessToPermission(ePermissions::pAddNewClients))
	{
		ShowAccessDeniedMessage();
		GoBackToMainMenuScreen();
		return;
	}


	sClient Client;
	char AddMore = 'Y';

	ShowHeader("Add New Clients Screen");

	while (toupper(AddMore) == 'Y')
	{
		cout << "Adding new client: \n\n";

		cout << "Enter account number: ";
		getline(cin >> ws, Client.AccountNumber);

		for (sClient& C : vClients)
		{
			if (Client.AccountNumber == C.AccountNumber)
			{
				cout << "Client with account number [" << Client.AccountNumber << "] Already exists, Enter another account number: ";
				getline(cin >> ws, Client.AccountNumber);
				cout << endl;
			}
		}

		cout << "Enter PIN code      : ";
		getline(cin, Client.PINCode);

		cout << "Enter name          : ";
		getline(cin, Client.Name);

		cout << "Enter phone         : ";
		getline(cin, Client.Phone);

		cout << "Enter balance       : ";
		cin >> Client.Balance;

		vClients.push_back(Client);
		SaveDataLineToFile(vClients);

		cout << "Client added successfully, Do you want to add more clients? Y/N: ";
		cin >> AddMore;
	}
}

short ReadPermissions()
{
	short Permissions = 0;
	char Confermation;

	cout << "\nDo you want to give full access? Y/N: ";
	cin >> Confermation;

	if (toupper(Confermation) == 'Y')
		return ePermissions::pAll;
	else
	{
		cout << "Do you want to give access to:\n";

		cout << "\nShow client list Y/N: ";
		cin >> Confermation;

		if (toupper(Confermation) == 'Y')
			Permissions += ePermissions::pClientsList;

		cout << "\nAdd new clients Y/N: ";
		cin >> Confermation;

		if (toupper(Confermation) == 'Y')
			Permissions += ePermissions::pAddNewClients;

		cout << "\nDelete clients Y/N: ";
		cin >> Confermation;

		if (toupper(Confermation) == 'Y')
			Permissions += ePermissions::pDeleteClients;

		cout << "\nUpdate clients Y/N: ";
		cin >> Confermation;

		if (toupper(Confermation) == 'Y')
			Permissions += ePermissions::pUpdateClients;

		cout << "\nFind clients Y/N: ";
		cin >> Confermation;

		if (toupper(Confermation) == 'Y')
			Permissions += ePermissions::pFindClients;

		cout << "\nTransactions Y/N: ";
		cin >> Confermation;

		if (toupper(Confermation) == 'Y')
			Permissions += ePermissions::pTransactions;

		cout << "\nMange users Y/N: ";
		cin >> Confermation;

		if (toupper(Confermation) == 'Y')
			Permissions += ePermissions::pMangeUsers;
	}

	return Permissions;
}

bool IsUserExistByUsername(string Username, sUser& User, string UsersFile)
{
	vector<sUser> vUsers = LoadUsersDateFromUsersFile(UsersFile);

	for (sUser& TempUser : vUsers)
	{
		if (TempUser.Username == Username)
		{
			User = TempUser;
			return true;
		}
	}

	return false;
}

bool IsUserExistByUsername(string Username, string UsersFile)
{
	vector<sUser> vUsers = LoadUsersDateFromUsersFile(UsersFile);

	for (sUser& TempUser : vUsers)
	{
		if (TempUser.Username == Username)
		{
			return true;
		}
	}

	return false;
}

sUser ReadUpdateToUserData(string Username)
{
	sUser User;

	User.Username = Username;

	cout << "Enter new password: ";
	getline(cin >> ws, User.Password);

	User.Permissions = ReadPermissions();

	return User;
}

sUser ReadNewUser(string UsersFile)
{
	sUser User;

	cout << "Adding new user:\n\n";

	User.Username = ReadString("Enter Username: ");

	while (IsUserExistByUsername(User.Username, UsersFile))
	{
		cout << "Uses with Username[" << User.Username << "] Is already exists, Enter another Username: ";
		getline(cin >> ws, User.Username);
	}

	cout << "Enter Password: ";
	getline(cin, User.Password);

	User.Permissions = ReadPermissions();

	return User;
}

void AddNewUser(string UsersFile)
{
	ShowHeader("Add New User Screen");

	char Confermation = 'Y';
	vector<sUser> vUsers = LoadUsersDateFromUsersFile(UsersFile);

	while (toupper(Confermation) == 'Y')
	{
		sUser User = ReadNewUser(UsersFile);
		vUsers.push_back(User);

		SaveDataLineToFile(vUsers);

		cout << "User added successfully, Do you want to add more users? Y/N: ";
		cin >> Confermation;
	}
}

void DeleteUser(string UsersFile)
{
	ShowHeader("Delete user screen");

	string Username;
	sUser User;
	vector<sUser> vUsers = LoadUsersDateFromUsersFile(UsersFile);
	char Confermation = 'N';

	Username = ReadString("Enter Username: ");

	if (Username == "Admin")
	{
		cout << "\nYou can`t delete this user.\n";
		return;
	}

	if (IsUserExistByUsername(Username, User, UsersFile))
	{
		PrintUserCard(User);

		cout << "Are you sure you want to delete this user? Y/N: ";
		cin >> Confermation;

		if (toupper(Confermation) == 'Y')
		{
			MarkUserForDelete(User.Username, vUsers);
			SaveDataLineToFile(vUsers);
			cout << "User deleted successfully.\n";
		}
	}
	else
		cout << "User with Username[" << Username << "] Not found.\n";
}

void PerformUpdateUser(string Username, string UsersFile)
{
	vector<sUser> vUsers = LoadUsersDateFromUsersFile(UsersFile);

	for (sUser& TempUser : vUsers)
	{
		if (TempUser.Username == Username)
		{
			TempUser = ReadUpdateToUserData(Username);
			SaveDataLineToFile(vUsers);
			break;
		}
	}
}

void UpdateUser(string UsersFile)
{
	ShowHeader("Update User Screen");

	sUser User;
	string Username;
	char Confermation = 'n';

	Username = ReadString("Enter Username: ");

	if (IsUserExistByUsername(Username, User, UsersFile))
	{
		PrintUserCard(User);

		cout << "\nAre you sure you want to update this user? Y/N: ";
		cin >> Confermation;

		if (toupper(Confermation) == 'Y')
		{
			PerformUpdateUser(Username, UsersFile);
		}
	}
	else
		cout << "User with Username[" << Username << "] Not found.\n";
}

void FindUser(string UsersFile)
{
	sUser User;
	string Username;

	ShowHeader("Find User Screen");

	Username = ReadString("Enter Username: ");

	if (IsUserExistByUsername(Username, User, UsersFile))
		PrintUserCard(User);
	else
		cout << "User with Username[" << Username << "] Not found.\n";
}

void FindClient(vector<sClient> vClients)
{
	if (!CheckAccessToPermission(ePermissions::pFindClients))
	{
		ShowAccessDeniedMessage();
		GoBackToMainMenuScreen();
		return;
	}

	ShowHeader("Find Client Screen");

	string AccountNumber = ReadString("Enter AccountNumber: ");
	sClient Client;

	if (FindClientByAccountNumber(AccountNumber, Client, vClients))
		PrintClientCard(Client);
	else
		cout << "Client with account number[" << AccountNumber << "] Is not found.\n";
}

void ShowClientRecord(sClient Client)
{
	cout << "| " << left << setw(15) << Client.AccountNumber;
	cout << "| " << left << setw(10) << Client.PINCode;
	cout << "| " << left << setw(50) << Client.Name;
	cout << "| " << left << setw(12) << Client.Phone;
	cout << "| " << left << setw(12) << Client.Balance;
}

void ShowUserRecord(sUser User)
{
	cout << "| " << left << setw(15) << User.Username;
	cout << "| " << left << setw(10) << User.Password;
	cout << "| " << left << setw(50) << User.Permissions;
}

void ShowClientBalanceRecord(sClient Client)
{
	cout << "| " << left << setw(15) << Client.AccountNumber;
	cout << "| " << left << setw(50) << Client.Name;
	cout << "| " << left << setw(36) << Client.Balance;
}

void ShowClientsList(vector<sClient> vClients)
{
	if (!CheckAccessToPermission(ePermissions::pClientsList))
	{
		ShowAccessDeniedMessage();
		GoBackToMainMenuScreen();
		return;
	}

	cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).\n";
	cout << "__________________________________________________________________________________________________________\n\n";
	cout << "| " << left << setw(15) << "Account Number";
	cout << "| " << left << setw(10) << "PIN Code";
	cout << "| " << left << setw(50) << "Client Name";
	cout << "| " << left << setw(12) << "Phone";
	cout << "| " << left << setw(12) << "Balance";
	cout << "\n__________________________________________________________________________________________________________\n\n";

	if (vClients.size() == 0)
		cout << "\t\t\t\t\tNo clients available in system!\n";

	for (sClient& Client : vClients)
	{
		ShowClientRecord(Client);
		cout << endl;
	}

	cout << "__________________________________________________________________________________________________________\n\n";
}

void ShowUsersList(string UsersFile)
{
	vector<sUser> vUsers = LoadUsersDateFromUsersFile(UsersFile);

	cout << "\n\t\t\t\t\tUsers List (" << vUsers.size() << ") User(s).\n";
	cout << "__________________________________________________________________________________________________________\n\n";
	cout << "| " << left << setw(15) << "Username";
	cout << "| " << left << setw(10) << "Password";
	cout << "| " << left << setw(50) << "Permissions";
	cout << "\n__________________________________________________________________________________________________________\n\n";

	if (vUsers.size() == 0)
		cout << "\t\t\t\t\tNo users available in system!\n";

	for (sUser& User : vUsers)
	{
		ShowUserRecord(User);
		cout << endl;
	}

	cout << "__________________________________________________________________________________________________________\n\n";
}

void ShowMainMenuScreen()
{
	cout << "================================================================\n";
	cout << "\t\t\tMain Menu Screen\n";
	cout << "================================================================\n";
	cout << " [1] Show clients list.\n";
	cout << " [2] Add new client.\n";
	cout << " [3] Delete client.\n";
	cout << " [4] Update client.\n";
	cout << " [5] Find client.\n";
	cout << " [6] Transactions.\n";
	cout << " [7] Mange users.\n";
	cout << " [8] Logout.\n";
	cout << "================================================================" << endl;
}

void GoBackToMainMenuScreen()
{
	cout << "\nPress any key to go back to main menu...\n";
	system("pause>0");

	StartProgram();
}

void GoBackToTransactionMenuScreen()
{
	cout << "\nPress any key to go back to transaction menu...\n";
	system("pause>0");

	PerformTransactionsProgram();
}

void GoBackToMangeUsersMenuScreen()
{
	cout << "\nPress any key to go back to mange users menu screen...\n";
	system("pause>0");

	PerformMangeUsersProgram();
}

void ShowTransactionsMenu()
{
	cout << "================================================================\n";
	cout << "\t\t    Transactions Menu Screen\n";
	cout << "================================================================\n";
	cout << " [1] Deposit.\n";
	cout << " [2] Withdraw.\n";
	cout << " [3] Total balances.\n";
	cout << " [4] Main menu.\n";
	cout << "================================================================" << endl;

}

void ShowMangeUsersMenu()
{
	cout << "================================================================\n";
	cout << "\t\t\tMange Users Menu Screen\n";
	cout << "================================================================\n";
	cout << " [1] Users list.\n";
	cout << " [2] Add new user.\n";
	cout << " [3] Delete user.\n";
	cout << " [4] Update user.\n";
	cout << " [5] Find user.\n";
	cout << " [6] Main menu.\n";
	cout << "================================================================" << endl;
}

void PerformDeposit(vector<sClient>& vClients, string AccountNumber)
{
	char Confermation;
	double DepositAmount;

	cout << "Please enter deposit amount: ";
	cin >> DepositAmount;

	cout << "\nAre you sure you want to perform this transaction? Y/N: ";
	cin >> Confermation;

	if (toupper(Confermation) == 'Y')
	{
		for (sClient& Client : vClients)
		{
			if (Client.AccountNumber == AccountNumber)
			{
				Client.Balance += DepositAmount;
				SaveDataLineToFile(vClients);
				cout << "Done successfully, New balance = " << Client.Balance << endl;
				return;
			}
		}
	}



}

void Deposit(vector<sClient>& vClients)
{
	sClient Client;

	system("cls");
	ShowHeader("Deposit screen");

	string AccountNumber = ReadString("Enter AccountNumber: ");

	while (!FindClientByAccountNumber(AccountNumber, Client, vClients))
	{
		cout << "Client with account number [" << AccountNumber << "] Does not exist.\n\n";
		AccountNumber = ReadString("Enter AccountNumber: ");
	}

	PrintClientCard(Client);
	PerformDeposit(vClients, AccountNumber);

}

void PerformWithdraw(vector<sClient>& vClients, string AccountNumber, double WithdrawAmount)
{
	char Confermation;

	cout << "\n\nAre you sure you want to perform this transaction? Y/N: ";
	cin >> Confermation;

	for (sClient& Client : vClients)
	{
		if (Client.AccountNumber == AccountNumber)
		{
			if (toupper(Confermation) == 'Y')
			{
				Client.Balance -= WithdrawAmount;
				cout << "Done successfully, New balance is: " << Client.Balance << endl;
				break;
			}

			return;
		}
	}

	SaveDataLineToFile(vClients);

}

void Withdraw(vector<sClient>& vClients)
{
	sClient Client;
	double WithdrawAmount;

	system("cls");
	ShowHeader("Withdraw screen");

	string AccountNumber = ReadString("Enter AccountNumber: ");

	while (!FindClientByAccountNumber(AccountNumber, Client, vClients))
	{
		cout << "Client with account number [" << AccountNumber << "] Does not exist.\n\n";
		AccountNumber = ReadString("Enter AccountNumber: ");
	}

	PrintClientCard(Client);

	cout << "Please enter withdraw amount: ";
	cin >> WithdrawAmount;

	while (WithdrawAmount > Client.Balance)
	{
		cout << "\nAmount exceeds the balance, You can withdraw up to : " << Client.Balance << endl;
		cout << "Please enter another amount: ";
		cin >> WithdrawAmount;
	}


	PerformWithdraw(vClients, AccountNumber, WithdrawAmount);

}

void TotalBalances(vector<sClient> vClients)
{
	system("cls");
	cout << "\n\t\t\t\t\tBalances List (" << vClients.size() << ") Client(s).\n";
	cout << "__________________________________________________________________________________________________________\n\n";
	cout << "| " << left << setw(15) << "Account Number";
	cout << "| " << left << setw(50) << "Client Name";
	cout << "| " << left << setw(36) << "Balance";
	cout << "\n__________________________________________________________________________________________________________\n\n";

	if (vClients.size() == 0)
		cout << "\t\t\t\t\tNo clients available in system!\n";

	for (sClient& Client : vClients)
	{
		ShowClientBalanceRecord(Client);
		cout << endl;
	}

	cout << "\n__________________________________________________________________________________________________________\n\n";

	cout << "\t\t\t\t\tTotal balances = " << SumOfClientsBalances(vClients) << endl;
}

void PerformTransactionsProgram()
{
	system("cls");

	if (!CheckAccessToPermission(ePermissions::pTransactions))
	{
		ShowAccessDeniedMessage();
		GoBackToMainMenuScreen();
		return;
	}

	ShowTransactionsMenu();

	vector<sClient> vClients;

	eTransactionsMenu TransactionsMenu = ReadTransactionsMenuUserChoice();

	switch (TransactionsMenu)
	{
	case ::eDeposit:
		vClients = LoadClientsDataFromClientsFile(ClientsFileName);
		Deposit(vClients);
		GoBackToTransactionMenuScreen();
		break;

	case ::eWithdraw:
		vClients = LoadClientsDataFromClientsFile(ClientsFileName);
		Withdraw(vClients);
		GoBackToTransactionMenuScreen();
		break;

	case ::eTotalBalances:
		vClients = LoadClientsDataFromClientsFile(ClientsFileName);
		TotalBalances(vClients);
		GoBackToTransactionMenuScreen();
		break;

	case ::eBackToMainMenuFromT:
		StartProgram();
		break;
	}
}

void PerformMangeUsersProgram()
{
	system("cls");

	if (!CheckAccessToPermission(ePermissions::pMangeUsers))
	{
		ShowAccessDeniedMessage();
		GoBackToMainMenuScreen();
		return;
	}

	ShowMangeUsersMenu();

	eMangeUsersMenu MangeUsersMenu = ReadMangeUsersMenuUserChoice();

	switch (MangeUsersMenu)
	{
	case ::eUsersList:
		system("cls");
		ShowUsersList(UsersFileName);
		GoBackToMangeUsersMenuScreen();
		break;
	case ::eAddNewUser:
		system("cls");
		AddNewUser(UsersFileName);
		GoBackToMangeUsersMenuScreen();
		break;
	case ::eDeleteUser:
		system("cls");
		DeleteUser(UsersFileName);
		GoBackToMangeUsersMenuScreen();
		break;
	case ::eUpdateUser:
		system("cls");
		UpdateUser(UsersFileName);
		GoBackToMangeUsersMenuScreen();
		break;
	case ::eFindUser:
		system("cls");
		FindUser(UsersFileName);
		GoBackToMangeUsersMenuScreen();
		break;
	case ::eBackToMainMenuFromU:
		StartProgram();
		break;
	}
}

void StartProgram()
{
	vector<sClient> vClients;

	system("cls");

	ShowMainMenuScreen();

	eMainMenu MainMenuOptions = ReadMainMenuUserChoice();

	switch (MainMenuOptions)
	{
	case ::eShowList:
		vClients = LoadClientsDataFromClientsFile(ClientsFileName);
		system("cls");
		ShowClientsList(vClients);
		GoBackToMainMenuScreen();
		break;

	case ::eAddNew:
		vClients = LoadClientsDataFromClientsFile(ClientsFileName);
		system("cls");
		AddNewClients(vClients);
		GoBackToMainMenuScreen();
		break;

	case ::eDelete:
		vClients = LoadClientsDataFromClientsFile(ClientsFileName);
		system("cls");
		DeleteClientByAccountNumber(vClients);
		GoBackToMainMenuScreen();
		break;

	case ::eUpdate:
		vClients = LoadClientsDataFromClientsFile(ClientsFileName);
		system("cls");
		UpdateClientByAccountNumber(vClients);
		GoBackToMainMenuScreen();
		break;

	case ::eFind:
		vClients = LoadClientsDataFromClientsFile(ClientsFileName);
		system("cls");
		FindClient(vClients);
		GoBackToMainMenuScreen();
		break;
	case ::eTransactions:
		PerformTransactionsProgram();
		break;

	case ::eMangeUsers:
		PerformMangeUsersProgram();
		break;

	case ::eLogout:
		system("cls");
		Login();
		break;
	}
}

void Login()
{
	ShowHeader("Login Screen");
	string Username, Password;

	Username = ReadString("Enter Username: ");
	Password = ReadString("Enter Password: ");

	while (!FindUserByUsernameAndPassword(Username, Password, CurrentUser))
	{
		system("cls");
		ShowHeader("Login Screen");

		cout << "Invalid Username/Password! \n";

		Username = ReadString("Enter Username: ");
		Password = ReadString("Enter Password: ");
	}

	StartProgram();
}

int main()
{
	Login();
}