#ifndef ADMIN_H
#define ADMIN_H

#include "user.h"
#include "voter.h"
#include "candidate.h"
#include<fstream>

class Admin : public User
{
private:
    string AdminId, Password;

public:
    void Login();
    void DisplayMenu();
    void AddCandidate();
    void AddVoter();
    void ViewResults();
    void ResetVotes();
};
#endif // ADMIN_H
