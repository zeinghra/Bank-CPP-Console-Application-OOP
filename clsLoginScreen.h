#pragma once
#include <iomanip>
#include "clsScreen.h"
#include "clsUser.h"
#include "clsMainScreen.h"
#include "clsInputValidate.h"
#include "Global.h"
#include "clsLogs.h"

class clsLoginScreen :
    protected clsScreen
{
private:
    static bool _Login()
    {
        bool LoginFailed = false;
        short RemainingTries = 3;
        do
        {
            if (LoginFailed)
            {
                cout << "\n\nInvalid Username/Password!\n";
                cout << "You Have " << 
                    RemainingTries << ((RemainingTries == 1) ? " Trie" : " Tries") << " left.\n\n";
            }

            cout << "Enter Username: ";
            string Username = clsInputValidate::ReadString();

            cout << "Enter Password: ";
            string Password = clsInputValidate::ReadString();

            CurrentUser = clsUser::Find(Username, Password);

            LoginFailed = CurrentUser.IsEmpty();
            --RemainingTries;
        } while (LoginFailed && RemainingTries != 0);
        if (!LoginFailed)
        {
            clsLogs::Log_LoginOperation();
            clsMainScreen::ShowMainMenue();
            return true;
        }
        else
            return false;
    }

public:
    static bool ShowLoginScreen()
    {
            system("cls");
            _DrawScreenHeader("\t  Login Screen");
            return _Login();
        
    }
};

