#include<iostream>
#include "Admin.h"
#include "Voter.h"
using namespace std;
int main()
{
    Voter v;
    Admin a;
    int ch;
    M:cout << "Enter:\n1.For Admin login\n2.For Voter login and vote\n3.For Voter registration\n4.For Exit\nEnter:";
    cin >> ch;
    switch (ch)
    {
        case 1:
            a.Login();
            goto M;

        case 2:
            v.Login();
            goto M;

        case 3:
            a.Login();
            goto M;

        case 4:
            cout << "Thank you\n";
            break;

        default:
            cout << "ERROR:Invalid choice\n";
            goto M;
    }

    return 0;
}
