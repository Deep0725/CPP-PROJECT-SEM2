#include "candidate.h"
void Candidate::SetData(string n, string id, string party, int v)
{
    Name = n;
    ID = id;
    Party = party;
    Votes = v;
}

string Candidate::GetId()
{
    return ID;
}

string Candidate::GetName()
{
    return Name;
}

string Candidate::GetParty()
{
    return Party;
}

int Candidate::GetVotes()
{
    return Votes;
}

string Candidate::GenerateCandidateID()
{
    ifstream f("Candidates.txt");

    string id, name, party;
    int votes;
    int lastNum = 0;

    if (f)
    {
        while (f >> id >> name >> party >> votes)
        {
            if (id.size() > 1)
            {
                int num = stoi(id.substr(1));
                if (num > lastNum)
                    lastNum = num;
            }
        }
    }
    f.close();

    lastNum++;

    if (lastNum < 10)
        return "C00" + to_string(lastNum);
    else if (lastNum < 100)
        return "C0" + to_string(lastNum);
    else
        return "C" + to_string(lastNum);
}
