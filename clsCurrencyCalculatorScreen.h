#pragma once
#include "clsScreen.h"
#include "clsCurrency.h"
#include "clsInputValidate.h"

class clsCurrencyCalculatorScreen :
    protected clsScreen
{
private:
    static void _PrintCurrencyCard(clsCurrency currency)
    {
        cout << "\n________________________________";
        cout << "\n\nCountry    :" << currency.GetCountry();
        cout << "\nCode       :" << currency.GetCurrencyCode();
        cout << "\nName       :" << currency.GetCurrencyName();
        cout << "\nRate(1$) = :" << currency.GetRate();
        cout << "\n________________________________" << endl;
    }

public:
    static void ShowCurrencyCalculatorScreen()
    {
        _DrawScreenHeader("    Currency Calculator Screen");

        string CurrencyCode1 = "";
        cout << "Enter Currency1 Code: ";
        CurrencyCode1 = clsInputValidate::ReadString();
        clsCurrency Currency1 = clsCurrency::FindByCode(CurrencyCode1);
        
        while (Currency1.IsEmpty())
        {
            cout << "Currency Not Found!\nPlease Enter Code Again: ";
            CurrencyCode1 = clsInputValidate::ReadString();
            Currency1 = clsCurrency::FindByCode(CurrencyCode1);
        }

        string CurrencyCode2 = "";
        cout << "Enter Currency2 Code: ";
        CurrencyCode2 = clsInputValidate::ReadString();
        clsCurrency Currency2 = clsCurrency::FindByCode(CurrencyCode2);

        while (Currency2.IsEmpty())
        {
            cout << "Currency Not Found!\nPlease Enter Code Again: ";
            CurrencyCode2 = clsInputValidate::ReadString();
            Currency2 = clsCurrency::FindByCode(CurrencyCode2);
        }

        double CurrencyAmmount = 0.00;
        cout << "Enter Ammount To Exchange: ";
        CurrencyAmmount = clsInputValidate::ReadDblNumber();

        if (Currency2.GetCurrencyCode() == "USD")
        {
            cout << "\nConvert From:";
            _PrintCurrencyCard(Currency1);

            cout << CurrencyAmmount << Currency1.GetCurrencyCode() << " = " << (double)CurrencyAmmount / Currency1.GetRate() << "USD" << endl;
        }
        else
        {
            cout << "\nConvert From:";
            _PrintCurrencyCard(Currency1);
            double Total = (double)CurrencyAmmount / Currency1.GetRate();
            cout << CurrencyAmmount << " " << Currency1.GetCurrencyCode() << " = " << Total << " USD" << endl;

            cout << "\n\nConvert To:";
            _PrintCurrencyCard(Currency2);
            Total *= Currency2.GetRate();
            cout << CurrencyAmmount << " " << Currency1.GetCurrencyCode() << " = " << Total << " " << Currency2.GetCurrencyCode() << endl;
        }

        char choice = 'n';
        cout << "Do you Want to perform another calculation y/n? ";
        cin >> choice;
        if (choice == 'y' || choice == 'Y')
        {
            system("cls");
            ShowCurrencyCalculatorScreen();
        }
    }
};

