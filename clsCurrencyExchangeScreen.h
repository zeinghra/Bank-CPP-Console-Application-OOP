#pragma once
#include <iomanip>
#include "clsScreen.h"
#include "clsInputValidate.h"
// Screens
#include "clsListCurrencyScreen.h"
#include "clsFindCurrencyScreen.h"
#include "clsUpdateCurrencyRateScreen.h"
#include "clsCurrencyCalculatorScreen.h"

class clsCurrencyExchangeScreen :
    protected clsScreen
{
private:
    enum enCurrExchgMenueOption
    {
        eListCurrencies = 1,
        eFindCurrency = 2,
        eUpdateRate = 3,
        eCurrencyCalc = 4,
        eMainMenue = 5
    };

    static short _ReadCurrExchgMenueOption()
    {
        cout << setw(37) << left << "" << "Choose What You want to do: ";
        return clsInputValidate::ReadIntNumberBetween(1, 5, "\nNumber should be between [1 , 5]\nEnter again : ");
    }

    static void _ShowCurrencyListScreen()
    {
        clsListCurrencyScreen::ShowCurrencyListScreen();
    }

    static void _ShowFindCurrencyScreen()
    {
        clsFindCurrencyScreen::ShowFindCurrencyScreen();
    }

    static void _ShowUpdateRateScreen()
    {
        clsUpdateCurrencyRateScreen::ShowUpdateRateScreen();
    }

    static void _ShowCurrencyCalcScreen()
    {
        clsCurrencyCalculatorScreen::ShowCurrencyCalculatorScreen();
    }

    static void _GoBackToCurrExchgMenue()
    {
        cout << "\n\t\t\t\t\tPress Any Key To Go Back To Currency Exchange Menu";
        system("pause>0");
        ShowCurrencyExchangeMenue();
    }

    static void _PerformCurrExchgMenueOption(enCurrExchgMenueOption Option)
    {
        switch (Option)
        {
        case enCurrExchgMenueOption::eListCurrencies:
            system("cls");
            _ShowCurrencyListScreen();
            _GoBackToCurrExchgMenue();
            break;
        case enCurrExchgMenueOption::eFindCurrency:
            system("cls");
            _ShowFindCurrencyScreen();
            _GoBackToCurrExchgMenue();
            break;
        case enCurrExchgMenueOption::eUpdateRate:
            system("cls");
            _ShowUpdateRateScreen();
            _GoBackToCurrExchgMenue();
            break;
        case enCurrExchgMenueOption::eCurrencyCalc:
            system("cls");
            _ShowCurrencyCalcScreen();
            _GoBackToCurrExchgMenue();
            break;
        case enCurrExchgMenueOption::eMainMenue:
            // do nothing main screen will handle this
            break;
        }
    }

public:
    static void ShowCurrencyExchangeMenue()
    {
        system("cls");
        _DrawScreenHeader("    Currency Exchange Main Screen");

        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\tCurrency Exchange Menue\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] List Currencies.\n";
        cout << setw(37) << left << "" << "\t[2] Find Currency.\n";
        cout << setw(37) << left << "" << "\t[3] Update Rate.\n";
        cout << setw(37) << left << "" << "\t[4] Currency Calculator.\n";
        cout << setw(37) << left << "" << "\t[5] Main Menue.\n";
        cout << setw(37) << left << "" << "===========================================\n";

        _PerformCurrExchgMenueOption((enCurrExchgMenueOption)_ReadCurrExchgMenueOption());

    }

};

