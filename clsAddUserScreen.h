#pragma once
#include "clsScreen.h"
#include "clsUser.h"
#include "clsInputValidate.h"

class clsAddUserScreen :
    protected clsScreen
{
private:

    static void _ReadUserPermissions(clsUser& User)
    {
        cout << "Do You Wish to give User Full Unrestricted Access (y/n)? ";
        char Choice; cin >> Choice;
        if (Choice == 'y' || Choice == 'Y')
        {
            User.Permissions = -1;
        }
        else
        {
            User.Permissions = 0;
            cout << "Do you want to give access to show Client list ?";
            cin >> Choice;
            if (Choice == 'y' || Choice == 'Y')
                User.Permissions |= 1;
            cout << "Do you want to give access to add Clients ?";
            cin >> Choice;
            if (Choice == 'y' || Choice == 'Y')
                User.Permissions |= 2;
            cout << "Do you want to give access to delete Clients ?";
            cin >> Choice;
            if (Choice == 'y' || Choice == 'Y')
                User.Permissions |= 4;
            cout << "Do you want to give access to update Clients ?";
            cin >> Choice;
            if (Choice == 'y' || Choice == 'Y')
                User.Permissions |= 8;
            cout << "Do you want to give access to find Clients ?";
            cin >> Choice;
            if (Choice == 'y' || Choice == 'Y')
                User.Permissions |= 16;
            cout << "Do you want to give access to transactions Screen ?";
            cin >> Choice;
            if (Choice == 'y' || Choice == 'Y')
                User.Permissions |= 32;
            cout << "Do you want to give access to Manage Users ?";
            cin >> Choice;
            if (Choice == 'y' || Choice == 'Y')
                User.Permissions |= 64;
            cout << "Do you want to give access to Logs ?";
            cin >> Choice;
            if (Choice == 'y' || Choice == 'Y')
                User.Permissions |= 128;
        }
    }

    static void _ReadUserInfo(clsUser& User)
    {
        cout << "\nEnter First Name: ";
        User.FirstName = clsInputValidate::ReadString();

        cout << "\nEnter Last Name: ";
        User.LastName = clsInputValidate::ReadString();

        cout << "\nEnter Email: ";
        User.Email = clsInputValidate::ReadString();

        cout << "\nEnter Phone: ";
        User.Phone = clsInputValidate::ReadString();

        cout << "\nEnter Password: ";
        User.Password = clsInputValidate::ReadString();

        _ReadUserPermissions(User);

    }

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
    static void ShowAddUserScreen()
    {
        _DrawScreenHeader("\t Add User Screen");

        string UserName = "";
        cout << "Please Enter UserName: "; UserName = clsInputValidate::ReadString();

        while (clsUser::IsUserExist(UserName))
        {
            cout << "Username Already In Use!\n  Please Enter a new UserName: ";
            UserName = clsInputValidate::ReadString();
        }

        clsUser User = clsUser::GetAddNewUserObject(UserName);

        _ReadUserInfo(User);

        clsUser::enSaveResults SaveResults;
        SaveResults = User.Save();

        switch (SaveResults)
        {
        case clsUser::enSaveResults::svSucceeded:
            cout << "User Saved Succesfully!\n";
            _PrintUser(User);
            break;
        case clsUser::enSaveResults::svFaildUserExists:
            cout << "Failed To Add User : User Alerady Exist!\n";
            break;
        case clsUser::enSaveResults::svFaildEmptyObject:
            cout << "Failed To Add User : User Object Was Empty!\n";
            break;
        }
    }
};

