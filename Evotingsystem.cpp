
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
using namespace std;

struct Voter{
    string id,name,password;
    bool voted;
};

struct Candidate{
    int id;
    string name,party;
    int votes;
};

vector<Voter> voters;
vector<Candidate> candidates;

void saveVoters(){
    ofstream f("voters.txt");
    for(auto v:voters)
        f<<v.id<<"|"<<v.name<<"|"<<v.password<<"|"<<v.voted<<"\n";
}

void loadVoters(){
    ifstream f("voters.txt");
    string line;
    while(getline(f,line)){
        stringstream s(line);
        Voter v;
        string status;
        getline(s,v.id,'|');
        getline(s,v.name,'|');
        getline(s,v.password,'|');
        getline(s,status,'|');
        v.voted=(status=="1");
        voters.push_back(v);
    }
}

void saveCandidates(){
    ofstream f("candidates.txt");
    for(auto c:candidates)
        f<<c.id<<"|"<<c.name<<"|"<<c.party<<"|"<<c.votes<<"\n";
}

void loadCandidates(){
    ifstream f("candidates.txt");
    if(!f){
        candidates={{1,"Candidate A","Party A",0},{2,"Candidate B","Party B",0},{3,"Candidate C","Party C",0}};
        saveCandidates();
        return;
    }
    string line;
    while(getline(f,line)){
        stringstream s(line);
        Candidate c;
        string id,votes;
        getline(s,id,'|');
        getline(s,c.name,'|');
        getline(s,c.party,'|');
        getline(s,votes,'|');
        c.id=stoi(id);
        c.votes=stoi(votes);
        candidates.push_back(c);
    }
}

void showCandidates(){
    cout<<"\nID\tCandidate\tParty\n";
    for(auto c:candidates)
        cout<<c.id<<"\t"<<c.name<<"\t"<<c.party<<"\n";
}

void showResults(){
    cout<<"\nElection Results\n";
    for(auto c:candidates)
        cout<<c.name<<" ("<<c.party<<"): "<<c.votes<<" votes\n";
}

void registerVoter(){
    Voter v;
    cout<<"\nEnter Voter ID: ";
    cin>>v.id;
    for(auto x:voters){
        if(x.id==v.id){
            cout<<"Voter ID already registered!\n";
            return;
        }
    }
    cout<<"Enter Name: ";
    getline(cin>>ws,v.name);
    cout<<"Create Password: ";
    cin>>v.password;
    v.voted=false;
    voters.push_back(v);
    saveVoters();
    cout<<"Registration successful!\n";
}

int loginVoter(){
    string id,password;
    cout<<"\nEnter Voter ID: ";
    cin>>id;
    cout<<"Enter Password: ";
    cin>>password;
    for(int i=0;i<(int)voters.size();i++){
        if(voters[i].id==id && voters[i].password==password)
            return i;
    }
    cout<<"Invalid ID or Password!\n";
    return -1;
}

void castVote(int i){
    if(voters[i].voted){
        cout<<"You have already voted!\n";
        return;
    }
    showCandidates();
    int choice;
    cout<<"Enter Candidate ID to vote: ";
    cin>>choice;
    for(auto &c:candidates){
        if(c.id==choice){
            c.votes++;
            voters[i].voted=true;
            saveCandidates();
            saveVoters();
            cout<<"Your vote has been recorded successfully!\n";
            return;
        }
    }
    cout<<"Invalid Candidate ID!\n";
}

void voterDashboard(int i){
    int choice;
    do{
        cout<<"\n--- VOTER DASHBOARD ---\n";
        cout<<"1. View Candidates\n2. Cast Vote\n3. View Results\n4. Logout\n";
        cout<<"Enter choice: ";
        cin>>choice;
        switch(choice){
            case 1: showCandidates(); break;
            case 2: castVote(i); break;
            case 3: showResults(); break;
            case 4: cout<<"Logged out.\n"; break;
            default: cout<<"Invalid choice!\n";
        }
    }while(choice!=4);
}

void adminLogin(){
    string user,password;
    cout<<"\nAdmin Username: ";
    cin>>user;
    cout<<"Admin Password: ";
    cin>>password;
    if(user!="admin" || password!="admin123"){
        cout<<"Invalid admin credentials!\n";
        return;
    }
    int choice;
    do{
        cout<<"\n--- ADMIN DASHBOARD ---\n";
        cout<<"1. View Candidates\n2. View Election Results\n3. Logout\n";
        cout<<"Enter choice: ";
        cin>>choice;
        switch(choice){
            case 1: showCandidates(); break;
            case 2: showResults(); break;
            case 3: cout<<"Admin logged out.\n"; break;
            default: cout<<"Invalid choice!\n";
        }
    }while(choice!=3);
}

void about(){
    cout<<"\nE-VOTE: Your Vote. Your Voice. Your Future.\n";
    cout<<"A console-based electronic voting system.\n";
    cout<<"It supports voter registration, authentication,\n";
    cout<<"candidate selection, one-time voting and results.\n";
}

int main(){
    loadVoters();
    loadCandidates();
    int choice;
    do{
        cout<<"\n===== E-VOTE SYSTEM =====\n";
        cout<<"1. Register\n2. Voter Login\n3. Admin Login\n4. View Results\n5. About\n6. Exit\n";
        cout<<"Enter choice: ";
        cin>>choice;
        switch(choice){
            case 1: registerVoter(); break;
            case 2:{
                int i=loginVoter();
                if(i!=-1) voterDashboard(i);
                break;
            }
            case 3: adminLogin(); break;
            case 4: showResults(); break;
            case 5: about(); break;
            case 6: cout<<"Thank you for using E-VOTE!\n"; break;
            default: cout<<"Invalid choice!\n";
        }
    }while(choice!=6);
    return 0;
}

