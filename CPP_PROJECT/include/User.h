#ifndef USER_H
#define USER_H

#include<iostream>
using namespace std;

class User
{
protected:
    string ID, Name, Password;

public:
    virtual void Login() = 0;
};

#endif // USER_H
