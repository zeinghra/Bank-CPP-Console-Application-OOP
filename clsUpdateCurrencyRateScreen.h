#pragma once
#include "clsScreen.h"
#include "clsCurrency.h"
#include "clsInputValidate.h"

class clsUpdateCurrencyRateScreen :
    protected clsScreen
{
private:
    static void _PrintCurrencyCard(clsCurrency currency)
    {
        cout << "\nCurrency Card:";
        cout << "\n________________________________";
        cout << "\n\nCountry    :" << currency.GetCountry();
        cout << "\nCode       :" << currency.GetCurrencyCode();
        cout << "\nName       :" << currency.GetCurrencyName();
        cout << "\nRate(1$) = :" << currency.GetRate();
        cout << "\n________________________________";
    }

public:
    static void ShowUpdateRateScreen()
    {
        _DrawScreenHeader("\t    Update Rate Screen");

        cout << "Please Enter Currency Code: ";
        string CurrencyCode = clsInputValidate::ReadString();
        clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);

        while (Currency.IsEmpty())
        {
            cout << "Currency Not Found!\nPlease Enter Code Again: ";
            CurrencyCode = clsInputValidate::ReadString();
            Currency = clsCurrency::FindByCode(CurrencyCode);
        }

        _PrintCurrencyCard(Currency);

        char choice;
        cout << "\nAre you sure you want to update this Currency's Rate y/n? ";
        cin >> choice;

        if (choice == 'y' || choice == 'Y')
        {
            cout << "\nUpdate Currency Rate:";
            cout << "\n____________________";
            cout << "\nEnter New Rate: ";
            double NewRate = clsInputValidate::ReadDblNumber();

            Currency.UpdateRate(NewRate);

            cout << "\nCurrency Rate Updated Successfully :)\n";

            _PrintCurrencyCard(Currency);
        }
    }
};

