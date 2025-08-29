#pragma once
#include <iomanip>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsListUserScreen.h"
#include "clsAddUserScreen.h"
#include "clsDeleteUserScreen.h"
#include "clsUpdateUserScreen.h"
#include "clsFindUserScreen.h"


class clsManageUsersScreen :
    protected clsScreen
{
private :
    enum enManageUsersOptions {
        eListUsers = 1,
        eAddNewUser = 2,
        eDeleteUser = 3,
        eUpdateUser = 4,
        eFindUser = 5,
        eGoBackToMainMenue = 6,
    };

    static short _ReadManageUsersOption()
    {
        cout << setw(37) << left << "" << "Choose What you want to do [1 to 6]? ";
        short option = 0;
        option = clsInputValidate::ReadIntNumberBetween(1, 6);
        return option;
    }

    static void _GoBackToManageUsersScreen()
    {
        cout << "\n\t\tPress Any Key to Go back to manage users menue...";
        system("pause>0");
        ShowManageUsersMenue();
    }

    static void _ShowListUsersScreen()
    {
        clsListUserScreen::ShowAllUsersList();
    }

    static void _ShowAddNewUserScreen()
    {
        clsAddUserScreen::ShowAddUserScreen();
    }

    static void _ShowDeleteUserScreen()
    {
        clsDeleteUserScreen::ShowDeleteUserScreen();
    }

    static void _ShowUpdateUserScreen()
    {
        clsUpdateUserScreen::ShowUpdateUserScreen();
    }

    static void _ShowFindUserScreen()
    {
        clsFindUserScreen::ShowFindUserScreen();
    }

    static void _PerformManageUsersMenueOption(enManageUsersOptions Option)
    {
        switch (Option)
        {
        case enManageUsersOptions::eListUsers:
            system("cls");
            _ShowListUsersScreen();
            _GoBackToManageUsersScreen();
            break;
        case enManageUsersOptions::eAddNewUser:
            system("cls");
            _ShowAddNewUserScreen();
            _GoBackToManageUsersScreen();
            break;
        case enManageUsersOptions::eDeleteUser :
            system("cls");
            _ShowDeleteUserScreen();
            _GoBackToManageUsersScreen();
            break;
        case enManageUsersOptions::eUpdateUser:
            system("cls");
            _ShowUpdateUserScreen();
            _GoBackToManageUsersScreen();
            break;
        case enManageUsersOptions::eFindUser:
            system("cls");
            _ShowFindUserScreen();
            _GoBackToManageUsersScreen();
            break;
        case enManageUsersOptions::eGoBackToMainMenue :
            system("cls");
            // do nothing manage users screen will handle it
            break;
        }
    }

public :
    static void ShowManageUsersMenue()
    {

        if (!CheckAccessRights(clsUser::enPermissions::ePermissionManageUsers))
        {
            return;
        }

        system("cls");
        _DrawScreenHeader("\t  Manage Users Screen");

        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\t   Manage Users Menue\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] List Users.\n";
        cout << setw(37) << left << "" << "\t[2] Add New User.\n";
        cout << setw(37) << left << "" << "\t[3] Delete User.\n";
        cout << setw(37) << left << "" << "\t[4] Update User.\n";
        cout << setw(37) << left << "" << "\t[5] Find User.\n";
        cout << setw(37) << left << "" << "\t[6] Main Menue.\n";
        cout << setw(37) << left << "" << "===========================================\n";

        _PerformManageUsersMenueOption((enManageUsersOptions)_ReadManageUsersOption());

    }
};

