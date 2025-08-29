#pragma once
#include <iomanip>
#include "clsScreen.h"
#include "clsCurrency.h"

class clsListCurrencyScreen :
    protected clsScreen
{
private:

    static void _PrintCurrencyLine(clsCurrency& Currency)
    {
        cout << "\t| " << left << setw(30) << Currency.GetCountry();
        cout << "| " << left << setw(20) << Currency.GetCurrencyCode();
        cout << "| " << left << setw(40) << Currency.GetCurrencyName();
        cout << "| " << left << setw(10) << Currency.GetRate();
    }
    

public:
    static void ShowCurrencyListScreen()
    {
        vector<clsCurrency> VCurrencies;
        VCurrencies = clsCurrency::GetCurrenciesList();

        string title = "\t Currency List Screen";
        string subtitle = "\t    (" + to_string(VCurrencies.size()) + ") Currencies!";

        _DrawScreenHeader(title, subtitle);

        cout << "\n\t_________________________________________________________________________";
        cout << "________________________________\n\n\t";
        cout << "| " << left << setw(30) << "Country";
        cout << "| " << left << setw(20) << "Code";
        cout << "| " << left << setw(40) << "Name";
        cout << "| " << left << setw(10) << "Rate/(1$)";
        cout << "\n\t_________________________________________________________________________";
        cout << "________________________________\n\n";

        if (VCurrencies.size() == 0)
        {
            cout << "\t\t\t\t    No Currencies Available In the System!\n";
        }
        else
        {
            for (clsCurrency& Currency : VCurrencies)
            {
                _PrintCurrencyLine(Currency);
                cout << endl;
            }
        }
        cout << "\n\t_________________________________________________________________________";
        cout << "________________________________\n";
    }
};

