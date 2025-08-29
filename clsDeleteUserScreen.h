#pragma once
#include "clsScreen.h"
#include "clsUser.h"
#include "clsInputValidate.h"

class clsDeleteUserScreen :
    protected clsScreen
{
private:

    static void _PrintUser(clsUser& User)
    {
        cout << "\nUser Card:";
        cout << "\n___________________";
        cout << "\nFirst Name  : " << User.FirstName;
        cout << "\nLast Name   : " << User.LastName;
        cout << "\nFull Name   : " << User.FullName();
        cout << "\nEmail       : " << User.Email;
        cout << "\nPhone       : " << User.Phone;
        cout << "\nUsername    : " << User.UserName;
        cout << "\nPassword    : " << User.Password;
        cout << "\nPermissions : " << User.Permissions;
        cout << "\n___________________";
    }

public:
    static void ShowDeleteUserScreen()
    {
        _DrawScreenHeader("\t Delete User Screen");

        string UserName;
        cout << "Enter Username: ";
        UserName = clsInputValidate::ReadString();
        while (!clsUser::IsUserExist(UserName))
        {
            cout << "\n>>Username doesn't exist!\nPlease Enter another one: ";
            UserName = clsInputValidate::ReadString();
        }

        clsUser User = clsUser::Find(UserName);

        _PrintUser(User);

        char choice = 'n';
        cout << "\nAre You Sure you want to delete this User (y/n)? ";
        cin >> choice;

        if (choice == 'y' || choice == 'Y')
        {
            if (User.Delete())
            {
                cout << "\nUser Deleted Successfully!\n";
                _PrintUser(User);
            }
            else
            {
                cout << "\nFailed to Delete User!\n";
            }
        }
        else
        {
            cout << "\nDelete Operation Halted!\n";
        }
    }
};

