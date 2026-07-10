#include "admin.h"
void Admin::Login()
{
    string id, pass;
    ifstream f;
    cout << "Enter Admin ID:";
    cin >> AdminId;
    cout << "Enter Password:";
    cin >> Password;

    f.open("Admin.txt");

    if (!f)
    {
        cout << "ERROR:File does not exist\n";
        return;
    }

    f >> id >> pass;

    if (AdminId == id && Password == pass)
        DisplayMenu();
    else
        cout << "ERROR:Invalid Id or Password\n";
}

void Admin::DisplayMenu()
{
    int ch;

M:
    cout << "Enter:\n1.Add Candidate\n2.View Results\n3.Reset Votes\n4.Register Voter\n5.Exit\nEnter:";
    cin >> ch;

    switch (ch)
    {
        case 1:
            AddCandidate();
            goto M;
        case 2:
            ViewResults();
            goto M;
        case 3:
            ResetVotes();
            goto M;
        case 4:
            AddVoter();
            goto M;
        case 5:
            cout << "Thank You\n";
            break;
        default:
            cout << "ERROR:Invalid Choice\n"; goto M;
    }
}

void Admin::AddCandidate()
{
    fstream f;
    string Party, Id, Name;
    int Votes = 0;

    cin.ignore();
    cout << "Enter Name of the candidate:";
    getline(cin, Name);

    Candidate c;
    Id = c.GenerateCandidateID();

    cout << "Generated ID:" << Id << endl;

    cout << "Enter Party:";
    cin >> Party;

    f.open("Candidates.txt", ios::app);
    f << Id << " " << Name << " " << Party << " " << Votes << "\n";
    f.close();
}

void Admin::AddVoter()
{
    Voter v;
    v.Register();
}

void Admin::ViewResults()
{
    ifstream f;
    int TempTotalVotes = 0, TotalVotes = -1;
    string Name, Party, ID;
    Candidate c;

    f.open("Candidates.txt");

    if (!f)
    {
        cout << "ERROR:File not found\n";
        return;
    }

    while (f >> ID >> Name >> Party >> TempTotalVotes)
    {
        if (TotalVotes < TempTotalVotes)
        {
            TotalVotes = TempTotalVotes;
            c.SetData(Name, ID, Party, TotalVotes);
        }
    }
    f.close();

    cout << "Winner:\nCandidate Name:" << c.GetName()
         << "\nCandidate Party:" << c.GetParty()
         << "\nCandidate Votes:" << c.GetVotes() << endl;
}

void Admin::ResetVotes()
{
    ifstream f;
    ofstream f1;

    string Name, Id, Party;
    int Votes;

    f.open("Candidates.txt");

    if (!f)
    {
        cout << "ERROR:File does not exist\n";
        return;
    }

    f1.open("temp.txt");

    while (f >> Id >> Name >> Party >> Votes)
    {
        Votes = 0;
        f1 << Id << " " << Name << " " << Party << " " << Votes << "\n";
    }

    f.close();
    f1.close();

    remove("Candidates.txt");
    rename("temp.txt", "Candidates.txt");
}
