#include "Header.h"

#define RESET "\033[0m"

// main build
using namespace std;


class Teams {
public:
    string teamName;
    string lastFive;
    int matchPlayed;
    int wins;
    int loses;
    int goalsFor;
    int goalsAgainst;
    int goalsDifference;
    int points;
};

string leaderboardName;

vector<Teams>leaderboard;

Teams team;// variable given to the teams class is called team so that i can reference this class in my code


void displayLeaderboard();
void addTeam();
void removeTeam();
void addPoints();
void matchesPlayed();
void wins();
void loses();
void goalsFor();
void goalsAgainst();
void goalDifference();
void sortLeaderboard();
void lastFive();
void updateStats();
void simulateMatch();

int main()
{
    int choice;

    cout << "Enter a name for your leaderbord: ";
    cin >> leaderboardName;
    cout << "Good choice!";
    Sleep(1000);
    system("cls");


    // this do loop will run while the answer doesnt equal 6.
    do
    {
        // displays the leaderboard menu
        cout << "\n===== Leaderboard Menu =====\n";
        cout << "1. Display Leaderboard\n";
        cout << "2. Add Team\n";
        cout << "3. Delete Team\n";
        cout << "4. Update Team results\n";
		cout << "5. Simulate Match\n"; 
        cout << "6. Sort Leaderboard\n";
        cout << "7. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice; // takes the input and stores it in the choice variable


        // clears input buffer and handles incorrect input if entered a string
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "\nInvalid choice try again\n";
            Sleep(1200);
            system("cls");
            continue;
        }


        // switch and case statements used when there is a choice in my case for the leaderboard menu
        switch (choice) // takes the value of the choice variable
        {
        case 1:
        {
            displayLeaderboard(); // runs the displayLeaderboard method when the user inputs 1 into the choice variable
            break;

        };
        case 2:
        {
            addTeam();
            displayLeaderboard();
            break;
        };
        case 3:
        {
            removeTeam();
            break;
        };
        case 4:
        {
            updateStats();
            displayLeaderboard();
            break;
        }
        case 5:
        {
			simulateMatch();
            Sleep(2500);
			displayLeaderboard();
            break;
        }
        case 6:
        {
            sortLeaderboard();
            Sleep(1000);
            system("cls");
            displayLeaderboard();
            break;
        }
        case 7:
        {
            cout << "\nExiting Program...\n";
            break;
        }


        default: //handles incorrect input if entered a number
        {
            cout << "\nInvalid choice try again\n";
            Sleep(1200);
            system("cls");

        }
        }
    } while (choice != 7);
    return 0;

}


/// <summary>
/// displays the leaderboard
/// </summary>
void displayLeaderboard()
{
    int rank = 0; // Rank number
    int totalTeams = leaderboard.size();

    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE); // handles text colour

    if (leaderboard.empty())
    {
        cout << "\nTry adding some data\n";
        Sleep(1500);
        system("cls");
    }

    else
    {
        system("cls");
        SetConsoleTextAttribute(hConsole, 14);//changes text colour to yellow
        cout << leaderboardName; // prints leaderboard name
        cout << "\nRank " << "  Name  " << "  Points  " << "  Matches Played  " << "  Wins  " << "  Loses  " << "  GF  " << "  GA  " << "  GD  " << "  Last 5  \n";



        // Displays all the variables in the leaderboard
        for (const auto& team : leaderboard)
        {
            if (rank < 3) {
                SetConsoleTextAttribute(hConsole, 10);//changes text colour to green
            }
            if (rank > totalTeams - 4) {
                SetConsoleTextAttribute(hConsole, 4);//changes text colour to red
            }

            cout << ++rank << setw(11) << team.teamName << setw(6) << team.points << setw(15) << team.matchPlayed << setw(12) << team.wins << setw(9) << team.loses << setw(7) << team.goalsFor << setw(6) << team.goalsAgainst << setw(6) << team.goalsDifference << setw(10) << team.lastFive << RESET << endl;
        }
    };
}


/// <summary>
/// Adds a team to the leaderboard vector.
/// </summary>
void addTeam()
{
    cout << "\nAdd a team name: ";
    cin >> team.teamName;
    leaderboard.push_back({ team.teamName });
    cout << team.teamName << " has been added!";
    Sleep(1500);
    system("cls");
};


/// <summary>
/// Removes a team from the leaderboard vector by iterating through all the elements in the vector then erasing the one that the user picks.
/// </summary>
void removeTeam()
{
    cout << "Remove a team: ";
    cin >> team.teamName;

    if (leaderboard.empty())
    {
        cout << "\nThis team does not exit!\n";
        Sleep(1500);
        system("cls");
        return;
    }

    // Iterates through the leaderboard vector and continues until the iterator is not equal to leaderboard.end() 
    for (auto rTeam = leaderboard.begin(); rTeam != leaderboard.end();)
    {
        if (rTeam->teamName == team.teamName)
        {
            rTeam = leaderboard.erase(rTeam); // Get the valid next iterator
        }
        else
        {
            ++rTeam; // Only increment if no deletion occurred   
        }
    }
    cout << team.teamName << " has been removed!";
    Sleep(1500);
    system("cls");
    displayLeaderboard();
    // This means it goes thorugh all elements in the vector then checks the user input and if it matches with the iterated values it will erase it from the vector
};


/// <summary>
/// adds points to a team based on what the user enters.
/// </summary>
void addPoints()
{
    cout << "How many points did this team earn: ";
    cin >> team.points;

    bool teamFound = false;

    for (auto& addPoints : leaderboard)
    {
        if (addPoints.teamName == team.teamName)
        {
            addPoints.points += team.points;
            teamFound = true;
            return;
        }
    };
    if (!teamFound)
    {
        cout << "No team was found\n";
    }
};


/// <summary>
/// Adds a value to the matches played element to the leaderboard based on the user input
/// </summary>
void matchesPlayed()
{
    cout << "How many matches did this team play: ";
    cin >> team.matchPlayed;

    bool teamFound = false;

    for (auto& addMatches : leaderboard)
    {
        if (addMatches.teamName == team.teamName)
        {
            addMatches.matchPlayed += team.matchPlayed;
            teamFound = true;
            return;
        }
    };
    if (!teamFound)
    {
        cout << "No team was found\n";
    }
};


/// <summary>
/// Adds a value to the wins element to the leaderboard based on the user input
/// </summary>
void wins()
{
    cout << "How many times did this team win: ";
    cin >> team.wins;

    bool teamFound = false;

    for (auto& wins : leaderboard)
    {
        if (wins.teamName == team.teamName)
        {
            wins.wins += team.wins;
            teamFound = true;
            return;
        }
    };
    if (!teamFound)
    {
        cout << "No team was found\n";
    }
};


/// <summary>
/// Adds a value to the loses element to the leaderboard based on the user input
/// </summary>
void loses()
{
    cout << "How many times did this team lose: ";
    cin >> team.loses;

    bool teamFound = false;

    for (auto& lose : leaderboard)
    {
        if (lose.teamName == team.teamName)
        {
            lose.loses += team.loses;
            teamFound = true;
            return;
        }
    };
    if (!teamFound)
    {
        cout << "No team was found\n";
    }
};


/// <summary>
/// Adds a value to the goals for element to the leaderboard based on the user input
/// </summary>
void goalsFor()
{
    cout << "How many times did this team score: ";
    cin >> team.goalsFor;

    bool teamFound = false;

    for (auto& goalfor : leaderboard)
    {
        if (goalfor.teamName == team.teamName)
        {
            goalfor.goalsFor += team.goalsFor;
            teamFound = true;
            return;
        }
    };
    if (!teamFound)
    {
        cout << "No team was found\n";
    }
};


/// <summary>
/// Adds a value to the goals against element to the leaderboard based on the user input
/// </summary>
void goalsAgainst()
{
    cout << "How many times did this team concede: ";
    cin >> team.goalsAgainst;

    bool teamFound = false;

    for (auto& goalAgainst : leaderboard)
    {
        if (goalAgainst.teamName == team.teamName)
        {
            goalAgainst.goalsAgainst += team.goalsAgainst;
            teamFound = true;
            return;
        }
    };
    if (!teamFound)
    {
        cout << "No team was found\n";
    }
};


/// <summary>
/// Automatically adds a value to the goal difference based on the goals for and goals against input
/// </summary>
void goalDifference()
{
    for (auto& goalsDifference : leaderboard)
    {
        if (goalsDifference.teamName == team.teamName) {
            goalsDifference.goalsDifference = goalsDifference.goalsFor - goalsDifference.goalsAgainst;
            return;
        }
    };
};


/// <summary>
/// Will sort the leaderboard based on what the user filters
/// </summary>
void sortLeaderboard()
{
    string sorting;

    cout << "What data set would you like to sort the leaderboard in? (points,wins,loses,goal difference): ";
    cin >> sorting;



    if (sorting == "points")
        sort(leaderboard.begin(), leaderboard.end(), [](const Teams& a, const Teams& b)
            {
                return a.points > b.points;
            });

    if (sorting == "wins")
        sort(leaderboard.begin(), leaderboard.end(), [](const Teams& a, const Teams& b)
            {
                return a.wins > b.wins;
            });
    if (sorting == "loses")
        sort(leaderboard.begin(), leaderboard.end(), [](const Teams& a, const Teams& b)
            {
                return a.loses > b.loses;
            });
    if (sorting == "goal difference")
        sort(leaderboard.begin(), leaderboard.end(), [](const Teams& a, const Teams& b)
            {
                return a.goalsDifference > b.goalsDifference;
            });
    //else 
    //{
     //   cout << "Incorrect data entered try again";
      //  return;
    //}
}


/// <summary>
/// Will display the last 5 results that the user enters
/// </summary>
void lastFive()
{
    cout << "Enter the last results(W/L): ";
    cin >> team.lastFive;

    bool teamFound = false;

    for (auto& fiveResults : leaderboard)
    {
        if (fiveResults.teamName == team.teamName)
        {
            fiveResults.lastFive = team.lastFive;
            teamFound = true;
            return;
        }
    };
    if (!teamFound)
    {
        cout << "No team was found\n";
    }
};

/// <summary>
/// automaticly updates results based on the football points system
/// </summary>
void updateStats()
{
    cout << "Enter the team name you would like to update: ";
    cin >> team.teamName;
    string win;

    bool teamFound = false;

    for (auto& update : leaderboard)
    {
        if (update.teamName == team.teamName)
        {
            cout << "Did the team win or lose? (win/lose): ";
            cin >> win;

            if (win == "win")
            {
                update.wins++;
                update.points += 3;
                update.matchPlayed++;
                goalsFor();
				goalsAgainst();
                goalDifference();
            }
            else
            {
                update.loses++;
                update.matchPlayed++;
				goalsFor();
				goalsAgainst();
                goalDifference();
            }

            teamFound = true;
            return;
        }
    };

    if (!teamFound)
    {
        cout << "No team was found\n";
        Sleep(1000);
    }

}

int randomScore()
{
    return rand() % 5;
} 
/// <summary>
/// simulates a match between two teams and adds result to the leaderboard
/// </summary>
void simulateMatch()
{
    string team1, team2;
    bool foundTeam1 = false, foundTeam2 = false;
	int firstHalfTimeScore1 = randomScore(), firstHalfTimeScore2 = randomScore();
	int secondHalfTimeScore1 = randomScore(), secondHalfTimeScore2 = randomScore();
	int team1Score, team2Score;
	team1Score = firstHalfTimeScore1 + secondHalfTimeScore1;
	team2Score = firstHalfTimeScore2 + secondHalfTimeScore2;


    cout << "Enter the first team: ";
    cin >> team1;
    cout << "Enter the second team: "; 
    cin >> team2;


    for (auto& teams : leaderboard) {
        if (teams.teamName == team1) {
            foundTeam1 = true;

        }
        if (teams.teamName == team2) {
            foundTeam2 = true;
        }
    }

    if (foundTeam1 && foundTeam2) {
        cout << "Simulating "<< team1<< " vs " << team2;	
        
        cout << "\nFirst half time score: " << team1 << " " << firstHalfTimeScore1 << " - " << firstHalfTimeScore2 << " " << team2;
        Sleep(2000);
	    cout << "\nFulltime score: " << team1 << " " << team1Score << " - " << team2Score << " " << team2;
    
        for (auto& teams : leaderboard) 
        {
            if (teams.teamName == team1) 
            {
                teams.matchPlayed++;
                teams.goalsFor += team1Score;
                teams.goalsAgainst += team2Score;
				teams.goalsDifference = teams.goalsFor - teams.goalsAgainst;
                if (team1Score > team2Score) 
                {
                    teams.wins++;
                    teams.points += 3;
                }
                else if (team1Score < team2Score) 
                {
                    teams.loses++;
                }
            }
            if (teams.teamName == team2) 
            {
                teams.matchPlayed++;
                teams.goalsFor += team2Score;
                teams.goalsAgainst += team1Score;
				teams.goalsDifference = teams.goalsFor - teams.goalsAgainst;
                if (team1Score < team2Score) 
                {
                    teams.wins++;
                    teams.points += 3;
                }
                else if (team1Score > team2Score) 
                {
                    teams.loses++;
                }
            }
            if (team1Score == team2Score) 
            {
                teams.points++;
            }
        }
    }

    else {
        cout << "One or both teams not found!";
    }


}
//extended functionality could be:
//last 5 matches - Done
//highlight top 3 teams - DONE
//highlight bottom 3 teams - DONE