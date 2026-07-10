#ifndef VOTER_H
#define VOTER_H
#include "user.h"
#include "candidate.h"
#include<fstream>
#include<iomanip>
class Voter : public User
{
private:
    int VotedFlag, Age;
public:
    string GenerateVoterID();
    void Login();
    void Vote();
    void Register();
};
#endif // VOTER_H
