#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

class BankAccount
{
private:
    static int nextAccountNumber;

public:
    int accountNumber;
    string name;
    double balance;

    BankAccount() {}

    BankAccount(string n, double bal)
    {
        accountNumber = nextAccountNumber++;
        name = n;
        balance = bal;
    }

    static void setNextAccountNumber(int num)
    {
        nextAccountNumber = num;
    }

    static int getNextAccountNumber()
    {
        return nextAccountNumber;
    }

    void display() const
    {
        cout << "Account Number : " << accountNumber << endl;
        cout << "Name : " << name << endl;
        cout << "Balance : ₹" << balance << endl;
    }
};

int BankAccount::nextAccountNumber = 1001;
vector<BankAccount> accounts;

void saveToFile()
{
    ofstream outfile("accounts.txt");
    outfile << BankAccount::getNextAccountNumber() << endl;
    for (const auto &acc : accounts)
    {
        outfile << acc.accountNumber << " "
                << acc.name << " "
                << acc.balance << endl;
    }
    outfile.close();
}

void loadFromFile()
{
    fstream inFile("accounts.txt");
    if (!inFile)
        return;

    accounts.clear();
    int nextAcc;
    inFile >> nextAcc;
    BankAccount::setNextAccountNumber(nextAcc);
    BankAccount acc;
    while (inFile >> acc.accountNumber >> acc.name >> acc.balance)
    {
        accounts.push_back(acc);
    }
    inFile.close();
}

int findAcc(int accNo)
{
    for (int i = 0; i < accounts.size(); i++)
    {
        if (accounts[i].accountNumber == accNo)
        {
            return i;
        }
    }
    return -1;
}

void createAccount()
{
    string name;
    double initialDeposit;

    cout << "Enter Name : ";
    cin >> name;

    cout << "Enter Initial Deposit: ";
    cin >> initialDeposit;

    BankAccount newAcc(name, initialDeposit);
    accounts.push_back(newAcc);

    saveToFile();

    cout << "Account created successfully!\n";
    cout << "Account Number: " << newAcc.accountNumber << endl;
    cout << "Name: " << newAcc.name << endl;
    cout << "Balance: " << newAcc.balance << endl;
}

void deposit()
{
    int accNo;
    cout << "Enter the Account Number: ";
    cin >> accNo;

    int index = findAcc(accNo);
    if (index == -1)
    {
        cout << "Account not found!" << endl;
        return;
    }

    int amt;
    cout << "Enter the amount to be deposited: ";
    cin >> amt;

    accounts[index].balance += amt;

    saveToFile();

    cout << "Deposit successful!\n";
}

void withdraw()
{
    int accNo;
    cout << "Enter the Account Number: ";
    cin >> accNo;

    int index = findAcc(accNo);
    if (index == -1)
    {
        cout << "Account not found!" << endl;
        return;
    }

    int amt;
    cout << "Enter the amount to be withdrawn: ";
    cin >> amt;

    if (amt > accounts[index].balance)
    {
        cout << "Insufficient balance!\n";
        return;
    }

    accounts[index].balance -= amt;

    saveToFile();

    cout << "Withdrawal successful!\n";
}

void checkBalance()
{
    int accNo;
    cout << "Enter the Account Number: ";
    cin >> accNo;

    int index = findAcc(accNo);
    if (index == -1)
    {
        cout << "Account not found!" << endl;
        return;
    }

    accounts[index].display();
}

void closeAccount()
{
    int accNo;
    cout << "Enter the Account Number: ";
    cin >> accNo;

    int index = findAcc(accNo);
    if (index == -1)
    {
        cout << "Account not found!" << endl;
        return;
    }

    accounts.erase(accounts.begin() + index);
    cout << "Account closed successfully!\n";
}

int main()
{
    loadFromFile();
    int choice;
    do
    {
        cout << "\n===== BANK MANAGEMENT SYSTEM =====\n";
        cout << "1. Create Account\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Check Balance\n";
        cout << "5. Close Account\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            createAccount();
            break;
        case 2:
            deposit();
            break;
        case 3:
            withdraw();
            break;
        case 4:
            checkBalance();
            break;
        case 5:
            closeAccount();
            break;
        case 6:
            saveToFile();
            cout << "Exiting... Data saved.\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 6);

    return 0;
}