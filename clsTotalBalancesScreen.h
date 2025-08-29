#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsUtil.h"


class clsTotalBalancesScreen :
    protected clsScreen
{
private:
    static void _PrintClientRecordLine(clsBankClient Client)
    {
        cout << "\t\t\t\t  | " << left << setw(15) << Client.AccountNumber();
        cout << "| " << left << setw(20) << Client.FullName();
        cout << "| " << left << setw(12) << Client.AccountBalance;
    }

public:
    static void ShowTotalBalancesScreen()
    {
        vector<clsBankClient> VClients = clsBankClient::GetClientsList();

        const string title = "\tTotal of Balances Screen";
        const string subTitle = "\t    (" + to_string(VClients.size()) + ") Client(s)";

        _DrawScreenHeader(title, subTitle);

        cout << "\n\t\t\t\t  _________________";
        cout << "________________________________\n\n\t\t\t\t  ";
        cout << "| " << left << setw(15) << "Account Number";
        cout << "| " << left << setw(20) << "Client Name";
        cout << "| " << left << setw(12) << "Balance";
        cout << "\n\t\t\t\t  _________________";
        cout << "________________________________\n\n";

        if (VClients.size() == 0)
        {
            cout << "\t\t\t\t    No Clients Available In the System!\n";
        }
        else
        {
            float TotalBalances = 0;
            for (clsBankClient& Client : VClients)
            {
                _PrintClientRecordLine(Client);
                TotalBalances += Client.AccountBalance;
                cout << endl;
            }
            cout << "\n\t\t\t\t  Total of Balances is: " << TotalBalances << endl;
            cout << "\t\t\t\t (" << clsUtil::NumberToText(TotalBalances) << ") " << endl;
        }
        cout << "\n\t\t\t\t  _________________";
        cout << "________________________________\n";
    }

};

