#ifndef CANDIDATE_H
#define CANDIDATE_H

#include<iostream>
#include<fstream>
using namespace std;

class Candidate
{
private:
    string Name, ID, Party;
    int Votes;

public:
    void SetData(string n, string id, string party, int v);
    string GetId();
    string GetName();
    string GetParty();
    int GetVotes();
    string GenerateCandidateID();
};
#endif // CANDIDATE_H
