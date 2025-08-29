#pragma once
#include "clsScreen.h"
#include "clsString.h"
#include <iomanip>
#include "Global.h"

class clsTransferLogScreen :
    protected clsScreen
{
private:

    struct stTransferRecord
    {
        string datetime;
        string username;
        string sAccNumber;
        string dAccNumber;
        float sAccBalance;
        float dAccBalance;
        float transferAmmount;
    };

    static stTransferRecord _ConvertLogLineToTransferRecord(string line)
    {
        stTransferRecord record;
        vector<string> VRecord_Data = clsString::Split(line, "#//#");
        record.datetime = VRecord_Data[0];
        record.sAccNumber = VRecord_Data[1];
        record.dAccNumber = VRecord_Data[2];
        record.transferAmmount = stof(VRecord_Data[3]);
        record.sAccBalance = stof(VRecord_Data[4]);
        record.dAccBalance= stof(VRecord_Data[5]);
        record.username = VRecord_Data[6];
        return record;
    }

    static vector<stTransferRecord> _LoadTransferRecordsFromFile()
    {
        vector<stTransferRecord> VTransferRecords;
        fstream file;
        file.open(TransfersLogFileName, ios::in);
        if (file.is_open())
        {
            string line;
            while (getline(file, line))
            {
                VTransferRecords.emplace_back(_ConvertLogLineToTransferRecord(line));
            }
            file.close();
        }
        return VTransferRecords;
    }

    static void _PrintTransferLogRecordLine(stTransferRecord& record)
    {
        cout << "\t| " << left << setw(30) << record.datetime;
        cout << "| " << left << setw(10) << record.sAccNumber;
        cout << "| " << left << setw(10) << record.dAccNumber;
        cout << "| " << left << setw(10) << record.transferAmmount;
        cout << "| " << left << setw(10) << record.sAccBalance;
        cout << "| " << left << setw(10) << record.dAccBalance;
        cout << "| " << left << setw(10) << record.username;
    }

public:
    static void ShowTransferLogScreen()
    {
        _DrawScreenHeader("\t   Transfer Log");

        vector<stTransferRecord> VTransferRecords = _LoadTransferRecordsFromFile();

        const string title = "\t Transfer Records Screen";
        const string subTitle = "\t    (" + to_string(VTransferRecords.size()) + ") Record(s)";

        cout << "\n\t_________________________________________________________________________";
        cout << "________________________________\n\n\t";
        cout << "| " << left << setw(30) << "Date/Time";
        cout << "| " << left << setw(10) << "S.Acct";
        cout << "| " << left << setw(10) << "D.Acct";
        cout << "| " << left << setw(10) << "Ammount";
        cout << "| " << left << setw(10) << "S.Balance";  
        cout << "| " << left << setw(10) << "D.Balance";
        cout << "| " << left << setw(10) << "Username";
        cout << "\n\t_________________________________________________________________________";
        cout << "________________________________\n\n";

        if (VTransferRecords.size() == 0)
        {
            cout << "\t\t\t\t    No Logs Available In the System!\n";
        }
        else
        {
            for (stTransferRecord& record : VTransferRecords)
            {
                _PrintTransferLogRecordLine(record);
                cout << endl;
            }
        }
        cout << "\n\t_________________________________________________________________________";
        cout << "________________________________\n";

    }
};

