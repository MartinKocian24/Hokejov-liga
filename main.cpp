#include <iostream>
#include <string>
#include <cstdlib>
#include "Hokej.h"

using namespace std;

int main() {
    srand(time(0));

    League *myLeague = new League("Tipsport Extraliga", 14);

    Team *teamList[14] = {
        new Team("HC Sparta Praha", 25), new Team("HC Oceláři Třinec", 25), new Team("HC Olomouc", 25), new Team("HC Kometa Brno", 25),
        new Team("Bílí Tygři Liberec", 25), new Team("Rytíři Kladno", 25), new Team("HC Banes České Budějovice", 25), new Team("HC Dynamo Pardubice", 25),
        new Team("Mountfield Hradec Králové", 25), new Team("HC Škoda Plzeň", 25), new Team("BK Mladá Boleslav", 25), new Team("HC Verva Litvínov", 25), 
        new Team("HC Energie Karlovy Vary", 25), new Team("HC Vítkovice Ridera", 25)
    };

    for (int i = 0; i < 14; i++) 
    {
        myLeague->AddTeam(teamList[i]);
    }

    for (int i = 0; i < 14; i++) 
    {
        for (int j = 0; j < 2; j++) 
        {
            int age = 18 + (rand() % 22); 
            int jersey = 1 + (rand() % 99); 
            double savePercentage = 80.0 + (rand() % 200) / 10.0; 
            int goalsAgainst = 2 + (rand() % 80);
            
            teamList[i]->AddPlayer(new Goalkeeper(age, jersey, savePercentage, goalsAgainst));
        }

        for (int j = 0; j < 6; j++) 
        {
            int age = 18 + (rand() % 22);
            int jersey = 1 + (rand() % 99);
            int blocks = 10 + (rand() % 100);
            int hits = 20 + (rand() % 150); 
            
            teamList[i]->AddPlayer(new Defender(age, jersey, blocks, hits));
        }

        for (int j = 0; j < 12; j++) 
        {
            int age = 18 + (rand() % 22);
            int jersey = 1 + (rand() % 99);
            int goals = 6 + (rand() % 35);  
            int assists = 6 + (rand() % 50); 
            
            teamList[i]->AddPlayer(new Forward(age, jersey, goals, assists));
        }
    }
    myLeague->PrintLeague();

    cout << "\nCelkový počet hokejistů v systému: " << Player::GetTotalPlayerCount() << endl;

    cout << "\nStatistiky hráčů týmu: " << teamList[13]->GetName() << endl;
    teamList[13]->Print(true); 

    cout << "\nZápas kola" << endl;
    Match *currentMatch = new Match(teamList[0], teamList[1]);
    
    currentMatch->PrintMatch();
    currentMatch->SimGoals(rand() % 6, rand() % 6);

    cout << "\nStatistiky rozhodčího" << endl;
    Referee *ref = new Referee("Olin Brada", rand() % 10);
    ref->Display();

    delete myLeague;
    delete ref;
    delete currentMatch;
    return 0;
}