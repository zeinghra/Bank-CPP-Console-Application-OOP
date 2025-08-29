#pragma once
#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include "clsString.h"

using namespace std;

const string CurrencyFileName = "Currencies.txt";

class clsCurrency
{
private:
	enum enMode {EmptyMode = 0, UpdateMode = 1};
	enMode _Mode;

	string _Country;
	string _CurrencyCode;
	string _CurrencyName;
	double _Rate;

	static string _ConvertCurrencyObjectToLine(clsCurrency Currency, string Seperator = "#//#")
	{
		string Line;
		Line += Currency.GetCountry() + Seperator;
		Line += Currency.GetCurrencyCode() + Seperator;
		Line += Currency.GetCurrencyName() + Seperator;
		Line += to_string(Currency.GetRate());
		return Line;
	}

	static clsCurrency _ConvertLineToCurrencyObject(string Line, string Seperator = "#//#")
	{
		vector<string> VCurrencyData = clsString::Split(Line, Seperator);
		return clsCurrency(enMode::UpdateMode, VCurrencyData[0], VCurrencyData[1], VCurrencyData[2], stod(VCurrencyData[3]));
	}

	static vector<clsCurrency> _LoadCurrencyDataFromFile()
	{
		vector<clsCurrency> VCurrencies;
		fstream file;
		file.open(CurrencyFileName, ios::in);
		if (file.is_open())
		{
			string line;
			while (getline(file, line))
			{
				VCurrencies.push_back(_ConvertLineToCurrencyObject(line));
			}

			file.close();
		}
		return VCurrencies;
	}

	static void _SaveCurrencyDataToFile(vector<clsCurrency> VCurrencies)
	{
		fstream file;
		file.open(CurrencyFileName, ios::out);
		if (file.is_open())
		{
			string line;
			for (clsCurrency& C : VCurrencies)
			{
				line = _ConvertCurrencyObjectToLine(C);
				file << line << endl;
			}

			file.close();
		}
	}

	static clsCurrency _GetEmptyCurrencyObject()
	{
		return clsCurrency(enMode::EmptyMode, "", "", "", 0.000);
	}

	void _Update()
	{
		vector<clsCurrency> VCurrencies = _LoadCurrencyDataFromFile();

		for (clsCurrency& C : VCurrencies)
		{
			if (C.GetCurrencyCode() == this->GetCurrencyCode())
			{
				C = *this;
				break;
			}
		}
		_SaveCurrencyDataToFile(VCurrencies);
	}

public:
	clsCurrency(enMode Mode, string Country, string CurrencyCode, string CurrencyName, double Rate)
	{
		_Mode = Mode;
		_Country = Country;
		_CurrencyCode = CurrencyCode;
		_CurrencyName = CurrencyName;
		_Rate = Rate;
	}

	// Property Country (Readonly)
	string GetCountry()
	{
		return _Country;
	}

	// Property CurrencyName (Readonly)
	string GetCurrencyName()
	{
		return _CurrencyName;
	}

	// Property CurrencyCode (Readonly)
	string GetCurrencyCode()
	{
		return _CurrencyCode;
	}

	// Property Rate
	double GetRate()
	{
		return _Rate;
	}

	void UpdateRate(double Rate)
	{
		_Rate = Rate;
		_Update();
	}

	bool IsEmpty()
	{
		return (_Mode == enMode::EmptyMode);
	}

	static clsCurrency FindByCode(string CurrencyCode)
	{
		CurrencyCode = clsString::UpperAllString(CurrencyCode);

		fstream file;
		file.open(CurrencyFileName, ios::in);
		if (file.is_open())
		{
			string line;
			clsCurrency Currency = _GetEmptyCurrencyObject();
			while (getline(file, line))
			{
				Currency = _ConvertLineToCurrencyObject(line);
				if (Currency.GetCurrencyCode() == CurrencyCode)
					return Currency;
			}

			file.close();
		}
		return _GetEmptyCurrencyObject();
	}

	static clsCurrency FindByCountry(string CurrencyCountry)
	{
		CurrencyCountry = clsString::UpperAllString(CurrencyCountry);

		fstream file;
		file.open(CurrencyFileName, ios::in);
		if (file.is_open())
		{
			string line;
			clsCurrency Currency = _GetEmptyCurrencyObject();
			while (getline(file, line))
			{
				Currency = _ConvertLineToCurrencyObject(line);
				if (clsString::UpperAllString(Currency.GetCountry()) == CurrencyCountry)
					return Currency;
			}

			file.close();
		}
		return _GetEmptyCurrencyObject();
	}

	static bool IsCurrencyExist(string CurerncyCode)
	{
		return (!FindByCode(CurerncyCode).IsEmpty());
	}

	static vector<clsCurrency> GetCurrenciesList()
	{
		return _LoadCurrencyDataFromFile();
	}
};

