#include <iostream>
#include<string>
#include<vector>
#include<fstream>

using namespace std;

const string ClientsFileName = "Clients.txt";
enum enMainMenuOptions { eQuickWithdraw = 1, eNormalWithdraw = 2, eDeposit = 3, eCheckBalance = 4, eLogout = 5 };
void ShowMainMenu();
void Login();
struct sClient
{

    string Name, AccountNumber, Phone, PinCode;
    double AccountBalance;
    bool MarkForDelete = false;


};
sClient CurrentClient;


vector<string> SplitString(string S1, string Delim)
{
    vector<string> vString;
    short pos = 0;
    string sWord;

    while ((pos = S1.find(Delim)) != string::npos)
    {
        sWord = S1.substr(0, pos);

        if (sWord != "")
            vString.push_back(sWord);

        S1.erase(0, pos + Delim.length());
    }

    if (S1 != "")
        vString.push_back(S1);

    return vString;
}
sClient ConvertLineToRecord(string Line, string Seperator = "#//#")
{
    sClient Client;

    vector<string> vClientData;

    vClientData = SplitString(Line, Seperator);

    Client.AccountNumber = vClientData[0];
    Client.PinCode = vClientData[1];
    Client.Name = vClientData[2];
    Client.Phone = vClientData[3];
    Client.AccountBalance = stod(vClientData[4]);

    return Client;

}
vector<sClient> LoadCleintsDataFromFile(string FileName)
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
            Client = ConvertLineToRecord(Line);
            vClients.push_back(Client);
        }

        MyFile.close();
    }

    return vClients;
}

sClient ReadClient()
{
    sClient Client;
    cout << "Enter account number? ";
    getline(cin >> ws, Client.AccountNumber);
    
    cout << "Enter pincode? ";
    getline(cin >> ws, Client.PinCode);

    return Client;

}
bool FindClient(string AccountNumber, string PinCode, vector<sClient> vClients,sClient& Client)
{
    for (sClient C : vClients)
    {
        if ((C.AccountNumber == AccountNumber) && (C.PinCode == PinCode))
        {
            Client = C;
            return true;
        }
    }

    return false;
}

void UpdateClientBalanceAmount(string AccountNumber, double Amount, vector<sClient>& vClients)
{

    for (sClient& C : vClients)
    {
        if (C.AccountNumber == AccountNumber)
        {
            C.AccountBalance = C.AccountBalance + Amount;
            break;
        }

    }

}
string ConvertRecordToLine(sClient Client, string Seperator = "#//#")
{
    string stClientRecord = "";

    stClientRecord += Client.AccountNumber + Seperator;
    stClientRecord += Client.PinCode + Seperator;
    stClientRecord += Client.Name + Seperator;
    stClientRecord += Client.Phone + Seperator;
    stClientRecord += to_string(Client.AccountBalance);

    return stClientRecord;

}
vector<sClient> SaveCleintsDataToFile(string FileName, vector<sClient> vClients)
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
                DataLine = ConvertRecordToLine(C);
                MyFile << DataLine << endl;
            }
        }

        MyFile.close();
    }
    return vClients;
}
void CheckAmountexceedsBalance(int Amount)
{
    if (Amount > CurrentClient.AccountBalance)
    {
        cout << "\nThe amount exceeds your balance,make another choice.\n";
        system("pause");
        return;
    }

    vector<sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);

    char Answer;
    cout << "\n\nAre your sure you want to perform this transaction? y/n? ";
    cin >> Answer;

    if (Answer == 'y' || Answer == 'Y')
    {
        CurrentClient.AccountBalance -= Amount;

        UpdateClientBalanceAmount(CurrentClient.AccountNumber, Amount * -1, vClients);
        SaveCleintsDataToFile(ClientsFileName, vClients);

        cout << "\nDone successfully. New balance is : " << CurrentClient.AccountBalance << endl;

        cout << "\nPress any key to go back...\n";
        system("pause");
    }

}
short QuickWithdrawMenu()
{
    cout << "\t[1] 20\t\t\t[2] 50\n";
    cout << "\t[3] 100\t\t\t[4] 200\n";
    cout << "\t[5] 400\t\t\t[6] 600\n";
    cout << "\t[7] 800\t\t\t[8] 1000\n";
    cout << "\t[9] Exit\n";
    cout << "=================================================\n";
    cout << "Your balance is: " << CurrentClient.AccountBalance << "\n";

    short Option;
    cout << "Choose what to withdraw from[1-9]? ";
    cin >> Option;

    switch (Option)
    {
    case 1: return 20;
    case 2: return 50;
    case 3: return 100;
    case 4: return 200;
    case 5: return 400;
    case 6: return 600;
    case 7: return 800;
    case 8: return 1000;
    case 9: return 0;
    default: return -1;
    }
}
void QuickWithdrawPage()
{
    system("cls");
    cout << "=================================================\n";
    cout << "\t\tQuick Withdraw \n";
    cout << "=================================================\n";
    
    short Amount = QuickWithdrawMenu();

    if (Amount == 0)
        return;

    if (Amount == -1)
    {
        cout << "\nInvalid choice!\n";
        system("pause");
        return;
    }


    CheckAmountexceedsBalance(Amount);
    

}


void NormalWithdrawPage()
{
    system("cls");
    cout << "=================================================\n";
    cout << "\t\tNormal Withdraw Screen\n";
    cout << "=================================================";

    int Amount;
    do
    {
        cout << "\n\nEnter an amount multiple of 5's ? ";
        cin >> Amount;


    } while (Amount <= 0 || Amount % 5 != 0);

    CheckAmountexceedsBalance(Amount);


}

void DepositPage()
{
    system("cls");
    cout << "=================================================\n";
    cout << "\t\tDeposit Screen\n";
    cout << "=================================================";

    int Amount;
    char Answer;

    cout << "\n\nEnter a positive deposit amount ? ";
    cin >> Amount;

    if (Amount <= 0)
    {
        cout << "\nInvalid amount!\n";
        system("pause");
        return;
    }
        

    cout << "\n\nAre you aure you want to perform this transaction? y/n? ";
    cin >> Answer;

    vector<sClient>vClients = LoadCleintsDataFromFile(ClientsFileName);

    if (Answer == 'y' || Answer == 'Y')
    {
        CurrentClient.AccountBalance += Amount;
        UpdateClientBalanceAmount(CurrentClient.AccountNumber, Amount, vClients);
        SaveCleintsDataToFile(ClientsFileName, vClients);

        cout << "\n\nDone successfully. New balance is: " << CurrentClient.AccountBalance << endl;

        cout << "\nPress any key to go back...\n";
        system("pause");

    }
}
void CheckBalancePage()
{
    system("cls");
    cout << "=================================================\n";
    cout << "\t\tCheck Balance Screen\n";
    cout << "=================================================\n";

    cout << "Your balance is: " << CurrentClient.AccountBalance << "\n\n\n\n";

    cout << "Press any key to go back...\n";
    system("pause");

}

void MainMenuOptions(short Option)
{

    enMainMenuOptions Selected = enMainMenuOptions(Option);

    switch (Selected)
    {
    case enMainMenuOptions::eQuickWithdraw:
        QuickWithdrawPage();
        ShowMainMenu();
        break;

    case enMainMenuOptions::eNormalWithdraw:
        NormalWithdrawPage();
        ShowMainMenu();
        break;

    case enMainMenuOptions::eDeposit:
        DepositPage();
        ShowMainMenu();
        break;
    case enMainMenuOptions::eCheckBalance:
        CheckBalancePage();
        ShowMainMenu();
        
        break;
    case enMainMenuOptions::eLogout:
        Login();
        break;
    default:
        cout << "\nInvalid option!\n";
        system("pause");
        ShowMainMenu();
        break;
    }


}
void ShowMainMenu()
{
    system("cls");
    cout << "=================================================\n";
    cout << "\t\tATM Main Menu Screen\n";
    cout << "=================================================\n";
    cout << "\t\t[1] Quick Withdraw.\n";
    cout << "\t\t[2] Normal Withdraw.\n";
    cout << "\t\t[3] Deposit.\n";
    cout << "\t\t[4] Check Balance.\n";
    cout << "\t\t[5] Logout.\n";
    cout << "=================================================\n";

    short Option;

    cout << "Choose what do you want to do? [1-5]? ";
    cin >> Option;

    MainMenuOptions(Option);


}
void Login()
{
    system("cls");
    cout << "------------------------------------------------\n";
    cout << "\tLogin Screen\n";
    cout << "------------------------------------------------\n\n";

    sClient Client = ReadClient();
    vector<sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);

    while (!FindClient(Client.AccountNumber, Client.PinCode, vClients, CurrentClient))
    {
        system("cls");
        cout << "------------------------------------------------\n";
        cout << "\tLogin Screen\n";
        cout << "------------------------------------------------\n";

        cout << "Invalid Account Number/Pincode!\n";
        Client = ReadClient();

    }

    ShowMainMenu();

}


int main()
{

    Login();



    return 0;
}
