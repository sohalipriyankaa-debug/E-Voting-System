#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
using namespace std;

class User {
private:
    string username, password;
public:
    User(string u, string p) {
        username = u;
        password = p;
    }
    string getUsername() const {
        return username;
    }
    bool checkPassword(string p) const {
        return password == p;
    }
    string getPassword() const {
        return password;
    }
    virtual string getRole() const = 0;
    virtual ~User() {}
};

class Voter : public User {
private:
    string voterID, name, email;
    bool voted;
    int candidateID;
public:
    Voter(string id, string n, string u, string e,
          string p, bool v = false, int c = 0)
        : User(u, p) {
        voterID = id;
        name = n;
        email = e;
        voted = v;
        candidateID = c;
    }
    string getRole() const override {
        return "Voter";
    }
    string getID() const {
        return voterID;
    }
    string getName() const {
        return name;
    }
    string getEmail() const {
        return email;
    }
    bool hasVoted() const {
        return voted;
    }
    int getCandidateID() const {
        return candidateID;
    }
    void cast(int id) {
        voted = true;
        candidateID = id;
    }
};

class Candidate {
private:
    int id;
    string name, party, profile;
public:
    Candidate(int i, string n, string p, string d) {
        id = i;
        name = n;
        party = p;
        profile = d;
    }
    int getID() const {
        return id;
    }
    string getName() const {
        return name;
    }
    string getParty() const {
        return party;
    }
	string getProfile() const {
        return profile;
    }
};

class ElectionSystem {
private:
    vector<Voter> voters;
    vector<Candidate> candidates;
    void saveData() {
        ofstream file("voters.txt");
        for (int i = 0; i < voters.size(); i++) {
            file << voters[i].getID() << "|"
                 << voters[i].getName() << "|"
                 << voters[i].getUsername() << "|"
                 << voters[i].getEmail() << "|"
                 << voters[i].getPassword() << "|"
                 << voters[i].hasVoted() << "|"
                 << voters[i].getCandidateID() << endl;
        }
        file.close();
    }
    void loadData() {
        ifstream file("voters.txt");
        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string id, name, username, email, password;
            string voted, candidate;
            if (!getline(ss, id, '|') ||
                !getline(ss, name, '|') ||
                !getline(ss, username, '|') ||
                !getline(ss, email, '|') ||
                !getline(ss, password, '|') ||
                !getline(ss, voted, '|') ||
                !getline(ss, candidate, '|'))
                continue;
            voters.push_back(Voter(id, name, username, email,
                password, voted == "1", stoi(candidate)));
        }
        file.close();
    }

    void showCandidates() {
        cout << "\n========== CANDIDATES ==========\n";
        for (int i = 0; i < candidates.size(); i++) {
            cout << "\nCandidate ID: " << candidates[i].getID();
            cout << "\nname: " << candidates[i].getName();
            cout << "\nParty: " << candidates[i].getParty();
            cout << "\nProfile: " << candidates[i].getProfile();
            cout << "\n-----------------------------\n";
        }
    }
    void registerVoter() {
        string name, username, email, password, confirm;
        cout << "\n========== CREATE ACCOUNT ==========\n";
        cout << "Full Name: ";
        getline(cin, name);
        cout << "Choose Username: ";
        getline(cin, username);
        for (int i = 0; i < voters.size(); i++) {
            if (voters[i].getUsername() == username) {
                cout << "Username already exists!\n";
                return;
            }
        }
        cout << "Email: ";
        getline(cin, email);
        cout << "Create Password: (password lngth must be 8 )";
        getline(cin, password);
        cout << "Confirm Password: ";
        getline(cin, confirm);
        if (name.empty() || username.empty() ||
            email.empty() || password.empty()) {
            cout << "Please fill all Fields!\n";
            return;
        }
        if (password.length() < 8 || password != confirm) {
            cout << "ccheck password length and confirmation!\n";
            return;
        }
        string id = "EV" + to_string(1001 + voters.size());
        voters.push_back(Voter(id, name, username, email, password));
        saveData();
        cout << "\nRegistration Successful!\n";
        cout << "Your Demo Voter ID: " << id << endl;
    }
    int loginVoter() {
        string username, password;
        cout << "\n========== VOTER LOGIN ==========\n";
        cout << "Username: ";
        getline(cin, username);
        cout << "Password: ";
        getline(cin, password);
        for (int i = 0; i < voters.size(); i++) {
            if (voters[i].getUsername() == username &&
                voters[i].checkPassword(password)) {
                cout << "\nLogin Successfull!\n";
                cout << "Welcome, " << voters[i].getName() << "!\n";
                return i;
            }
        }
        cout << "Invalid Username or passwrd!\n";
        return -1;
    }
    void castVote(int index) {
        if (voters[index].hasVoted()) {
            cout << "\nYou have already voted!\n";
            return;
        }
        showCandidates();
        int id;
        cout << "\nSelect Candidate ID: ";
        cin >> id;
        cin.ignore(10000, '\n');
        for (int i = 0; i < candidates.size(); i++) {
            if (candidates[i].getID() == id) {
                voters[index].cast(id);
                saveData();
                cout << "\nYour vote has been recorded successfully!\n";
                return;
            }
        }
        cout << "Invalid Candidate ID!\n";
    }
    void showResults() {
        int total = 0;
        vector<int> votes(candidates.size(), 0);
        for (int i = 0; i < voters.size(); i++) {
            if (voters[i].hasVoted()) {
                total++;
                for (int j = 0; j < candidates.size(); j++) {
                    if (voters[i].getCandidateID() ==
                        candidates[j].getID()) {
                        votes[j]++;
                    }
                }
            }
        }
        cout << "\n========== ELECTION RESULTS ==========\n";
        cout << "Total Candidates: " << candidates.size() << endl;
        cout << "Total Votes: " << total << endl;
        if (total == 0) {
            cout << "No votes recorded yet!\n";
            return;
        }
        int highest = 0;
        for (int i = 0; i < votes.size(); i++) {
            if (votes[i] > highest)
                highest = votes[i];
        }
        for (int i = 0; i < candidates.size(); i++) {
            double percentage = votes[i] * 100.0 / total;
            cout << "\nCandidate: " << candidates[i].getName();
            cout << "\nParty: " << candidates[i].getParty();
            cout << "\nVotes: " << votes[i];
            cout << "\nPercentage: "
                 << fixed << setprecision(2)
                 << percentage << "%\n";
            if (votes[i] == highest)
                cout << "Leading Candidate!\n";
        }
    }
    
void voterMenu(int index) {
    int choice;

    while (true) {
        cout << "\n========== VOTER DASHBOARD ==========\n";
        cout << "Voter ID: " << voters[index].getID() << endl;
        cout << "1. View Candidates\n";
        cout << "2. Select Candidate and Cast Vote\n";
        cout << "3. View Election Results\n";
        cout << "4. Logout\n";
        cout << "Enter Choice: ";

        cin >> choice;
        cin.ignore(10000, '\n');

        switch (choice) {
            case 1:
                showCandidates();
                break;

            case 2:
                castVote(index);
                break;

            case 3:
                showResults();
                break;

            case 4:
                cout << "Logged Out Successfully!\n";
                return;

            default:
                cout << "Invalid Choice!\n";
        }
    }
}
    void homePage() {
        cout << "\n====================================\n";
        cout << "          E-VOTING SYSTEM\n";
        cout << "====================================\n";
        cout << "       Your Vote. Your Voice.\n";
        cout << "           Your Futurre.\n";
        cout << "------------------------------------\n";
        cout << "Secure Access | Easy Voting\n";
        cout << "       Transparent Results\n";
        cout << "====================================\n";
    }
public:
    ElectionSystem() {
        candidates.push_back(
            Candidate(1, "Arjun Sharma", " Unity Student Group Party", "Arjun Sharma Profile"));
        candidates.push_back(
            Candidate(2, "Priya Reddy", " Progress Student Forum Party", "Priya Reddy Profile"));
        candidates.push_back(
            Candidate(3, "Rahul Verma", "Future Leaders Group Party", "Rahul Verma Profile"));
        loadData();
    }
    void start() {
        int choice;
        while (true) {
            homePage();
            cout << "\n1. About Project\n";
            cout << "2. Register Voter\n";
            cout << "3. Voter, Login\n";
            cout << "4. Election Results\n";
            cout << "5. Contact\n";
            cout << "6. Exit\n";
            cout << "\nEnter Choice: ";
            cin >> choice;
            cin.ignore(10000, '\n');
            switch (choice) {
                case 1:
                    cout << "\nE-Voting System is an educational "
                         << "project that demonstrates digital "
                         << "voter authentication, vote casting, "
                         << "vote counting and result generation.\n";
                    break;
                case 2:
                    registerVoter();
                    break;
                case 3: {
                    int index = loginVoter();
                    if (index != -1)
                        voterMenu(index);
                    break;
                }
                case 4:
                    showResults();
                    break;
                case 5:
                    cout << "\nE-Voting System - Academic Project\n";
                    cout << "Thank you for visiting!\n";
                    break;
                case 6:
                    cout << "\nThank you for using E-Voting System!\n";
                    return;
                default:
                    cout << "Invalid Choice!\n";
            }
        }
    }
};

int main() {
    ElectionSystem system;
    system.start();
    return 0;
}

