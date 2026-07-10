#include "voter.h"
string Voter::GenerateVoterID()
{
    ifstream f("Voters.txt");

    string name, id, pass;
    int age, flag;
    int lastNum = 0;

    if (f)
    {
        while (f >> name >> age >> id >> pass >> flag)
        {
            if (id.size() > 3)
            {
                int num = stoi(id.substr(3));
                if (num > lastNum)
                    lastNum = num;
            }
        }
    }
    f.close();

    lastNum++;

    if (lastNum < 10)
        return "ABC00" + to_string(lastNum);
    else if (lastNum < 100)
        return "ABC0" + to_string(lastNum);
    else
        return "ABC" + to_string(lastNum);
}

void Voter::Login()
{
    string id, Pass;
    string fileName, fileId, filePass;
    int fileAge, fileFlag;
    ifstream f;
    f.open("Voters.txt");
    if (!f)
    {
        cout << "ERROR: File does not exist\n";
        return;
    }

    cout << "Enter ID: ";
    cin >> id;
    cout << "Enter Password: ";
    cin >> Pass;

    while (f >> fileName >> fileAge >> fileId >> filePass >> fileFlag)
    {
        if (id == fileId && Pass == filePass)
        {
            this->ID = fileId;

            if (fileFlag == 1)
            {
                cout << "ERROR: You have already voted!\n";
                f.close();
                return;
            }
            else
            {
                f.close();
                Vote();
                return;
            }
        }
    }

    f.close();
    cout << "ERROR: Invalid Id or Password\n";
}

void Voter::Vote()
{
    ifstream f;
    ofstream f1;

    string id, name, party, cid, pass;
    int votes, votedflag, age;
    Candidate c;
    bool found = false;

    f.open("Candidates.txt");

    if (!f)
    {
        cout << "ERROR: File does not exist\n";
        return;
    }

    cout << left << setw(12) << "ID"
         << setw(15) << "Name"
         << setw(15) << "Party" << endl;

    while (f >> id >> name >> party >> votes)
    {
        cout << left << setw(12) << id
             << setw(15) << name
             << setw(15) << party << endl;
    }
    f.close();

    while (!found)
    {
        cout << "Enter the ID whom you want to vote: ";
        cin >> cid;

        f.open("Candidates.txt");
        while (f >> id >> name >> party >> votes)
        {
            if (id == cid)
            {
                found = true;
                break;
            }
        }
        f.close();

        if (!found)
            cout << "ERROR: Invalid Candidate ID. Try again.\n";
    }

    f.open("Candidates.txt");
    f1.open("temp.txt");

    while (f >> id >> name >> party >> votes)
    {
        if (id == cid)
            votes++;

        f1 << id << " " << name << " " << party << " " << votes << endl;
    }

    f.close();
    f1.close();

    remove("Candidates.txt");
    rename("temp.txt", "Candidates.txt");

    f.open("Voters.txt");
    f1.open("temp.txt");

    while (f >> name >> age >> id >> pass >> votedflag)
    {
        if (id == this->ID)
            votedflag = 1;

        f1 << name << " " << age << " " << id << " " << pass << " " << votedflag << endl;
    }

    f.close();
    f1.close();

    remove("Voters.txt");
    rename("temp.txt", "Voters.txt");

    cout << "SUCCESS: Voted successfully\n";
}

void Voter::Register()
{
    int age, votedflag = 0;
    string name, id, pass;
    fstream f;

    cout << "Enter Name:";
    cin >> name;
    cout << "Enter Age:";
    cin >> age;

    if (age >= 18)
    {
        id = GenerateVoterID();
        cout << "Generated ID:" << id << endl;

        cout << "Enter Password:";
        cin >> pass;

        f.open("Voters.txt", ios::app);
        f << name << " " << age << " " << id << " " << pass << " " << votedflag << "\n";
        f.close();
    }
    else
    {
        cout << "ERROR:Person age should be greater than or equal to 18\n";
    }
}
