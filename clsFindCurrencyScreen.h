#pragma once
#include "clsScreen.h"
#include "clsCurrency.h"
#include "clsInputValidate.h"

class clsFindCurrencyScreen :
    protected clsScreen
{

private:

    static void _PrintCurrencyCard(clsCurrency currency)
    {
        cout << "\nCurrency card";
        cout << "\n________________________________";
        cout << "\n\nCountry    :" << currency.GetCountry();
        cout << "\nCode       :" << currency.GetCurrencyCode();
        cout << "\nName       :" << currency.GetCurrencyName();
        cout << "\nRate(1$) = :" << currency.GetRate();
        cout << "\n________________________________";
    }

    static void _ShowResults(clsCurrency currency)
    {
        if (currency.IsEmpty())
        {
            cout << "\n\tCurrency Not Found ;(!";
            return;
        }
        cout << "\n\tCurrency Found :)!";
        _PrintCurrencyCard(currency);
    }

public:
    static void ShowFindCurrencyScreen()
    {
        _DrawScreenHeader("\t Find Currency Screen");

        cout << "Find By: [1] Code or [2] Country ? ";
        short choice = clsInputValidate::ReadIntNumberBetween(1, 2);

        string SearchKey = "";
        if (choice == 1) // chose to search by currency code
        {
            cout << "Please Enter Currency Code: ";
            SearchKey = clsInputValidate::ReadString();
            clsCurrency Currency = clsCurrency::FindByCode(SearchKey);
            _ShowResults(Currency);
        } 
        else // chose to search by country name
        {
            cout << "Please Enter Country Name: ";
            SearchKey = clsInputValidate::ReadString();
            clsCurrency Currency = clsCurrency::FindByCountry(SearchKey);
            _ShowResults(Currency);
        }

    }
};

