#pragma once
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

class clsUpdateClientScreen :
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
        cout << "\n___________________";
    }

    static void _ReadClientInfo(clsBankClient& Client)
    {
        cout << "\nEnter First Name: ";
        Client.FirstName = clsInputValidate::ReadString();

        cout << "\nEnter Last Name: ";
        Client.LastName = clsInputValidate::ReadString();

        cout << "\nEnter Email: ";
        Client.Email = clsInputValidate::ReadString();

        cout << "\nEnter Phone: ";
        Client.Phone = clsInputValidate::ReadString();

        cout << "\nEnter PinCode: ";
        Client.PinCode = clsInputValidate::ReadString();

        cout << "\nEnter Account Balance: ";
        Client.AccountBalance = clsInputValidate::ReadFloatNumber();

    }

public:
    static void ShowUpdateClientScreen()
    {

        if (!CheckAccessRights(clsUser::enPermissions::ePermissionUpdateClient))
        {
            return;
        }

        clsScreen::_DrawScreenHeader("\t    Update Client");

        string AccountNumber = "";
        cout << "Enter Account Number to Update Client: ";
        AccountNumber = clsInputValidate::ReadString();
        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount Number Doesn't Exist, Pls Enter Another one: ";
            AccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient Client = clsBankClient::Find(AccountNumber);
        _PrintClient(Client);

        cout << "\n\nAre you sure You Want To Delete this Client y/n? " << endl;

        char choice = 'n';
        cin >> choice;

        if (choice == 'y' || choice == 'Y')
        {
            cout << "\nUpdate Client Info";
            cout << "\n-----------------------------\n";

            _ReadClientInfo(Client);
            clsBankClient::enSaveResult SaveResult;
            SaveResult = Client.Save();

            switch (SaveResult)
            {
            case clsBankClient::enSaveResult::svSucceeded:
                cout << "\nAccount Updated Succesfully :-)\n";
                _PrintClient(Client);
                break;;
            case clsBankClient::enSaveResult::svFailedEmptyObject:
                cout << "\nError Account Was Not Saved Because It's Empty\n";
            }
        }
        else
        {
            cout << "\nUpdate Operation Halted!\n";
        }
    }
};

