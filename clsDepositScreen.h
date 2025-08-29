#pragma once
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

class clsDepositScreen :
    protected clsScreen
{
private:

    static void _PrintClient(clsBankClient Client)
    {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFirst Name  : " << Client.FirstName;
        cout << "\nLast Name   : " << Client.LastName;
        cout << "\nFull Name   : " << Client.FullName();
        cout << "\nEmail       : " << Client.Email;
        cout << "\nPhone       : " << Client.Phone;
        cout << "\nAcc. Number : " << Client.AccountNumber();
        cout << "\nPassword    : " << Client.PinCode;
        cout << "\nBalance     : " << Client.AccountBalance;
        cout << "\n___________________\n";
    }

    static string _ReadAccountNumber()
    {
        string AccountNumber;
        cout << "Enter Account Number: "; AccountNumber = clsInputValidate::ReadString();
        return AccountNumber;
    }

public:

    static void ShowDepositScreen()
    {
        _DrawScreenHeader("\t    Deposit Screen");

        string AccountNumber = _ReadAccountNumber();
        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "Client with Account Number [" << AccountNumber << "] doesn't exist!\n";
            AccountNumber = _ReadAccountNumber();
        }

        clsBankClient Client = clsBankClient::Find(AccountNumber);

        _PrintClient(Client);

        float depositAmmount = 0.0;
        cout << "\nPlease Enter Deposit Ammount: ";
        depositAmmount = clsInputValidate::ReadPositiveFloatNumber();

        cout << "\n\nAre you sure You Want To Perform this Transaction y/n? " << endl;

        char choice = 'n';
        cin >> choice;

        if (choice == 'y' || choice == 'Y')
        {
            Client.Deposit(depositAmmount);
            cout << "\nAmmount Deposited Succesfullly!\n";
            cout << "\nNew Balance is: " << Client.AccountBalance;
        }
        else
        {
            cout << "\nTransaction Discarded!\n";
        }
    }
};

