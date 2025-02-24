#include "Header.h"

#define RESET "\033[0m"

using namespace std;

// Definition of a Teams class to represent each team's data
class Teams 
{
public:
    string teamName; // Team's name
    string lastFive; // Last 5 results (W/L/D)
    int matchPlayed; // Total matches played by the team
    int wins; // Number of wins
    int losses; // Number of losses
    int goalsFor; // Number of goals scored by the team
    int goalsAgainst; // Number of goals conceded
    int goalsDifference; // Goal difference (GF - GA)
    int points; // Points 
};

// Global variable to store the leaderboard name
string leaderboardName;

// Vector to store the list of teams and their data
vector<Teams> leaderboard;

// A temporary variable to hold the team data for manipulation
Teams team;

// Function declarations
void displayLeaderboard();
void addTeam();
void removeTeam();
void goalsFor();
void goalsAgainst();
void goalDifference();
void sortLeaderboard();
void updateStats();
void simulateMatch();

int main()
{
    srand(time(NULL)); // Seeds the random number generator for generating random match results
    int choice;

    // Get the leaderboard name from user input
    cout << "Welcome to the Leaderboard Program!\n";
    cout << "Rules: \n";
    cout << "1. Teams earn 3 points for a win, 1 point for a draw, and 0 points for a loss.\n";
    cout << "2. The leaderboard is sorted based on points, wins, losses, and goal difference.\n";
    cout << "3. The last 5 results are displayed as W (win), L (loss), and D (draw).\n";
    cout << "4. The leaderboard displays the top 3 teams in green and the bottom 3 teams in red.\n";
    cout << "5. No spaces between names.\n";
    cout << "6. Teams are case sensitive.\n\n";
    cout << "Enter a name for your leaderboard: ";
    getline(cin ,leaderboardName);
    cout << "Good choice!";
    Sleep(1000); // Pauses the program for 1 second
    system("cls"); // Clears the console screen

    // Loop displaying menu options until the user chooses to exit
    do
    {
        // Display the leaderboard menu
        cout << "\n===== Leaderboard Menu =====\n";
        cout << "1. Display Leaderboard\n";
        cout << "2. Add Team\n";
        cout << "3. Delete Team\n";
        cout << "4. Update Team results\n";
        cout << "5. Simulate Match\n";
        cout << "6. Sort Leaderboard\n";
        cout << "7. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice; // Store user's input into the choice variable

        // Input validation: If the user enters something other than an integer. Clears and ignore the input
        if (cin.fail()) 
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "\nInvalid choice try again\n";
            Sleep(1200);
            system("cls");
            continue;
        }

        // Using a switch and case to handle user menu selection
        switch (choice) 
        {
        case 1:
            displayLeaderboard(); // Call function to display leaderboard
            break;
        case 2:
            addTeam(); // Add a new team to the leaderboard
            displayLeaderboard(); // Show updated leaderboard
            break;
        case 3:
            removeTeam(); // Remove a team from the leaderboard
            break;
        case 4:
            updateStats(); // Update team results (win or loss)
            displayLeaderboard(); // Show updated leaderboard
            break;
        case 5:
            simulateMatch(); // Simulate a match between two teams
            Sleep(2500); // Wait 2.5 seconds before showing updated leaderboard
            displayLeaderboard(); // Show updated leaderboard
            break;
        case 6:
            sortLeaderboard(); // Sort the leaderboard based on different criteria (points, wins, etc.)
            Sleep(1000);
            system("cls");
            displayLeaderboard(); // Show sorted leaderboard
            break;
        case 7:
            cout << "\nExiting Program...\n"; // Exit message
            break;
        default:
            cout << "\nInvalid choice, try again\n"; // Handle invalid input
            Sleep(1200);
            system("cls");
        }
    } while (choice != 7); // Continue until user selects option 7 to exit
    return 0; // Exit the program
}


/// <summary>
/// Function to display the leaderboard
/// </summary>
void displayLeaderboard()
{
    int rank = 0; // Variable to keep track of ranking
    int totalTeams = leaderboard.size(); // Get the total number of teams in the leaderboard

    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE); // Handle for text color customization. Reference - https://stackoverflow.com/questions/4053837/colorizing-text-in-the-console-with-c

    // If the leaderboard is empty, show a message prompting the user to add teams
    if (leaderboard.empty()) 
    {
        cout << "\nTry adding some data\n";
        Sleep(1500);
        system("cls");
    }
    else 
    {
        system("cls"); // Clear the screen before displaying leaderboard
        SetConsoleTextAttribute(hConsole, 14); // Set text color to yellow for the leaderboard header
        cout << leaderboardName; // Display the leaderboard's name
        cout << "\nRank " << "  Name  " << "  Points  " << "  Matches Played  " << "  Wins  " << "  Losses  " << "  GF  " << "  GA  " << "  GD  " << "  Last 5  \n";

        // Loop through each team in the leaderboard and display their stats
        for (const auto& team : leaderboard) 
        {
            if (rank < 3) 
            {
                SetConsoleTextAttribute(hConsole, 10); // Set text color to green for top 3 teams
            }
            if (rank > totalTeams - 4) 
            {
                SetConsoleTextAttribute(hConsole, 4); // Set text color to red for bottom 3 teams
            }

            // Display team statistics with proper formatting
            cout << ++rank << setw(11) << team.teamName << setw(6) << team.points << setw(15) << team.matchPlayed << setw(12) << team.wins << setw(10) << team.losses << setw(7) << team.goalsFor << setw(6) << team.goalsAgainst << setw(6) << team.goalsDifference << setw(10) << team.lastFive << RESET << endl;
        }
    }
}


/// <summary>
/// Function to add a team to the leaderboard
/// </summary>
void addTeam()
{
    bool teamExists = false;
    cout << "\nAdd a team name: ";
    cin >> team.teamName; // Get team name from user

    for (const auto& existingTeam : leaderboard)
    {
        if (existingTeam.teamName == team.teamName)
        {
            teamExists = true;
            break;
        }
    }
    if (teamExists) {
        cout << "This team already exists\n";
    }
    else 
    {
        leaderboard.push_back({ team.teamName }); // Add the new team to the leaderboard
        cout << team.teamName << " has been added!"; // Notify user that the team has been added
    }

    Sleep(1500); // Pause for 1.5 seconds
    system("cls"); // Clear the screen
}


/// <summary>
/// Function to remove a team from the leaderboard
/// </summary>
void removeTeam()
{
    cout << "Remove a team: ";
    cin >> team.teamName; // Get team name to be removed from user

    bool teamFound = false;

    if (leaderboard.empty()) 
    {
        cout << "\nThis team does not exist!\n"; // If leaderboard is empty notify user
        Sleep(1500);
        system("cls");
        return;
    }
    for (auto& remove : leaderboard) 
    {
        if (remove.teamName == team.teamName) 
        {
			teamFound = true; // Team found
		}
	}

    // Iterate through leaderboard and remove the team if found
    for (auto rTeam = leaderboard.begin(); rTeam != leaderboard.end();) 
    {
        if (rTeam->teamName == team.teamName) 
        {
            rTeam = leaderboard.erase(rTeam); // Erase team from the leaderboard vector
        }
        else 
        {
            ++rTeam; // Move to the next team
        }
    }
    if (!teamFound) 
    {
        cout << "No team was found\n";
    }
    else if(teamFound)
    {
        cout << team.teamName << " has been removed!"; // Notify user that the team has been removed
    }
    
    Sleep(1500);
    system("cls");
    displayLeaderboard(); // Show the updated leaderboard
}


/// <summary>
/// Function to update the Goals For stat for a team
/// </summary>
void goalsFor()
{

    bool teamFound = false;
    cout << "How many times did this team score: ";
    cin >> team.goalsFor; // Get the number of goals scored by the team

    while(cin.fail() || team.goalsFor < 0)
    {
        cin.clear(); // Clear error state
        cin.ignore(10000, '\n'); // Ignore the rest of the invalid input
        cout << "Incorrect data entered try again: ";
        cin >> team.goalsFor;
    }



    // Find the team in the leaderboard and update goalsFor
    for (auto& goalfor : leaderboard) 
    {
        if (goalfor.teamName == team.teamName) 
        {
            goalfor.goalsFor += team.goalsFor; // Add to the teams goalsFor
            teamFound = true;
            return;
        }
    }

    // If no team found notify the user
    if (!teamFound) 
    {
        cout << "No team was found\n";
    }
}


/// <summary>
/// Function to update the Goals Against stat for a team
/// </summary>
void goalsAgainst()
{ 
    bool teamFound = false;
    cout << "How many times did this team concede: ";
    cin >> team.goalsAgainst; // Get the number of goals conceded by the team

    while (cin.fail() || team.goalsAgainst < 0)
    {
        cin.clear(); // Clear error state
        cin.ignore(10000, '\n'); // Ignore the rest of the invalid input
        cout << "Incorrect data entered try again: ";
        cin >> team.goalsAgainst;
    }

    // Find the team in the leaderboard and update goalsAgainst
    for (auto& goalAgainst : leaderboard) 
    {
        if (goalAgainst.teamName == team.teamName) 
        {
            goalAgainst.goalsAgainst += team.goalsAgainst; // Add to the teams goalsAgainst
            teamFound = true;
            return;
        }
    }

    // If no team found notify the user
    if (!teamFound) {
        cout << "No team was found\n";
    }
}


/// <summary>
/// Function to calculate and update the goal difference for a team
/// </summary>
void goalDifference()
{
    // Calculate the goal difference for each team and update it in the leaderboard
    for (auto& goalsDifference : leaderboard) 
    {
        if (goalsDifference.teamName == team.teamName) 
        {
            goalsDifference.goalsDifference = goalsDifference.goalsFor - goalsDifference.goalsAgainst; // Goal difference calculation
            return;
        }
    }
}


/// <summary>
/// Function to sort the leaderboard based on user input
/// </summary>
void sortLeaderboard()
{
    string sorting;

    cout << "What data set would you like to sort the leaderboard in? (points,wins,losses,GD): ";
    cin >> sorting; // Get sorting criteria from user

    // Sort based on selected criteria
    if (sorting == "points") 
    {
        sort(leaderboard.begin(), leaderboard.end(), [](const Teams& a, const Teams& b) 
            {
            return a.points > b.points; // Sort by points
            });
    }
    else if (sorting == "wins") 
    {
        sort(leaderboard.begin(), leaderboard.end(), [](const Teams& a, const Teams& b) 
            {
            return a.wins > b.wins; // Sort by wins
            });
    }
    else if (sorting == "losses") 
    {
        sort(leaderboard.begin(), leaderboard.end(), [](const Teams& a, const Teams& b) 
            {
            return a.losses > b.losses; // Sort by losses
            });
    }
    else if (sorting == "GD") 
    {
        sort(leaderboard.begin(), leaderboard.end(), [](const Teams& a, const Teams& b) 
            {
            return a.goalsDifference > b.goalsDifference; // Sort by goal difference
            });
    }
    else 
    {
        cout << "Incorrect data entered try again"; // Invalid input
        Sleep(2000);
        return;
    }
}


/// <summary>
/// Function to update stats for a particular team (win/lose)
/// </summary>
void updateStats()
{
    cout << "Enter the team name you would like to update: ";
    cin >> team.teamName; // Get team name from user
    string win;

    bool teamFound = false;

    // Loop through the leaderboard to find the team
    for (auto& update : leaderboard) 
    {
        if (update.teamName == team.teamName) 
        {
            teamFound = true; // Team found

            cout << "Did the team win or lose? (win/lose): ";
            cin >> win; // Get win/lose input from user

            // Update stats based on win or lose result
            if (win == "win") 
            {
                update.wins++;
                update.points += 3;
                update.matchPlayed++;
                update.lastFive += "W";
                goalsFor();
                goalsAgainst();
                goalDifference();
            }
            else if (win == "lose") 
            {
                update.losses++;
                update.matchPlayed++;
                update.lastFive += "L";
                goalsFor();
                goalsAgainst();
                goalDifference();
            }
            else 
            {
                cout << "Incorrect data entered, try again.\n";
                Sleep(2000);
                return;
            }

            // Ensure the last 5 results string doesn't exceed 5 characters
            if (update.lastFive.size() > 5) 
            {
                update.lastFive.erase(0, 1); // Remove the oldest match result
            }
        }
    }

    // If the team is not found notify the user
    if (!teamFound) 
    {
        cout << "No team was found\n";
        Sleep(1000);
    }
}


/// <summary>
/// Function to generate a random score for a match
/// </summary>
int randomScore()
{
    return rand() % 5; // Generate a random score between 0 and 4
}


/// <summary>
/// Function to simulate a match between two teams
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

    // Get the names of the teams playing the match
    cout << "Enter the first team: ";
    cin >> team1;
    cout << "Enter the second team: ";
    cin >> team2;

    // Ensure that the two teams are not the same
    if (team1 == team2) {
        cout << "Teams cannot play against themselves!";
        return;
    }

    // Check if the teams exist in the leaderboard
    for (auto& teams : leaderboard) 
    {
        if (teams.teamName == team1) 
        {
            foundTeam1 = true;
        }
        if (teams.teamName == team2) 
        {
            foundTeam2 = true;
        }
    }

    // If both teams exist, simulate the match and update stats
    if (foundTeam1 && foundTeam2) 
    {
        cout << "Simulating " << team1 << " vs " << team2;

        cout << "\nFirst half time score: " << team1 << " " << firstHalfTimeScore1 << " - " << firstHalfTimeScore2 << " " << team2;
        Sleep(2000); // Wait for 2 seconds to simulate half-time

        cout << "\nFulltime score: " << team1 << " " << team1Score << " - " << team2Score << " " << team2;

        // Update team stats based on the match result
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
                    teams.lastFive += "W"; // Win
                }
                else if (team1Score < team2Score)
                {
                    teams.losses++;
                    teams.lastFive += "L"; // Loss
                }
                else
                {
                    teams.points++;
                    teams.lastFive += "D"; // Draw
                }
            }

            if (teams.lastFive.size() > 5)
            {
                teams.lastFive.erase(0, 1); // Ensure the last five results string doesn't exceed 5 characters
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
                    teams.lastFive += "W"; // Win
                }
                else if (team1Score > team2Score)
                {
                    teams.losses++;
                    teams.lastFive += "L"; // Loss
                }
                else
                {
                    teams.points++;
                    teams.lastFive += "D"; // Draw
                }
            }

            if (teams.lastFive.size() > 5)
            {
                teams.lastFive.erase(0, 1); // Ensure the last five results string doesn't exceed 5 characters
            }
        }
    }
    else 
    {
        cout << "One or both teams not found!";
    }
}
