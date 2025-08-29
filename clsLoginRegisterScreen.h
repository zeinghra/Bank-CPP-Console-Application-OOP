#pragma once
#include "clsScreen.h"
#include "clsString.h"
#include "clsDate.h"
#include "Global.h"
#include <iomanip>
#include <vector>



class clsLoginRegisterScreen :
    protected clsScreen
{
private:
    struct stLoginRecord
    {
        string datetime;
        string username;
        string password;
        int permissions;
    };

    static vector<string> _LoadLinesFromFile()
    {
        vector<string> VLines;
        fstream file;
        file.open("Log.txt", ios::in);
        if (file.is_open())
        {
            string line;
            while (getline(file, line))
            {
                VLines.emplace_back(line);
            }
            file.close();
        }
        return VLines;
    }

    static stLoginRecord _ConvertLogLineToRecord(string line)
    {
        stLoginRecord record;
        vector<string> tokens = clsString::Split(line, "#//#");
        record.datetime = tokens[0];
        record.username = tokens[1];
        record.password = clsUtil::Decrypt(tokens[2], EncryptionKey);
        record.permissions = stoi(tokens[3]);
        return record;
    }

    static vector<stLoginRecord> _LoadLoginRecordsFromFile()
    {
        vector<stLoginRecord> VLoginRecords;
        vector<string> loginLines = _LoadLinesFromFile();
        for (string& line : loginLines)
        {
            VLoginRecords.emplace_back(_ConvertLogLineToRecord(line));
        }
        return VLoginRecords;
    }

    static void _PrintLoginRecordLine(stLoginRecord& record)
    {
        cout << "\t| " << left << setw(40) << record.datetime;
        cout << "| " << left << setw(20) << record.username;
        cout << "| " << left << setw(20) << record.password;
        cout << "| " << left << setw(20) << record.permissions;
    }


public:
    static void ShowLoginRegisterScreen()
    {

        if (!CheckAccessRights(clsUser::enPermissions::ePermissionLogRegister))
        {
            return;
        }

        vector<stLoginRecord> VLoginRecords = _LoadLoginRecordsFromFile();

        const string title = "\t Login Records Screen";
        const string subTitle = "\t    (" + to_string(VLoginRecords.size()) + ") Record(s)";

        _DrawScreenHeader(title, subTitle);

        cout << "\n\t_________________________________________________________________________";
        cout << "________________________________\n\n\t";
        cout << "| " << left << setw(40) << "Date/Time";
        cout << "| " << left << setw(20) << "Username";
        cout << "| " << left << setw(20) << "Password";
        cout << "| " << left << setw(20) << "Permissions";
        cout << "\n\t_________________________________________________________________________";
        cout << "________________________________\n\n";

        if (VLoginRecords.size() == 0)
        {
            cout << "\t\t\t\t    No Logs Available In the System!\n";
        }
        else
        {
            for (stLoginRecord& record : VLoginRecords)
            {
                _PrintLoginRecordLine(record);
                cout << endl;
            }
        }
        cout << "\n\t_________________________________________________________________________";
        cout << "________________________________\n";



    }
};

