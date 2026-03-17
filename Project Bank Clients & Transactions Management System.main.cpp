#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <iomanip>

using namespace std;

const string ClientsFileName = "Clients.txt";

void ShowMainMenue();
void ShowTransactionsMenue();

struct sClient
{
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	double AccountBalance;
	bool MarkForDelete = false;
};
vector <string> SplitString(string S1, string Delim)
{
	vector <string> vString;
	short pos = 0;
	string sWord;

	while ((pos = S1.find(Delim)) != std::string::npos)
	{
		sWord = S1.substr(0, pos);

		if (sWord != "")
		{
			vString.push_back(sWord);
		}
		S1.erase(0, pos + Delim.length());
	}
	if (S1 != "")
	{
		vString.push_back(S1);
	}
	return vString;
}
sClient ConvertLinetoRecord(string Line, string Seperator = "#//#")
{
	sClient Client;
	vector <string> vClientData;
	vClientData = SplitString(Line, Seperator);

	Client.AccountNumber = vClientData[0];
	Client.PinCode = vClientData[1];
	Client.Name = vClientData[2];
	Client.Phone = vClientData[3];
	Client.AccountBalance = stod(vClientData[4]);

	return Client;
}
string ConvertRecordtoLine(sClient Client, string Seperator = "#//#")
{
	string stClientRecord = "";
	stClientRecord += Client.AccountNumber + Seperator;
	stClientRecord += Client.PinCode + Seperator;
	stClientRecord += Client.Name + Seperator;
	stClientRecord += Client.Phone + Seperator;
	stClientRecord += to_string(Client.AccountBalance);

	return stClientRecord;
}
bool ClientExistsByAccountNumber(string AccountNumber, string FileName)
{
	vector <sClient> vClient;
	fstream MyFile;
	MyFile.open(FileName, ios::in);

	if (MyFile.is_open())
	{
		string Line;
		sClient Client;

		while (getline(MyFile, Line))
		{
			Client = ConvertLinetoRecord(Line);
			if (Client.AccountNumber == AccountNumber)
			{
				MyFile.close();
				return true;
			}
			vClient.push_back(Client);
		}
		MyFile.close();
	}
	return false;
}
sClient ReadNewClient()
{
	sClient Client;
	cout << "Enter Account Number?";

	getline(cin >> ws, Client.AccountNumber);

	while (ClientExistsByAccountNumber(Client.AccountNumber, ClientsFileName))
	{
		cout << "\nClient with [" << Client.AccountNumber << "] already exists, Enter another Account Number?";
		getline(cin >> ws, Client.AccountNumber);
	}
	cout << "Enter PinCode?";
	getline(cin, Client.PinCode);

	cout << "Enter Name?";
	getline(cin, Client.Name);

	cout << "Enter Phone?";
	getline(cin, Client.Phone);

	cout << "Enter AccountBalance?";
	cin >> Client.AccountBalance;

	return Client;
}
vector <sClient> LoadClientDataFromFile(string FileName)
{
	vector <sClient> vClients;
	fstream MyFile;
	MyFile.open(FileName, ios::in);

	if (MyFile.is_open())
	{
		string Line;
		sClient Client;

		while (getline(MyFile, Line))
		{
			Client = ConvertLinetoRecord(Line);
			vClients.push_back(Client);
		}
		MyFile.close();
	}
	return vClients;
}
void PrintClientRecordLine(sClient Client)
{
	cout << "| " << setw(15) << left << Client.AccountNumber;
	cout << "| " << setw(10) << left << Client.PinCode;
	cout << "| " << setw(40) << left << Client.Name;
	cout << "| " << setw(12) << left << Client.Phone;
	cout << "| " << setw(12) << left << Client.AccountBalance;
}
void PrintClientRecordBalanceLine(sClient Client)
{
	cout << "| " << setw(15) << left << Client.AccountNumber;
	cout << "| " << setw(40) << left << Client.Name;
	cout << "| " << setw(12) << left << Client.AccountBalance;
}
void ShowAllClientsScrean()
{
	vector <sClient> vClients = LoadClientDataFromFile(ClientsFileName);

	cout << "\n\t\t\t\t\t\tClient List (" << vClients.size() << ") Client(s)";

	cout << "\n----------------------------------------------------------------";
	cout << "-------------------------------------------------------\n" << endl;

	cout << "| " << left << setw(12) << "Account Number";
	cout << "| " << left << setw(10) << "PinCode";
	cout << "| " << left << setw(40) << "Name";
	cout << "| " << left << setw(12) << "Phone";
	cout << "| " << left << setw(12) << "Balance";

	cout << "\n----------------------------------------------------------------";
	cout << "-------------------------------------------------------\n" << endl;

	if (vClients.size() == 0)
		cout << "\t\t\t\tNo Clients Available in the System";
	else
		for (sClient Client : vClients)
		{
			PrintClientRecordLine(Client);
			cout << endl;
		}
	cout << "\n----------------------------------------------------------------";
	cout << "-------------------------------------------------------\n" << endl;

}
void ShowToTotalBalances()
{
	vector <sClient> vClients = LoadClientDataFromFile(ClientsFileName);
	cout << "\n\t\t\t\t\t\tClient List (" << vClients.size() << "( Client(s)";

	cout << "\n----------------------------------------------------------------";
	cout << "-------------------------------------------------------\n" << endl;

	cout << "| " << left << setw(15) << "AccountNumber";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Balance";
	cout << "\n----------------------------------------------------------------";
	cout << "-------------------------------------------------------\n" << endl;

	double TotalBalance = 0;

	if (vClients.size() == 0)
		cout << "\t\t\t\tNo Available in the system!";
	else

		for (sClient Client : vClients)
		{
			PrintClientRecordBalanceLine(Client);
			TotalBalance += Client.AccountBalance;

			cout << endl;
		}
	cout << "\n----------------------------------------------------------------";
	cout << "-------------------------------------------------------\n" << endl;
	cout << "\t\t\t\t   Total Balances" << TotalBalance;
}
void PrintClientCard(sClient Client)
{
	cout << "\nThe following are the client details:\n";
	cout << "----------------------------------------";
	cout << "\nAccount Number:" << Client.AccountNumber;
	cout << "\nPin Code:" << Client.PinCode;
	cout << "\nName:" << Client.Name;
	cout << "\nPhone:" << Client.Phone;
	cout << "\nAccount Balance:" << Client.AccountBalance;
	cout << "\n----------------------------------------\n";
}
bool FindClientByAccountNumber(string AccountNumber, vector <sClient> vClients, sClient& Client)
{
	for (sClient C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			Client = C;
			return true;
		}
	}
	return false;
}
sClient ChangeClientRecord(string AccountNumber)
{
	sClient Client;

	Client.AccountNumber = AccountNumber;

	cout << "\nEnter PinCode?";
	getline(cin >> ws, Client.PinCode);

	cout << "\nEnter Name?";
	getline(cin, Client.Name);

	cout << "\nEnter Phone?";
	getline(cin, Client.Phone);

	cout << "\nEnter AccountBalance?";
	cin >> Client.AccountBalance;

	return Client;
}
bool MarkClientForDeleteByAccountNumber(string AccountNumber, vector <sClient>& vClients)
{
	for (sClient& C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			C.MarkForDelete = true;
			return true;
		}
	}
	return false;
}
vector <sClient> SaveClientsByAccountNumber(string FileName, vector <sClient>& vClients)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out);

	string DataLine;

	if (MyFile.is_open())
	{
		for (sClient C : vClients)
		{
			if (C.MarkForDelete == false)
			{
				DataLine = ConvertRecordtoLine(C);
				MyFile << DataLine << endl;
			}
		}
		MyFile.close();
	}
	return vClients;
}
void AddDataLineToFile(string FileName, string stDataLine)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out | ios::app);

	if (MyFile.is_open())
	{
		MyFile << stDataLine << endl;
		MyFile.close();
	}
}
void AddNewClient()
{
	sClient Client;
	Client = ReadNewClient();
	AddDataLineToFile(ClientsFileName, ConvertRecordtoLine(Client));
}
void AddNewClients()
{
	char AddMore = 'n';
	do
	{
		cout << "Adding New Client:\n\n";

		AddNewClient();
		cout << "\nClient Added Successfully, do you want to add more Clients? y/n?";
		cin >> AddMore;
	} while (toupper(AddMore) == 'Y');
}
bool DeleteClientByAccountNumber(string AccountNumber, vector <sClient>& vClients)
{
	sClient Client;
	char Answer = 'n';

	if (FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		PrintClientCard(Client);

		cout << "Are sure you want delete this client? y/n?";

		cin >> Answer;
		if (Answer == 'Y' || Answer == 'y')
		{
			MarkClientForDeleteByAccountNumber(AccountNumber, vClients);
			SaveClientsByAccountNumber(ClientsFileName, vClients);

			vClients = LoadClientDataFromFile(ClientsFileName);

			cout << "\n\nClient Deleted Successfully.";
			return true;
		}
		else
		{
			cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
			return false;
		}
	}
}
bool UpdateClientByAccountNumber(string AccountNumber, vector <sClient>& vClients)
{
	sClient Client;
	char Answer = 'n';

	if (FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		PrintClientCard(Client);

		cout << "Are you sure you want updata this Client? y/n ?";

		cin >> Answer;
		if (Answer == 'Y' || Answer == 'y')
		{
			SaveClientsByAccountNumber(ClientsFileName, vClients);

			cout << "\n\nClient Update Success";
			return true;
		}
	}
	else
	{
		cout << "\nClient whit Account Number(" << AccountNumber << ")is Not Found";
		return false;
	}
}
bool DepositBalanceToClientByAccountNumber(string AccountNumber, double Amount, vector <sClient>& vClients)
{
	char Answer = 'n';

	cout << "Are you sure you want perfrom this transaction? y/n ?";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
	{
		for (sClient& C : vClients)
		{
			if (C.AccountNumber == AccountNumber)
			{
				C.AccountBalance += Amount;
				SaveClientsByAccountNumber(ClientsFileName, vClients);
				cout << "\n\nDone Successfully. New balance is:" << C.AccountBalance;

				return true;
			}
		}
		return false;
	}
}
string ReadClientAccountNumber()
{
	string AccountNumber = "";

	cout << "\nPlease Enter AccountNumber? ";
	cin >> AccountNumber;
	return AccountNumber;
}
void ShowDeleteClientScrean()
{
	cout << "\n----------------------------------------\n";
	cout << "\tDelete Client Screan";
	cout << "\n----------------------------------------\n";

	vector <sClient> vClients = LoadClientDataFromFile(ClientsFileName);
	string AccountNumber = ReadClientAccountNumber();
	DeleteClientByAccountNumber(AccountNumber, vClients);
}
void ShowUpdateClientAccountNumber()
{
	cout << "\n----------------------------------------\n";
	cout << "\tUpdate Client Screan";
	cout << "\n----------------------------------------\n";

	vector <sClient> vClient = LoadClientDataFromFile(ClientsFileName);
	string AccountNumber = ReadClientAccountNumber();
	UpdateClientByAccountNumber(AccountNumber, vClient);
}
void ShowAddNewClientsScrean()
{
	cout << "\n----------------------------------------\n";
	cout << "\tAdd New Clients Screan";
	cout << "\n----------------------------------------\n";

	AddNewClients();
}
void ShowFindClientScrean()
{
	cout << "\n----------------------------------------\n";
	cout << "\tFind Client Screan";
	cout << "\n----------------------------------------\n";

	vector <sClient> vClients = LoadClientDataFromFile(ClientsFileName);
	sClient Client;
	string AccountNumber = ReadClientAccountNumber();
	if (FindClientByAccountNumber(AccountNumber, vClients, Client))
		PrintClientCard(Client);
	else
		cout << "\nClient with Account Number [" << AccountNumber << "]is Not Found!";
}
void ShowEndScrean()
{
	cout << "\n----------------------------------------\n";
	cout << "\tProgram Ends :-)";
	cout << "\n----------------------------------------\n";
}
void ShowDepositScrean()
{
	cout << "\n----------------------------------------\n";
	cout << "\tDeposit Screan";
	cout << "\n----------------------------------------\n";

	sClient Client;

	vector <sClient> vClients = LoadClientDataFromFile(ClientsFileName);
	string AccountNumber = ReadClientAccountNumber();

	while (!FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		cout << "\nClient with [" << AccountNumber << "] does not exist.\n";
		AccountNumber = ReadClientAccountNumber();
	}

	PrintClientCard(Client);

	double Amount = 0;
	cout << "\nplease enter deposit amount?";
	cin >> Amount;

	DepositBalanceToClientByAccountNumber(AccountNumber, Amount, vClients);
}
void ShowWithdrawScrean()
{
	cout << "\n----------------------------------------\n";
	cout << "\tWithdraw Screan";
	cout << "\n----------------------------------------\n";

	sClient Client;

	vector <sClient> vClients = LoadClientDataFromFile(ClientsFileName);
	string AccountNumber = ReadClientAccountNumber();

	while (!FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		cout << "\nClient with [" << AccountNumber << "] dose not exist.\n";
		AccountNumber = ReadClientAccountNumber();
	}

	PrintClientCard(Client);

	double Amount = 0;
	cout << "Please enter Withdraw Amount?";
	cin >> Amount;

	while (Amount > Client.AccountBalance)
	{
		cout << "\nAmount Exceeds the balance, you can withdraw up to:" << Client.AccountBalance << endl;
		cout << "Please enter another amount?";
		cin >> Amount;
	}

	DepositBalanceToClientByAccountNumber(AccountNumber, Amount * -1, vClients);
}
void ShowToTotalBalanceScrean()
{
	ShowToTotalBalances();
}
enum enTransactionsMenueOptions
{
	eDeposit = 1, eWithdraw = 2,
	eShowToTotalBalance = 3, eShowMainMenue = 4
};
enum enMainMenueOptions
{
	eListClients = 1, eAddNewClient = 2,
	eDeleteClient = 3, eUpdateClient = 4,
	eFindClient = 5, eShowTransactionMenue = 6,
	eExit
};
void GoBackToMainMenue()
{
	cout << "\n\nPress any key to go back to Main Menue...";
	system("pause>0");
	ShowMainMenue();
}
void GoBackToTransactionMenue()
{
	cout << "\n\nPress any key to go back to Transaction Menue...";
	system("pause>0");
	ShowTransactionsMenue();
}
short ReadTransactionsMenueOption()
{
	cout << "Choose what do you want to do? [1 to 4]?";
	short Choice = 0;
	cin >> Choice;
	return Choice;
}
void PerformTransactionsMenueOptions(enTransactionsMenueOptions TransactionMenueOptions)
{
	switch (TransactionMenueOptions)
	{
	case enTransactionsMenueOptions::eDeposit:
	{
		system("cls");
		ShowDepositScrean();
		GoBackToTransactionMenue();
		break;
	}
	case enTransactionsMenueOptions::eWithdraw:
	{
		system("cls");
		ShowWithdrawScrean();
		GoBackToTransactionMenue();
		break;
	}
	case enTransactionsMenueOptions::eShowToTotalBalance:
	{
		system("cls");
		ShowToTotalBalanceScrean();
		GoBackToTransactionMenue();
		break;
	}
	case enTransactionsMenueOptions::eShowMainMenue:
	{
		ShowMainMenue();
	}
	}
}
void ShowTransactionsMenue()
{
	system("cls");
	cout << "\n==================================================\n";
	cout << "\t\tTransaction Menue Screan";
	cout << "\n==================================================\n";
	cout << "\t[1] Deposit.\n";
	cout << "\t[2] Withdraw.\n";
	cout << "\t[3] Total Balance.\n";
	cout << "\t[4] Main Menue.\n";
	cout << "==================================================\n";

	PerformTransactionsMenueOptions((enTransactionsMenueOptions)ReadTransactionsMenueOption());
}
short ReadMainMenueOption()
{
	cout << "Choose what do you want to do [1 to 7]?";
	short Choice = 0;
	cin >> Choice;
	return Choice;
}
void PerFormMainMenueOptions(enMainMenueOptions MainMenueOptions)
{
	switch (MainMenueOptions)
	{
	case enMainMenueOptions::eListClients:
	{
		system("cls");
		ShowAllClientsScrean();
		GoBackToMainMenue();
		break;
	}
	case enMainMenueOptions::eAddNewClient:
		system("cls");
		ShowAddNewClientsScrean();
		GoBackToMainMenue();
		break;

	case enMainMenueOptions::eDeleteClient:
		system("cls");
		ShowDeleteClientScrean();
		GoBackToMainMenue();
		break;

	case enMainMenueOptions::eUpdateClient:
		system("cls");
		ShowUpdateClientAccountNumber();
		GoBackToMainMenue();
		break;

	case enMainMenueOptions::eFindClient:
		system("cls");
		ShowFindClientScrean();
		GoBackToMainMenue();
		break;

	case enMainMenueOptions::eShowTransactionMenue:
		system("cls");
		ShowTransactionsMenue();
		break;

	case enMainMenueOptions::eExit:
		system("cls");
		ShowEndScrean();
		break;

	}
}
void ShowMainMenue()
{
	system("cls");
	cout << "==================================================\n";
	cout << "\t\tMain Menue Screan\n";
	cout << "==================================================\n";
	cout << "\t[1] Show Client List.\n";
	cout << "\t[2] Add New Client.\n";
	cout << "\t[3] Delete Client.\n";
	cout << "\t[4] Update Client Info.\n";
	cout << "\t[5] Find Client.\n";
	cout << "\t[6] Transaction.\n";
	cout << "\t[7] Exit.\n";
	cout << "==================================================\n";

	PerFormMainMenueOptions((enMainMenueOptions)ReadMainMenueOption());
}
int main()
{
	ShowMainMenue();
	system("pause>0");
	return 0;
}
