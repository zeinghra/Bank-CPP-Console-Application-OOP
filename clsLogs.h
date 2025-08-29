#pragma once
#include <fstream>
#include "clsDate.h"
#include "clsUser.h"
#include "clsUtil.h"
#include "Global.h"
#include <ctime>



using namespace std;

class clsLogs
{
private:

	static string _ConvertLoginOperationToLogLine()
	{
		string dataline = "";
		const string seperator = "#//#";
		dataline += clsDate::DateToString(clsDate()) + " - ";

		time_t t = time(0);
		tm* now = localtime(&t);

		dataline += to_string(now->tm_hour) + ":" + to_string(now->tm_min) + ":" + to_string(now->tm_sec) + seperator;

		dataline += CurrentUser.UserName + seperator
			+= clsUtil::Encrypt(CurrentUser.Password, 2) + seperator
			+= to_string(CurrentUser.Permissions);

		return dataline;
	}
	
	static string _ConvertTransferOperationToLogLine(string srcAccNumber, string destAccNumber, float transferAmmount, float SourceAccBalance, float DestAccBalance)
	{
		string dataline = "";
		const string seperator = "#//#";
		dataline += clsDate::DateToString(clsDate()) + " - ";

		time_t t = time(0);
		tm* now = localtime(&t);

		dataline += to_string(now->tm_hour) + ":" + to_string(now->tm_min) + ":" + to_string(now->tm_sec) + seperator;

		dataline += srcAccNumber + seperator + destAccNumber + seperator;

		dataline += to_string(transferAmmount) + seperator
			+ to_string(SourceAccBalance) + seperator
			+ to_string(DestAccBalance) + seperator + CurrentUser.UserName;
		return dataline;
	}

	static void _AddDataLineToFile(string line, string fileName)
	{
		fstream file;
		file.open(fileName, ios::out | ios::app);
		if (file.is_open())
		{
			file << line << endl;
			file.close();
		}
	}

public:
	static void Log_LoginOperation()
	{
		_AddDataLineToFile(_ConvertLoginOperationToLogLine(), LoginLogFileName);
	}

	static void Log_TransferOperation(string srcAccNumber, string destAccNumber, float transferAmmount, float SourceAccBalance, float DestAccBalance)
	{
		_AddDataLineToFile(_ConvertTransferOperationToLogLine(srcAccNumber, destAccNumber, transferAmmount, SourceAccBalance, DestAccBalance), TransfersLogFileName);
	}
};

