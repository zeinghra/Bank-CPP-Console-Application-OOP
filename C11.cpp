#include "clsLoginScreen.h"

int main()
{
   while (true)
    {
       if (!clsLoginScreen::ShowLoginScreen())
        {
            system("cls");
            cout << "\t\t\t\t_________________________________\n";
            cout << "\n\t\t\t\tYou ran Out of Tries system locked!\n";
            cout << "\t\t\t\t_________________________________\n\n";
            system("pause");
            break;
        }
    }
    
    return 0;
}