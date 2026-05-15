#include <iostream> // input at output lang
#include <string> // para magamit yung string
#include <vector> // dynamic array para automatically mag adjust ng size 
#include <cstdlib>   // library for rand() and srand ()
#include <ctime>     // para magamit yung time() so every time na mag shuffle ng team
#include <limits>   // para maprevent natin yung infinite loop kapag nag enter ng non-numeric char sa menu
using namespace std;

// para mahold ng struct na TeamData yung name, wins and losses ng team
struct TeamData {
    string name;
    int wins = 0;
    int losses = 0;
};

// para mahold yung teams and leaderboard na variables para may paglalagya na ng mga teams at scores
vector<string> teams;
vector<TeamData> leaderboard; 

// 1st fucntion: Register team
void registerTeam() {
    string name;
    cout << "Enter team name: ";
    cin >> name;

    for (string t : teams) {
        if (t == name) { // dinecalre ko na yung t ay name 
            cout << "Team already exists!\n";   // ang gagawin ng loop na to is for every t in teams hahanapin niya kung may kagaya siya sa name na ineenter ng user, kung meron siya mag print siya ng message then
            return; // if team exist balik siya sa menu
        }
    }
    

    teams.push_back(name); // maa-add lang siya sa vector which is yung team, sa dulo siya mag add
    cout << name << " has been registered!\n";
}

// 2nd function: View Teams

void viewTeams() {
    if (teams.empty()) {
        cout << "No teams registered yet.\n";  // ichecheck niya lang if empty yung teams
        return; // pag empty balik siya sa menu
    }
    cout << "\n--- REGISTERED TEAMS ---\n"; // header lang para may style ng konti
    for (size_t i = 0; i < teams.size(); i++) { // dito ay para maprint yung mga teams, may size_t para matic na positive yung i
        cout << i + 1 << ". " << teams[i] << "\n"; // as long as mas mababa yung i sa total teams mag p-print siya, so may i + 1 para mag start sa 1 instead of 0
    }
}

// 3rd function: Delete team
void deleteTeam() {
    if (teams.empty()) { // if team is empty, edi print niya na no teams... then balik siya sa menu
        cout << "No teams registered yet.\n"; 
        return;
    }
    string name;
    cout << "Enter team name to delete: "; // dito is iinput mo yun gusto mong idelete na team
    cin >> name;

    
    bool foundInTeams = false; // ang ginagawa nito is parang switch siya naka false siay sa start since di pa nahahanap yung team na ineneter mo.
    for (size_t i = 0; i < teams.size(); i++) {
        if (teams[i] == name) {
            teams.erase(teams.begin() + i);  // kwanyare nag enter ka ng team na idedelete sa array mo then pang 2 siya edi idedelete nya yung pangatlong team sa array 
            foundInTeams = true; // since nahanap na maga break na yung loop 
            break;
        }
    }

    if (!foundInTeams) {
        cout << "Team not found in registered teams.\n"; // if wala naman mo edi mag rereturn siya sa menu
        return;
    }

    
    for (size_t i = 0; i < leaderboard.size(); i++) {
        if (leaderboard[i].name == name) { // dito naman is ganon rin sa una pero iba yung pagkakarrange nito diba since nakabase sa wins yung arrangment niya 
                                           // so hahnapin niya lagn din yung ienneter mong team then if 2nd siya edi + 2 lang then delete na siya
            leaderboard.erase(leaderboard.begin() + i);
            break;
        }
    }

    cout << "Team '" << name << "' has been successfully deleted!\n";
}

// 4th function: Generate matches
void generateMatches() {
    string password;
    cout << "Enter Admin Password: "; //dito is naglagay lang ako ng password so organizer lang makakapag generate ng match
    cin >> password;

    if (password != "admin123") {
        cout << "Wrong password!\n"; // if mali yung password mo return ka sa menu
        return;
    }

    if (teams.size() < 2) {
        cout << "You need at least 2 teams to generate matches.\n"; // dito is if hindi pa 2 teams edi di siya mag gegenerate ng match since wlaang kalaban
        return; // return siya sa menu since walng kalaban
    }

    vector<string> shuffled_teams = teams; // gumawa lang ako ng copy ng teams para mashuffle siya
    
    srand(time(0)); // dito nagbase ako sa time para mag shuffle siya ng iba iba and naka depend sa time, so every time na mag shuffle siya ng teams iba yung matchup niya

    for (size_t i = shuffled_teams.size() - 1; i > 0; i--) { // sa huli tayo mag simula if size ng team ay 5 edi -1 kase nga 0 - 4 siya so 4 yung dulo
        int j = rand() % (i + 1);                            //then yung i > 0 kase pag 0 na edi tapos na siya mag shuffle then 1-- so each loop mag bawas siay ng 1
        swap(shuffled_teams[i], shuffled_teams[j]); // mag swap lang siya yung i magiging j then yung j magging i.
    }

    cout << "\n--- MATCHES ---\n";
    for (size_t i = 0; i < shuffled_teams.size(); i += 2) { // dito is laging mag iincrement ng 2 since need ng 2 teams par amag match
        if (i + 1 < shuffled_teams.size()) { // dito is chinecheck lang if meron pa bang 2 teams para maglaban so if isa na lang lipat siya sa else
            cout << shuffled_teams[i] << " vs " << shuffled_teams[i+1] << "\n"; //print lagn yung team na maglalaban
        } else {
            cout << shuffled_teams[i] << " (BYE)\n"; //if 3 teams syempre may isang mag bye so advance na siya so swertehan lang, then after maglaban nung 1st team and 2nd team edi lalabanan naman ng nanalo sa unag match yunng may bye.
        }
    }
}

// 5th function: Record win/loss
void addScore() {
    string password;
    cout << "Enter Admin Password: "; //dito is naglagay lang ako ng password so organizer lang makakapag generate ng match
    cin >> password;

    if (password != "admin123") {
        cout << "Wrong password! Access denied.\n"; // if mali yung password mo return ka sa menu
        return; 
    }

    if (teams.empty()) {
        cout << "Please register teams first.\n"; // if team is empty print then balik na sa menu
        return;
    }

    string name;
    cout << "Enter team name: ";
    cin >> name;

    bool registered = false; // ang ginagawa nito is parang switch siya naka false siya sa start since di pa nahahanap yung team na inenter mo.
    for (string t : teams) {
        if (t == name) {
            registered = true; // then if nahanap na siya maa switch siya sa truee then out sa loop
            break;
        }
    }

    if (!registered) {
        cout << "Team not found in registered teams.\n"; //if wla sa team balik sa menu
        return;
    }

    
    int index = -1; // so magsimula tayo sa 0 since -1 
    for (size_t i = 0; i < leaderboard.size(); i++) { //then dito is hahanpin team na inenter mo sa leaderboard
        if (leaderboard[i].name == name) { // then dito pag nahanap na niya edi maiidentify na yung index niya
            index = i; 
            break; // then break na and proceed tayo sa pag add ng scores
        }
    }

    
    if (index == -1) { // If ever na wala tayong nahanap don sa taas na loop and index is still -1 punta tayo rito which will add the team to leaderboard
        leaderboard.push_back({name, 0, 0}); // ito is mag create siya ng new entry which is name, 0 wins, and 0 losses
        index = leaderboard.size() - 1; // kwanyre 4 teams then mag add ka ng 1 edi 5 na then - 1 para mapunta siya sa index 4 which is yung bagong team
    }

    char result;
    cout << "Did they win? (y/n): "; //ask if win or loss
    cin >> result;

    if (result == 'y' || result == 'Y') { // if y or Y ang input edi add sa wins
        leaderboard[index].wins++;
    } else {
        leaderboard[index].losses++; // if n or N ang input edi add sa losses
    }

    cout << "Score saved successfully!\n";
}

// QUICK SORT ALGORITHM FOR LEADERBOARD
int partition(vector<TeamData>& arr, int low, int high) { //ito yung mga teams na hindi pa sorted
    TeamData pivot = arr[high]; // Last team is the pivot
    int i = low - 1; //

    for (int j = low; j < high; j++) {
        // Compare wins for descending order
        if (arr[j].wins > pivot.wins) {  // if the current team has more wins than the pivot swap to the left side of pivot
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]); // ilalagay lang natin yung pivot sa tamang position niya
    return (i + 1); // ibabalik na yung pivot index para sa recursion
}
// QUICK SORT RECURSION
void quickSort(vector<TeamData>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high); // Calculate the pivot point

        quickSort(arr, low, pi - 1);  // aayusin naman natin yung left side ng pivot
        quickSort(arr, pi + 1, high); // aayusin naman natin yung right side ng pivot
    }
}

// 4. View the leaderboard sorted by wins using Quick Sort
void showLeaderboard() {
    cout << "\n--- LEADERBOARD ---\n";
    cout << "TEAM\t\tWINS\tLOSSES\n"; //guamit ng tab para align yung wins and loss sa header
    cout << "------------------------------\n";

    if (leaderboard.empty()) {
        cout << "No matches recorded yet.\n"; // return pag wala pang matches
        return;
    }

   
    quickSort(leaderboard, 0, leaderboard.size() - 1); // isosort muna siya bago pa iprint

    for (const auto& team : leaderboard) {
        cout << team.name << "\t\t" << team.wins << "\t" << team.losses << "\n"; // every team name wil print wins and losses
    }
}

int main() {
    int choice;

    while (true) {
        cout << "\n=== MENU ===\n";
        cout << "1. Register Team\n";
        cout << "2. View Teams\n"; 
        cout << "3. Delete Team\n";
        cout << "4. Generate Matches\n";
        cout << "5. Record Win/Loss\n";
        cout << "6. Show Leaderboard\n";
        cout << "7. Exit\n";
        cout << "Enter choice: ";
        
        
        if (!(cin >> choice)) {
            cout << "Invalid input! Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
            continue;
        }

        if (choice == 1) registerTeam();
        else if (choice == 2) viewTeams();
        else if (choice == 3) deleteTeam();
        else if (choice == 4) generateMatches();
        else if (choice == 5) addScore();
        else if (choice == 6) showLeaderboard();
        else if (choice == 7) {
            cout << "Goodbye!\n";
            break;
        } else {
            cout << "Invalid choice. Try again.\n";
        }
    }
    return 0;
}