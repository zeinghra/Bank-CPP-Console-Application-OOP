#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsBankClient.h"

using namespace std;

class clsClientListScreen : protected clsScreen
{
private:
    static void _PrintClientRecordLine(clsBankClient Client)
    {
        cout << "\t| " << left << setw(15) << Client.AccountNumber();
        cout << "| " << left << setw(20) << Client.FullName();
        cout << "| " << left << setw(12) << Client.Phone;
        cout << "| " << left << setw(30) << Client.Email;
        cout << "| " << left << setw(10) << Client.PinCode;
        cout << "| " << left << setw(12) << Client.AccountBalance;
    }

public:
	static void ShowAllClientsList()
	{

        if (!CheckAccessRights(clsUser::enPermissions::ePermissionListClients))
        {
            return;
        }

        vector<clsBankClient> VClients = clsBankClient::GetClientsList();

        const string title = "\t Clients List Screen";
        const string subTitle = "\t    (" + to_string(VClients.size()) + ") Client(s)";

        _DrawScreenHeader(title, subTitle);

        cout << "\n\t___________________________________________________________________";
        cout << "________________________________\n\n\t";
        cout << "| " << left << setw(15) << "Account Number";
        cout << "| " << left << setw(20) << "Client Name";
        cout << "| " << left << setw(12) << "Phone";
        cout << "| " << left << setw(30) << "Email";
        cout << "| " << left << setw(10) << "Pin Code";
        cout << "| " << left << setw(12) << "Balance";
        cout << "\n\t___________________________________________________________________";
        cout << "________________________________\n\n";

        if (VClients.size() == 0)
        {
            cout << "\t\t\t\t    No Clients Available In the System!\n";
        }
        else
        {
            for (clsBankClient& Client : VClients)
            {
                _PrintClientRecordLine(Client);
                cout << endl;
            }
        }
        cout << "\n\t___________________________________________________________________";
        cout << "________________________________\n";
	}
};

