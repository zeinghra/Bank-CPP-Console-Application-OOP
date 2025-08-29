#pragma once
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

class clsTransferScreen :
    protected clsScreen
{
private:
    static void _PrintClientCard(clsBankClient& Client)
    {
        cout << "\n\t\tClient Card:";
        cout << "\n\t\t_______________________";
        cout << "\n\t\tFull Name   : " << Client.FullName();
        cout << "\n\t\tAcc. Number : " << Client.AccountNumber();
        cout << "\n\t\tBalance     : " << Client.AccountBalance;
        cout << "\n\t\t_______________________\n";
    }

public:
    static void ShowTransferScreen()
    {
        _DrawScreenHeader("\t  Transfer Screen");

        // Get Source Account
        cout << "\t\tEnter Account Number To transfer From: ";
        string sourceAccountNumber = clsInputValidate::ReadString();
        while (!clsBankClient::IsClientExist(sourceAccountNumber))
        {
            cout << "\n\t\tAccount Number Doesn't Exist!\n\t\tPlease Enter Another One: ";
            sourceAccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient SourceClient = clsBankClient::Find(sourceAccountNumber);

        _PrintClientCard(SourceClient);

        // Get Destination Account
        cout << "\t\tEnter Account Number To transfer To: ";
        string destAccountNumber = clsInputValidate::ReadString();
        while (!clsBankClient::IsClientExist(destAccountNumber))
        {
            cout << "\n\t\tAccount Number Doesn't Exist!\n\t\tPlease Enter Another One: ";
            destAccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient DestinationClient = clsBankClient::Find(destAccountNumber);

        _PrintClientCard(DestinationClient);

        float transferAmmount = 0;
        cout << "\n\t\tEnter Transfer Ammount: "; transferAmmount = clsInputValidate::ReadPositiveFloatNumber();

        while (transferAmmount > SourceClient.AccountBalance)
        {
            cout << "\n\t\tAmmount Exceeds Client's Balance!\n\t\tPlease Enter Ammount again: ";
            transferAmmount = clsInputValidate::ReadPositiveFloatNumber();
        }

        clsBankClient::enTransferResult Result;
        Result = SourceClient.TransferTo(DestinationClient, transferAmmount);

        switch (Result) 
        {
        case clsBankClient::enTransferResult::trSucceeded:
            cout << "\n\t\tTransfer Operation Succesfull!";
            _PrintClientCard(SourceClient);
            _PrintClientCard(DestinationClient);
            break;
        case clsBankClient::enTransferResult::trFailed_AmmountExceedsBalance:
            cout << "\n\t\tTransfer Operation Failed!\n\t\tMessage: Ammount Exceeds Balance Of Source Client";
            break;
        case clsBankClient::enTransferResult::trFailed_EmptyClientObject :
            cout << "\n\t\tTransfer Operation Succeded!\n\t\tMessage: Empty Client Object!";
            break;
        }
    }
};

