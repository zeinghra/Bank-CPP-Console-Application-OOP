#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsUser.h"

using namespace std;

class clsListUserScreen : protected clsScreen
{
private:
    static void _PrintUserRecordLine(clsUser User)
    {
        cout << "\t| " << left << setw(15) << User.UserName;
        cout << "| " << left << setw(20) << User.FullName();
        cout << "| " << left << setw(12) << User.Phone;
        cout << "| " << left << setw(25) << User.Email;
        cout << "| " << left << setw(10) << User.Password;
        cout << "| " << left << setw(5) << User.Permissions;
    }

public:
    static void ShowAllUsersList()
    {
        vector<clsUser> VUsers = clsUser::GetUsersList();

        const string title = "\t Users List Screen";
        const string subTitle = "\t    (" + to_string(VUsers.size()) + ") User(s)";

        _DrawScreenHeader(title, subTitle);

        cout << "\n\t_________________________________________________________________________";
        cout << "________________________________\n\n\t";
        cout << "| " << left << setw(15) << "Username";
        cout << "| " << left << setw(20) << "Full Name";
        cout << "| " << left << setw(12) << "Phone";
        cout << "| " << left << setw(25) << "Email";
        cout << "| " << left << setw(10) << "Password";
        cout << "| " << left << setw(5) << "Permissions";
        cout << "\n\t_________________________________________________________________________";
        cout << "________________________________\n\n";

        if (VUsers.size() == 0)
        {
            cout << "\t\t\t\t    No Users Available In the System!\n";
        }
        else
        {
            for (clsUser& User : VUsers)
            {
                _PrintUserRecordLine(User);
                cout << endl;
            }
        }
        cout << "\n\t_________________________________________________________________________";
        cout << "________________________________\n";
    }
};

