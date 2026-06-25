#include <iostream>
#include <string>

using namespace std;

class Person                    
{
public:
    Person();
    virtual ~Person();

    virtual void Display() = 0;
};

class Player : public Person       
{
private:
    static int totalPlayerCount;
    int age;
    int jerseyNumber;
public:
    Player(int a, int j);
    ~Player();
    
    int GetAge();
    static int GetTotalPlayerCount();
    int GetJerseyNumber();
};

class Referee : public Person
{
private:
    std::string name;
    int penalties; 
public:
    Referee(std::string n, int p);

    int GetPenaltyCount();
    std::string GetName();
    virtual void Display() override;
};

class Forward : public Player
{
private:
    int goals; 
    int assists;
public:
    Forward(int a, int j, int g, int as);

    int GetGoals();
    int GetAssists();
    int GetPoints();
    virtual void Display() override;
};

class Defender : public Player
{
private:
    int blockedShots;
    int bodychecks;
public:
    Defender(int a, int j, int b, int bc);

    int GetBlocks();
    int GetHits();
    virtual void Display() override;
};

class Goalkeeper : public Player
{
private:
    double savePercentage;
    int goalsAgainst;
public:
    Goalkeeper(int a, int j, double s, int g);

    double GetSavePercentage();
    int GetGoalsAgainst();
    virtual void Display() override;
};

class Team
{
private:
    std::string name;
    Player** roster;   
    int maxPlayers;
    int currentCount;
public:
    Team(std::string n, int m);
    ~Team();

    std::string GetName();
    void AddPlayer(Player *p);
    void Print();
    void Print(bool detail);
};

class League
{
private:
    std::string name;
    Team** teams;
    int maxTeams;
    int currentCount;
public:
    League(std::string n, int m);
    ~League();

    std::string GetName();
    int GetTeamCount();
    void AddTeam(Team *t);
    void PrintLeague();
};

class Match
{
private:
    Team* homeTeam;
    Team* awayTeam;
    int homeScore;
    int awayScore;
public:
    Match(Team* h, Team* a);

    void SimGoals(int h, int a);
    void PrintMatch();
};