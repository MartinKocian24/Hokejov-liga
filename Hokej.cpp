#include <iostream>
#include <string>
#include "Hokej.h"

using namespace std;

Person::Person()
{

}
Person::~Person()
{

}

int Player::totalPlayerCount = 0;
Player::Player(int a, int j)
{
    this->age = a;
    this->jerseyNumber = j;
    Player::totalPlayerCount += 1;
}

Player::~Player()
{
    Player::totalPlayerCount -= 1;
}

int Player::GetAge()
{
    return this->age;
}

int Player::GetJerseyNumber()
{
    return this->jerseyNumber;
}

int Player::GetTotalPlayerCount()
{
    return Player::totalPlayerCount;
}

Referee::Referee(string n, int p)
{
    this->name = n;
    this->penalties = p;
}

int Referee::GetPenaltyCount()
{
    return this->penalties;
}

string Referee::GetName()
{
    return this->name;
}

void Referee::Display()
{
    cout << "Rozhodčí " << this->GetName() << " odpískal " << this->GetPenaltyCount() << " vyloučení." << endl;
}

Forward::Forward(int a, int j, int g, int as) : Player(a, j)
{
    this->goals = g;
    this->assists = as;
}

int Forward::GetGoals()
{
    return this->goals;
}

int Forward::GetAssists()
{
    return this->assists;
}

int Forward::GetPoints()
{
    return this->goals + this->assists;
}

void Forward::Display()
{
    cout << "Útočník s číslem dresu " << this->GetJerseyNumber() << " vstřelil " << this->GetGoals() <<
    " gólů, " << this->GetAssists() << " asistencí a dohromady má " << this->GetPoints() << " bodů." << endl;
}

Defender::Defender(int a, int j, int b, int bc) : Player(a, j)
{
    this->blockedShots = b;
    this->bodychecks = bc;
}

int Defender::GetBlocks()
{
    return this->blockedShots;
}

int Defender::GetHits()
{
    return this->bodychecks;
}

void Defender::Display()
{
    cout << "Obránce s číslem dresu " << this->GetJerseyNumber() << " zblokoval " << this->GetBlocks() << " střel a rozdal " <<
    this->GetHits() << " bodychecků." << endl;
}

Goalkeeper::Goalkeeper(int a, int j, double s, int g) : Player(a, j)
{
    this->savePercentage = s;
    this->goalsAgainst = g;
}

double Goalkeeper::GetSavePercentage()
{
    return this->savePercentage;
}

int Goalkeeper::GetGoalsAgainst()
{
    return this->goalsAgainst;
}

void Goalkeeper::Display()
{
    cout << "Brankář s číslem dresu " << this->GetJerseyNumber() << " má úspěšnost zákroků " << this->GetSavePercentage() << 
    " % a dohromady dostal " << this->GetGoalsAgainst() << " gólů." << endl;
}

Team::Team(string n, int m)
{
    this->name = n;
    this->maxPlayers = m;
    this->roster = new Player*[maxPlayers];
    this->currentCount = 0;
}

Team::~Team()
{
    for (int i = 0; i < this->currentCount; i++)
    {
        delete roster[i];
    }
    delete[] this->roster;
}

string Team::GetName()
{
    return this->name;
}

void Team::AddPlayer(Player *p)
{
    if (this->currentCount < this->maxPlayers)
    {
        this->roster[this->currentCount] = p;
        this->currentCount++;
    }
    else
    {
        cout << "Tým už je plný." << endl;
    }
}

void Team::Print()
{
    cout << "Tým " << this->name << " má " << this->currentCount << " hráčů." << endl;
}

void Team::Print(bool detail)
{
    this->Print();
    if (detail)
    {
        cout << "Soupiska" << endl;
        for (int i = 0; i < this->currentCount; i++)
        {
            this->roster[i]->Display();
        }
    }
}

League::League(string n, int m)
{
    this->name = n;
    this->maxTeams = m;
    this->teams = new Team*[maxTeams];
    this->currentCount = 0;
}

League::~League()
{
    for (int i = 0; i < this->currentCount; i++)
    {
        delete teams[i];
    }
    delete[] this->teams;
}

string League::GetName()
{
    return this->name;
}

int League::GetTeamCount()
{
    return this->currentCount;
}

void League::AddTeam(Team *t)
{
    if (this->currentCount < this->maxTeams)
    {
        this->teams[this->currentCount] = t;
        this->currentCount++;
    }
    else
    {
        cout << "Liga už je plná." << endl;
    }
}

void League::PrintLeague()
{
    cout << "Liga " << this->name << " má " << this->currentCount << " týmů." << endl;
}

Match::Match(Team* h, Team* a)
{
    this->homeTeam = h;
    this->awayTeam = a;
    this->homeScore = 0;
    this->awayScore = 0;
}

void Match::SimGoals(int h, int a)
{
    this->homeScore = h;
    this->awayScore = a;

    cout << "Skóre:" << endl;
    cout << "Domácí : " << this->homeScore << "\tHosté : " << this->awayScore << endl;
}

void Match::PrintMatch()
{
    cout << "Zápas: " << this->homeTeam->GetName() << " vs " << this->awayTeam->GetName() << endl;
}