#pragma once
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

class clsWithdrawScreen :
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

    static void ShowWithdrawScreen()
    {
        _DrawScreenHeader("\t    Withdraw Screen");

        string AccountNumber = _ReadAccountNumber();
        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "Client with Account Number [" << AccountNumber << "] doesn't exist!\n";
            AccountNumber = _ReadAccountNumber();
        }

        clsBankClient Client = clsBankClient::Find(AccountNumber);
        _PrintClient(Client);

        float WithdrawAmmount = 0.0;
        cout << "\nPlease Enter Withdraw Ammount: ";
        WithdrawAmmount = clsInputValidate::ReadPositiveFloatNumber();
        while (WithdrawAmmount > Client.AccountBalance)
        {
            cout << "\nWithdraw Ammount Shouldn't exceed balance!\n";
                    cout << "Please Enter Withdraw Ammount: ";
            WithdrawAmmount = clsInputValidate::ReadPositiveFloatNumber();
        }

        cout << "\n\nAre you sure You Want To Perform this Transaction y/n? " << endl;

        char choice = 'n';
        cin >> choice;

        if (choice == 'y' || choice == 'Y')
        {
            Client.Withdraw(WithdrawAmmount);
            cout << "\nAmmount withdrawed Succesfullly!\n";
            cout << "\nNew Balance is: " << Client.AccountBalance;
        }
        else
        {
            cout << "\nTransaction Discarded!\n";
        }
    }
};

