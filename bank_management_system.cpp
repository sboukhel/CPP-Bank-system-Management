#include <iostream>
#include <string>
#include <iomanip>
#include <vector>
#include <fstream>
#include <cmath>
#include <limits>
#include <cctype>
#include <cstdlib>
#include <cstdio>

using namespace std;

#define fileinfo "info.txt"
#define fileuser "user.txt"

#define CHECK_EXIT(value) if (!getline(cin, value) || value == "q") { return; }

enum userchoises{
    ShowuserLists = 1, 
    AddNewuser = 2, 
    Deleteuser = 3, 
    Updateuser = 4, 
    Finduser = 5,
    MainMenu = 6
};

enum infochoises{
    ShowClientsLists = 1, 
    AddNewClients = 2, 
    DeleteClients = 3, 
    UpdateClientsInfo = 4, 
    FindClients = 5,
    transaction = 6,
    managementUsers = 7,
    Logout = 8
};

struct login{
    string username;
    int password;
};

struct permitions{
    bool showClientsLists; 
    bool addNewClients;
    bool deleteClients; 
    bool updateClientsInfo; 
    bool findClients;
    short total;
};


struct user{
    string nameuser;
    int  password;
    permitions  permetions;
};


enum enTransaction{
    Deposit = 1,
    withdraw = 2,
    TotalBalance = 3,
    Main_Menu = 4
};

struct info{
    string AccountNumber;
    string Name;
    string Pincode;
    string Phone;
    long double Salary;
};



vector<string> convertLineToString(string line, string flag = "#//#"){
    vector<string> information;
    size_t pos = 0;
    while((pos = line.find(flag)) != string::npos){
        information.push_back(line.substr(0, pos));
        line.erase(0, pos + flag.length());
    }
    if (!line.empty()){
        information.push_back(line);
    }
    return information;
}

vector<user> convertStringToUser(){
    ifstream infile(fileuser);
    vector<user> clients;
    string line;
    while (getline(infile, line)){
        short total = 0;
        vector<string> data = convertLineToString(line);
        if (data.size() != 7)
            continue;
        user users;
        users.nameuser = data[0];
        users.password = stoi(data[1]);
        users.permetions.showClientsLists = stoi(data[2]);
        users.permetions.addNewClients = stoi(data[3]);
        users.permetions.deleteClients = stoi(data[4]);
        users.permetions.updateClientsInfo = stoi(data[5]);
        users.permetions.findClients = stoi(data[6]);
        for(int i = 2; i < 7; i++){
            total += stoi(data[i]);
        }
        users.permetions.total = (total == 5) ? -1 : total;
        clients.push_back(users);
    }
    return clients;
}

vector<info> convertStringToInfo(){
    ifstream infile(fileinfo);
    vector<info> clients;
    string line;
    while (getline(infile, line)){
        vector<string> data = convertLineToString(line);
        if (data.size() != 5)
            continue;
        info client;
        client.AccountNumber = data[0];
        client.Name = data[1];
        client.Pincode = data[2];
        client.Phone = data[3];
        client.Salary = stold(data[4]);

        clients.push_back(client);
    }
    return clients;
}

void SaveUserToFile(const vector<user>& users)
{
    ofstream file(fileuser);
    if (!file.is_open()){
        cout << "Error: Cannot open file." << endl;
        return;
    }
    for (const user& client : users){
        file << client.nameuser << "#//#"
             << client.password << "#//#"
             << client.permetions.showClientsLists << "#//#"
             << client.permetions.addNewClients << "#//#"
             << client.permetions.deleteClients << "#//#"
             << client.permetions.updateClientsInfo << "#//#"
             << client.permetions.findClients << endl;
    }
    file.close();
}

void SaveClientsToFile(const vector<info>& clients)
{
    ofstream file(fileinfo);
    if (!file.is_open()){
        cout << "Error: Cannot open file." << endl;
        return;
    }
    for (const info& client : clients){
        file << client.AccountNumber << "#//#"
             << client.Name << "#//#"
             << client.Pincode << "#//#"
             << client.Phone << "#//#"
             << client.Salary << endl;
    }
    file.close();
}

int    checkUserName(const vector<user> &users, const string &username, const int &password){
    for(size_t i = 0; i < users.size(); i++){
        if (users[i].nameuser == username){
            if (users[i].password == password){
                return i;
            }
        }
    }
    return -1;
}

int    checkAccountNumber(const vector<info> &information, const string &accountnumber){
    for(int i = 0; i <information.size(); i++){
        if (information[i].AccountNumber == accountnumber){
            return i;
        }
    }
    return -1;
}

info    readinfo(string message, string accountnumber){
    cout << message << endl;
    info client;
    client.AccountNumber = accountnumber;
    cout << "name : ";
    getline(cin, client.Name);
    cout << "pincode : ";
    getline(cin, client.Pincode); 
    cout << "phone : ";
    getline(cin, client.Phone);
    cout << "salir : ";
    cin >> client.Salary;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return client;
}

short checkPrmition(string permition){
    if (permition.size() != 1) { return -1; }
    else if (permition[0] != '0' && permition[0] != '1') { return -1; }
    else { return (permition[0] - 48); }
}

void savepermition(user &Users){
    string reponce = "";
    short total = 0;
    cout << "Do you want to grant the user full permintion (1 / 0)?";
    CHECK_EXIT(reponce);
    if (checkPrmition(reponce)){
        Users.permetions.total = -1;
        Users.permetions.showClientsLists = 1;
        Users.permetions.addNewClients = 1;
        Users.permetions.deleteClients = 1;
        Users.permetions.updateClientsInfo = 1;
        Users.permetions.findClients = 1;
        return;
    }
    else{
        cout << "Do you want add permition to show all users ?";
        CHECK_EXIT(reponce)
        Users.permetions.showClientsLists = checkPrmition(reponce);
        total += Users.permetions.showClientsLists;
        cout << "Do you want add permition to add users ?";
        CHECK_EXIT(reponce)
        Users.permetions.addNewClients = checkPrmition(reponce);
        total += Users.permetions.addNewClients;
        cout << "Do you want add permition to Delete users ?";
        CHECK_EXIT(reponce)
        Users.permetions.deleteClients = checkPrmition(reponce);
        total += Users.permetions.deleteClients;
        cout << "Do you want add permition to Update users ?";
        CHECK_EXIT(reponce)
        Users.permetions.updateClientsInfo = checkPrmition(reponce);
        total += Users.permetions.updateClientsInfo;
        cout << "Do you want add permition to find users ?";
        CHECK_EXIT(reponce)
        Users.permetions.findClients = checkPrmition(reponce);
        total += Users.permetions.findClients;
    }
    if (total == 5) 
        Users.permetions.total = -1;
    else
        Users.permetions.total = total;
}


void    PrintInfoOFuser(vector<user> &users, string username, int password, string message){
    for(int i = 0; i < users.size(); i++){
        char reponce = 'n';
        if (users[i].nameuser == username && users[i].password == password){
            cout << " -> username : " << users[i].nameuser << endl;
            cout << " -> password : " << users[i].password << endl;
            cout << " -> permition : " << users[i].permetions.total << endl;
            cout << " ==> do you want to ";
            cout << message;
            cout << " this user ?: ";
            cin >> reponce;
            cin.ignore(__LONG_LONG_MAX__, '\n');
            if (tolower(reponce) == 'y' && message == "Delete"){ 
                users.erase(users.begin() + i);
            }
            else if (tolower(reponce) == 'y' && message == "Update"){
                user client;
                client.nameuser = username;
                cout << " -> password          : ";
                string pass;
                CHECK_EXIT(pass);
                try {
                    size_t pos;
                    client.password = stoi(pass, &pos);
                    if (pos != pass.size() || pass.size() != 4)
                        throw invalid_argument("Invalid password!");
                }
                catch (const invalid_argument&) {
                    cout << "Invalid password!" << endl;
                    return;
                }
                catch (const out_of_range&) {
                    cout << "I need a four-digit password!" << endl;
                    return;
                }
                savepermition(client);
                users[i] = client;
            }
        }
    }
}

void    PrintInfoOFAccount(vector<info> &information, string accountnumber, string message){
    for(int i = 0; i < information.size(); i++){
        char reponce = 'n';
        if (information[i].AccountNumber == accountnumber){
            cout << " -> Account Number : " << information[i].AccountNumber << endl;
            cout << " -> Name : " << information[i].Name << endl;
            cout << " -> Pincode : " << information[i].Pincode << endl;
            cout << " -> Phone : " << information[i].Phone << endl;
            cout << " -> salary : " << to_string(information[i].Salary) << endl;
            cout << " ==> do you want to ";
            cout << message;
            cout << " this account ?: ";
            cin >> reponce;
            cin.ignore(__LONG_LONG_MAX__, '\n');
            if (tolower(reponce) == 'y' && message == "Delete"){
                information.erase(information.begin() + i);
                i--;
            }
            else if (tolower(reponce) == 'y' && message == "Update"){
                information[i] = readinfo(" -> Enter new client information", accountnumber);
            }
        }
    }
}

void    FindInfoUsers(const vector<user> users){
    string reponce = "n";
    do{
        system("tput clear");
        string username;
        bool check = false;
        cout << "\n\n ===============================================" << endl;
        cout << "|\t\tFind Users Screen\t\t|" << endl;
        cout << "|===============================================|" << endl;
        cout << " -> enter username to find (q to quit):";
        CHECK_EXIT(username);
        cout << " -> please enter password : ";
        string pass;
        int pasword;
        CHECK_EXIT(pass);
        try {
            size_t pos;
            pasword = stoi(pass, &pos);
            if (pos != pass.size() && pass.size() != 4)
                throw invalid_argument("Invalid password!");
        }
        catch (const invalid_argument&) {
            cout << "Invalid password!" << endl;
        }
        catch (const out_of_range&) {
            cout << "I need a four-digit password!" << endl;
        }
        for (user client : users){
            if (client.nameuser == username && client.password == pasword){
                cout << " -> username : " << client.nameuser << endl;
                cout << " -> password : " << client.password << endl;
                cout << " -> permition : " << client.permetions.total << endl;
                check = true;
            }
        }
        if (check == true){
            cout << " -> do you want to find to an other username : ";
            cin >> reponce;
            cin.ignore(__LONG_LONG_MAX__, '\n');
        }
        else {
            cout << " -> the account {" << username << "} is not found..." << endl;
            cout << " -> press enter to try agree...";
            reponce = "y";
            cin.get();
        }
    }while((tolower(reponce[0]) == 'y') && (reponce.size() == 1));
    cout << " -> press enter to continue...";
    cin.get();
}

void    FindInfoAccount(const vector<info> information){
    string reponce = "n";
    do{
        system("tput clear");
        string accountnumber;
        bool check = false;
        cout << "\n\n ===============================================" << endl;
        cout << "|\t\tFind Clients Screen\t\t|" << endl;
        cout << "|===============================================|" << endl;
        cout << " -> enter Account Number to find (q to quit):";
        CHECK_EXIT(accountnumber);
        for (info client : information){
            if (client.AccountNumber == accountnumber){
                cout << " -> Account Number : " << client.AccountNumber << endl;
                cout << " -> Name : " << client.Name << endl;
                cout << " -> Pincode : " << client.Pincode << endl;
                cout << " -> Phone : " << client.Phone << endl;
                cout << " -> salary : " << to_string(client.Salary) << endl;
                check = true;
            }
        }
        if (check == true){
            cout << " -> do you want to find to an other account number : ";
            cin >> reponce;
            cin.ignore(__LONG_LONG_MAX__, '\n');
        }
        else {
            cout << " -> the account {" << accountnumber << "} is not found..." << endl;
            cout << " -> press enter to try agree...";
            reponce = "y";
            cin.get();
        }
    }while((tolower(reponce[0]) == 'y') && (reponce.size() == 1));
    cout << " -> press enter to continue...";
    cin.get();
}

void    DeleteUsersMenu(vector<user> &users){
    system("tput clear");
    user client;
    cout << "\n\n ===============================================" << endl;
    cout << "|\t\tDelete users Screen\t\t|" << endl;
    cout << "|===============================================|" << endl;
    cout << " -> please enter username (q to quit): ";
    CHECK_EXIT(client.nameuser);
    cout << " -> please enter password : ";
    string pass;
    CHECK_EXIT(pass);
    try {
        size_t pos;
        client.password = stold(pass, &pos);
        if (pos != pass.size() && pass.size() != 4)
            throw invalid_argument("Invalid password!");
    }
    catch (const invalid_argument&) {
        cout << "Invalid password!" << endl;
    }
    catch (const out_of_range&) {
        cout << "I need a four-digit password!" << endl;
    }
    while (checkUserName(users, client.nameuser, client.password) == -1){
        cout << " -> please try agree becouse {"<< client.nameuser <<"} is not found! :" << endl;
        cout << " -> please enter username : ";
        CHECK_EXIT(client.nameuser);
        cout << " -> please enter password : ";
        CHECK_EXIT(pass);
        try {
            size_t pos;
            client.password = stold(pass, &pos);
            if (pos != pass.size() && pass.size() != 4)
                throw invalid_argument("Invalid password!");
        }
        catch (const invalid_argument&) {
            cout << "Invalid password!" << endl;
            continue;
        }
        catch (const out_of_range&) {
            cout << "I need a four-digit password!" << endl;
            continue;
        }
    }
    PrintInfoOFuser(users, client.nameuser, client.password, "Delete");
    SaveUserToFile(users);
    if (checkUserName(users, client.nameuser, client.password) == -1){
        cout << "The operation was completed successfully." << endl;
        cout << "press enter to continue ...";
        cin.get();
    }
}

void    DeleteClientsMenu(vector<info> &information){
    string accountnumber;
    system("tput clear");
    cout << "\n\n ===============================================" << endl;
    cout << "|\t\tDelete Client Screen\t\t|" << endl;
    cout << "|===============================================|" << endl;
    cout << " -> please enter account number (q to quit): ";
    CHECK_EXIT(accountnumber);
    while (checkAccountNumber(information, accountnumber) == -1){
        cout << " -> please try agree becouse {"<< accountnumber <<"} is not found! :" << endl;
        cout << " -> please enter account number : ";
        CHECK_EXIT(accountnumber);
    }
    PrintInfoOFAccount(information, accountnumber, "Delete");
    SaveClientsToFile(information);
    if (checkAccountNumber(information, accountnumber) == -1){
        cout << "The operation was completed successfully." << endl;
        cout << "press enter to continue ...";
        cin.get();
    }
}

bool isDigits(string str)
{
    for (char c : str)
    {
        if (!isdigit(static_cast<unsigned char>(c)))
            return false;
    }
    return true;
}

bool CheckInfo(info Clients){
    if (Clients.AccountNumber.size() != 16 ||
        !isDigits(Clients.AccountNumber))
        return false;

    for (char index : Clients.Name)
    {
        if (index != ' ' && !islower(index) && !isupper(index))
            return false;
    }
    if (Clients.Phone.size() != 10 ||
        !isDigits(Clients.Phone))
        return false;

    if (Clients.Pincode.size() != 4 ||
        !isDigits(Clients.Pincode))
        return false;
    if(!isfinite(Clients.Salary) || Clients.Salary < 0)
        return false;
    return true;
}

void    UpdateUsersMenu(vector<user> &users){
    system("tput clear");
    user client;
    cout << "\n\n ===============================================" << endl;
    cout << "|\t\tUpdate users Screen\t\t|" << endl;
    cout << "|===============================================|" << endl;
    cout << " -> please enter username (q to quit): ";
    CHECK_EXIT(client.nameuser);
    cout << " -> please enter password : ";
    string pass;
    CHECK_EXIT(pass);
    try {
        size_t pos;
        client.password = stold(pass, &pos);
        if (pos != pass.size() && pass.size() != 4)
            throw invalid_argument("Invalid password!");
    }
    catch (const invalid_argument&) {
        cout << "Invalid password!" << endl;
    }
    catch (const out_of_range&) {
        cout << "I need a four-digit password!" << endl;
    }
    while (checkUserName(users, client.nameuser, client.password) == -1){
        cout << " -> please try agree becouse {"<< client.nameuser <<"} is not found! :" << endl;
        cout << " -> please enter username : ";
        CHECK_EXIT(client.nameuser);
        cout << " -> please enter password : ";
        CHECK_EXIT(pass);
        try {
            size_t pos;
            client.password = stold(pass, &pos);
            if (pos != pass.size() && pass.size() != 4)
                throw invalid_argument("Invalid password!");
        }
        catch (const invalid_argument&) {
            cout << "Invalid password!" << endl;
            continue;
        }
        catch (const out_of_range&) {
            cout << "I need a four-digit password!" << endl;
            continue;
        }
    }
    PrintInfoOFuser(users, client.nameuser, client.password, "Update");
    SaveUserToFile(users);
    if (checkUserName(users, client.nameuser, client.password) == -1){
        cout << "The operation was completed successfully." << endl;
        cout << "press enter to continue ...";
        cin.get();
    }
}

void    UpdateClientsMenu(vector<info> &information){
    system("tput clear");
    string accountnumber;
    cout << "\n\n ===============================================" << endl;
    cout << "|\t\tUpdate Client Screen\t\t|" << endl;
    cout << "|===============================================|" << endl;
    cout << " -> enter account number to update (q to quit): ";
    CHECK_EXIT(accountnumber);
    while (checkAccountNumber(information, accountnumber) == -1){
        cout << " -> please try agree becouse {"<< accountnumber <<"} is not found! :" << endl;
        cout << " -> please enter account number : ";
        CHECK_EXIT(accountnumber);
    }
    PrintInfoOFAccount(information, accountnumber, "Update");
    SaveClientsToFile(information);
    if (checkAccountNumber(information, accountnumber) != -1){
        cout << "The operation was completed successfully." << endl;
        cout << "press enter to continue ...";
        cin.get();
    }
}

void    AddNewUserMenu(vector<user> &users){
    string reponce;
    do{
        system("tput clear");
        user client;
        cout << "\n\n ===============================================================" << endl;
        cout << "|\t\tAdd New User To The List (q to quit)\t\t|" << endl;
        cout << "|===============================================================|" << endl;
        cout << " -> Username (q > quit):";
        CHECK_EXIT(client.nameuser);
        cout << " -> password          : ";
        string pass;
        CHECK_EXIT(pass);
        try {
            size_t pos;
            client.password = stold(pass, &pos);
            if (pos != pass.size() && pass.size() != 4)
            throw invalid_argument("Invalid password!");
        }
        catch (const invalid_argument&) {
            cout << "Invalid password!" << endl;
            reponce = "y";
            continue;
        }
        catch (const out_of_range&) {
            cout << "I need a four-digit password!" << endl;
            reponce = "y";
            continue;
        }
        if(checkUserName(users, client.nameuser, client.password) != -1){
            cout << "this username is already saved, try agree.." << endl;
            reponce = "y";
            cout << "\nPress enter to continue...";
            cin.get();
        }
        else{
            savepermition(client);
            users.push_back(client);
            SaveUserToFile(users);
            cout << "do you want to add more users (y / n)?";
            CHECK_EXIT(reponce);
        }
    } while ((tolower(reponce[0]) == 'y') && (reponce.size() == 1));
    cout << "\nPress enter to continue...";
    cin.get();
}


void    AddNewClientsMenu(vector<info> &information){
    string reponce;
    do{
        system("tput clear");
        info client;
        cout << "\n\n ===============================================================" << endl;
        cout << "|\t\tAdd New Clients To The List (q to quit)\t\t|" << endl;
        cout << "|===============================================================|" << endl;
        cout << " -> Accout Number (16 digit): ";
        CHECK_EXIT(client.AccountNumber);
        cout << " -> Name             : ";
        CHECK_EXIT(client.Name);
        cout << " -> Pincode (4 digit): ";
        CHECK_EXIT(client.Pincode);
        cout << " -> Phone (+212)     : ";
        CHECK_EXIT(client.Phone);
        string salary;
        cout << " -> Salary : ";
        CHECK_EXIT(salary);
        try {
            size_t pos;
            client.Salary = stold(salary, &pos);
            if (pos != salary.size())
            throw invalid_argument("Invalid salary");
        }
        catch (const invalid_argument&) {
            cout << "Invalid salary!" << endl;
            reponce = "y";
            continue;
        }
        catch (const out_of_range&) {
            cout << "Salary is out of range!" << endl;
            reponce = "y";
            continue;
        }
        if(checkAccountNumber(information, client.AccountNumber) != -1){
            cout << "this account number is already saved, try agree.." << endl;
            reponce = "y";
            cout << "\nPress enter to continue...";
            cin.get();
        }
        else if (CheckInfo(client) == 1){
            information.push_back(client);
            cout << "\n -> Do you want add more account ? : ";
            getline(cin, reponce);
            cout << "Press enter to continue...";
            cin.get();
        }
        else if (CheckInfo(client) == 0){
            cout << "\n ==> saving is fail try agree, ";
            reponce = "y";
            cout << "Press enter to continue...";
            cin.get();
        }
    } while ((tolower(reponce[0]) == 'y') && (reponce.size() == 1));
    SaveClientsToFile(information);
}

void    ShowusersMenu(vector<user> &userList, int Size){
    system("tput clear");
    cout << "\n\n ============================================================================" << endl;
    cout << "|\t\t\t\tUsers Lists {" << Size << "} User(s)\t\t\t     |" << endl;
    cout << "|============================================================================|" << endl;
    cout << "|" << left << setw(24) << " username" << "| ";
    cout << left << setw(30) << " password" << " |";
    cout << left << setw(17) << " permition" << " |" << endl;;
    cout << "|============================================================================|" << endl;
    for(int i = 0; i < Size; i++){
        cout << "| " << left << setw(24) << userList[i].nameuser << "| ";
        cout << left << setw(30) << userList[i].password << "| ";
        cout << left << setw(17) << userList[i].permetions.total << "| " << endl;
        cout << "|____________________________________________________________________________|" << endl;
    }  
    cout << "\npress enter to continue ...";
    cin.get();
}

void    ShowClientsListsMenu(vector<info> &clientsList, int Size){
    system("tput clear");
    cout << "\n\n ============================================================================================================" << endl;
    cout << "|\t\t\t\t\tClients Lists {" << Size << "} Clinet(s)\t\t\t\t\t     |" << endl;
    cout << "|============================================================================================================|" << endl;
    cout << "|" << left << setw(24) << " account number" << "| ";
    cout << left << setw(30) << " name of clients" << " |";
    cout << left << setw(17) << " pincode" << " |";
    cout << left << setw(15) << " phone" << " |";
    cout << left << setw(13) << " salary" << " |" << endl;
    cout << "|============================================================================================================|" << endl;
    for(int i = 0; i < Size; i++){
        cout << "| " << left << setw(24) << clientsList[i].AccountNumber << "| ";
        cout << left << setw(30) << clientsList[i].Name << "| ";
        cout << left << setw(17) << clientsList[i].Pincode << "| ";
        cout << left << setw(15) << clientsList[i].Phone << "| ";
        printf("%-13.2Lf|\n", clientsList[i].Salary);
        cout << "|____________________________________________________________________________________________________________|" << endl;
    }  
    cout << "\npress enter to continue ...";
    cin.get();
}

void    DepositAndWithdraw(vector<info> &information, string accountnumber, string messages, double amount){
    int index = checkAccountNumber(information, accountnumber);
    if (amount <= 0){
        cout << "Invalid amount!";
        return;
    }
    if (messages == "Deposit"){
        information[index].Salary += amount;
        cout << " -> Deposital complerted." << endl;
    }
    else if (messages == "Withdraw"){
        if (information[index].Salary >= amount){
            information[index].Salary -= amount;
            cout << " -> Withdrawal completed." << endl;
        }
        else
            cout << " -> Your balance is insufficient." << endl;
    }
    cout << " -> press enter to return .";
    cin.get();
}

void    TotalBalanceMenu(vector<info> &clientsList, int Size){
    system("tput clear");
    cout << "\n\n ==============================================================================" << endl;
    cout << "|\t\t\tBalance Lists {" << Size << "} Clinet(s)\t\t\t       |" << endl;
    cout << "|==============================================================================|" << endl;
    cout << "|" << left << setw(24) << " account number" << " | ";
    cout << left << setw(30) << " name of clients" << "|";
    cout << left << setw(20) << " Balance" << "|" << endl;
    cout << "|==============================================================================|" << endl;
    for(int i = 0; i < Size; i++){
        cout << "| " << left << setw(24) << clientsList[i].AccountNumber << "| ";
        cout << left << setw(30) << clientsList[i].Name << "|";
        printf("%-20.2Lf|\n", clientsList[i].Salary);
        cout << "|______________________________________________________________________________|" << endl;
    }  
    cout << "\npress enter to continue ...";
    cin.get();
}

void    WithdrawMenu(vector<info> &information){
    system("tput clear");
    string accountnumber;
    double Withdrawed;
    cout << "\n\n ===============================================" << endl;
    cout << "|\t\tWithdraw Client Screen\t\t|" << endl;
    cout << "|===============================================|" << endl;
    cout << " -> enter account number to Withdraw : ";
    while(true){
        cin >> accountnumber;
        cin.ignore(__LONG_LONG_MAX__, '\n');
        if (accountnumber == "q")
            return ;
        if (accountnumber.empty()){
            cout << " -> Invalid input. Try again: ";
            continue;
        }
        else if (checkAccountNumber(information, accountnumber) == -1){
            cout << " -> Invalid input. Try again: ";
            continue;
        }
        else
            break;
    }
    while (true){
        string input;
        cout << " -> enter your Withdraw amount : ";
        getline(cin, input);
        if (input.empty()){
            cout << " -> Invalid input. Try again: ";
            continue;
        }
        size_t pos;
        try{
            Withdrawed = stod(input, &pos);
        }
        catch(const invalid_argument& error){
            cout << " -> Invalid input. Try again: ";
            continue;
        }
        if (Withdrawed >= 0 && pos == input.size()){
                DepositAndWithdraw(information, accountnumber, "Withdraw", Withdrawed);
                break;
        }
        cout << " -> Invalid input..." << endl;
    }
    SaveClientsToFile(information);
}

void DepositMenu(vector<info> &information){
    system("tput clear");
    string accountnumber;
    double Deposited;
    cout << "\n\n ===============================================" << endl;
    cout << "|\t\tDeposit Client Screen\t\t|" << endl;
    cout << "|===============================================|" << endl;
    cout << " -> enter account number to Depodit (q to quit): "; 
    while(true){
        cin >> accountnumber;
        cin.ignore(__LONG_LONG_MAX__, '\n');
        if (accountnumber == "q")
            return ;
        if (accountnumber.empty()){
            cout << " -> Invalid input. Try again: ";
            continue;
        }
        else if (checkAccountNumber(information, accountnumber) == -1){
            cout << " -> Invalid input. Try again: ";
            continue;
        }
        else
            break;
    }
    while (true){
        string input;
        cout << " -> enter your Deposit amount : ";
        getline(cin, input);
        if (input.empty()){
            cout << " -> Invalid input. Try again: ";
            continue;
        }
        size_t pos;
        try{
            Deposited = stod(input, &pos);
        }
        catch(const invalid_argument& error){
            cout << " -> Invalid input. Try again: ";
            continue;
        }
        if (Deposited >= 0 && pos == input.size()){
                DepositAndWithdraw(information, accountnumber, "Deposit", Deposited);
                break;
        }
        cout << " -> Invalid input..." << endl;
    }
    SaveClientsToFile(information);
}

void    ExercisingOptionInTransaction(enTransaction transaction, vector<info> &information){
    switch (transaction)
    {
    case enTransaction::Deposit:
        DepositMenu(information);
        break;
    case enTransaction::withdraw:
        WithdrawMenu(information);
        break;
    case enTransaction::Main_Menu:
        break;
    case enTransaction::TotalBalance:
        TotalBalanceMenu(information, information.size());
        break;
    default:
        break;
    }
}

void    TransactionMenu(vector<info> &information){
    int choose;
    do{
        system("tput clear");
        information = convertStringToInfo();
        cout << "\n\n ===============================================" << endl;
        cout << "|\t\tTransaction Menu Screen\t\t|" << endl;
        cout << "|===============================================|" << endl;
        cout << "|\t[1] Deposit.\t\t\t\t|" << endl;
        cout << "|\t[2] Withdraw.\t\t\t\t|" << endl;
        cout << "|\t[3] Total Balance.\t\t\t|" << endl;
        cout << "|\t[4] Main Menu.\t\t\t\t|" << endl;
        cout << "|_______________________________________________|" << endl;
        cout << " -> Choose what do you want to do ? [1-4] : ";
        while (true){
            string input;
            getline(cin, input);
            if (input.empty()){
                cout << " -> Invalid input. Try again: ";
                continue;
            }
            size_t pos;
            try{
                choose = stoi(input, &pos);
            }
            catch(const invalid_argument& error){
                cout << " -> Invalid input. Try again: ";
                continue;
            }
            if (choose >= 1 && choose <= 4 && pos == input.size()){
                ExercisingOptionInTransaction((enTransaction)choose, information);
                break;
            }
            cout << " -> Choose between 1 and 4: ";
        }
    } while ((enTransaction)choose >= 1 && (enTransaction)choose < 4);
    
}

void    ExercisingOptionInUserChoise(userchoises choose, vector<user> &users, user login){
    switch (choose)
    {
    case userchoises::ShowuserLists:
        if(login.permetions.showClientsLists == 1 || login.permetions.total == -1)
            ShowusersMenu(users, users.size());
        else
            cout << "no permition..." << endl;
        break;
    case infochoises::AddNewClients:
        if(login.permetions.addNewClients == 1 || login.permetions.total == -1)
            AddNewUserMenu(users);
        else
            cout << "no permition..." << endl;
        break;
    case userchoises::Deleteuser:
        if(login.permetions.deleteClients == 1 || login.permetions.total == -1)
            DeleteUsersMenu(users);
        else
            cout << "no permition..." << endl;
        break;
    case userchoises::Updateuser:
        if(login.permetions.updateClientsInfo == 1 || login.permetions.total == -1)
            UpdateUsersMenu(users);
        else
            cout << "no permition..." << endl;
        break;
    case userchoises::Finduser:
        if(login.permetions.findClients == 1 || login.permetions.total == -1)
            FindInfoUsers(users);
        else
            cout << "no permition..." << endl;
        break;
    case userchoises::MainMenu:
        break;
    default:
        break;
    }
}

void    managementUsersMenu(vector<user> &users, login &userlogin){
    short choose;
    do{
        system("tput clear");
        cout << "\n\n ===============================================" << endl;
        cout << "|\t\tuser Menu Screen\t\t|" << endl;
        cout << "|===============================================|" << endl;
        cout << "|\t[1] Show user Lists.\t\t\t|" << endl;
        cout << "|\t[2] Add New user.\t\t\t|" << endl;
        cout << "|\t[3] Delete user.\t\t\t|" << endl;
        cout << "|\t[4] Update user Info.\t\t\t|" << endl;
        cout << "|\t[5] Find user.\t\t\t\t|" << endl;
        cout << "|\t[6] mainMenu.\t\t\t\t|" << endl;
        cout << "|_______________________________________________|" << endl;
        cout << " -> Choose what do you want to do ? [1-6] : ";
        while (true){
            string input;
            getline(cin, input);
            if (input.empty()){
                cout << " -> Invalid input. Try again: ";
                continue;
            }
            size_t pos;
            try{
                choose = stoi(input, &pos);
            }
            catch(const invalid_argument& error){
                cout << " -> Invalid input. Try again: ";
                continue;
            }
            catch(const out_of_range& error){
                cout << " -> Number is out of range. Try again: ";
                continue;
            }
            if (choose >= 1 && choose <= 6 && pos == input.size()){
                for (size_t i = 0; i < users.size(); i++){
                    if (users[i].nameuser == userlogin.username && users[i].password == userlogin.password){
                        ExercisingOptionInUserChoise((userchoises)choose, users, users[i]);
                    }
                }
                break;
            }
            cout << " -> Choose between 1 and 6: ";
        }
    }while((userchoises)choose >= 1 && (userchoises)choose <= 5);
}

void    ExercisingOptionInChoise(infochoises choose, vector<info> &informaiotn, vector<user> users, login &userlogin){
    switch (choose)
    {
    case infochoises::ShowClientsLists:
        ShowClientsListsMenu(informaiotn, informaiotn.size());
        break;
    case infochoises::AddNewClients:
        AddNewClientsMenu(informaiotn);
        break;
    case infochoises::DeleteClients:
        DeleteClientsMenu(informaiotn);
        break;
    case infochoises::UpdateClientsInfo:
        UpdateClientsMenu(informaiotn);
        break;
    case infochoises::FindClients:
        FindInfoAccount(informaiotn);
        break;
    case infochoises::transaction:
        TransactionMenu(informaiotn);
        break;
    case infochoises::managementUsers:
        managementUsersMenu(users, userlogin);
        break;
    case infochoises::Logout:
        break;
    default:
        break;
    }
}

void    mainMenu(vector<info> &information, vector<user> users, login &userlogin){
    short choose;
    do{
        system("tput clear");
        information = convertStringToInfo();
        cout << "\n\n ===============================================" << endl;
        cout << "|\t\tMain Menu Screen\t\t|" << endl;
        cout << "|===============================================|" << endl;
        cout << "|\t[1] Show Clients Lists.\t\t\t|" << endl;
        cout << "|\t[2] Add New Clients.\t\t\t|" << endl;
        cout << "|\t[3] Delete Clients.\t\t\t|" << endl;
        cout << "|\t[4] Update Clients Info.\t\t|" << endl;
        cout << "|\t[5] Find Clients.\t\t\t|" << endl;
        cout << "|\t[6] Transaction.\t\t\t|" << endl;
        cout << "|\t[7] management user.\t\t\t|" << endl;
        cout << "|\t[8] logout.\t\t\t\t|" << endl;
        cout << "|_______________________________________________|" << endl;
        cout << " -> Choose what do you want to do ? [1-8] : ";
        while (true){
            string input;
            getline(cin, input);
            if (input.empty()){
                cout << " -> Invalid input. Try again: ";
                continue;
            }
            size_t pos;
            try{
                choose = stoi(input, &pos);
            }
            catch(const invalid_argument& error){
                cout << " -> Invalid input. Try again: ";
                continue;
            }
            if (choose >= 1 && choose <= 8 && pos == input.size()){
                ExercisingOptionInChoise((infochoises)choose, information, users, userlogin);
                break;
            }
            cout << " -> Choose between 1 and 8: ";
        }
    }while((infochoises)choose >= 1 && (infochoises)choose <= 7);
}

void    loginMenu(vector<user> users, vector<info> information){
    char reponce = 'n';
    do{
        system("tput clear");
        user admin;
        string enetered;
        login userlogin;
        users = convertStringToUser();
        cout << "\n\n =======================================================" << endl;
        cout << "|\t\t\tlogin Scren\t\t\t|" << endl;
        cout << "|=======================================================|" << endl;
        cout << " -> enter username (q > quit): ";
        CHECK_EXIT(admin.nameuser);
        userlogin.username = admin.nameuser;
        cout << " -> enter password          : ";
        string pass;
        CHECK_EXIT(pass);
        try {
            size_t pos;
            admin.password = stoi(pass, &pos);
            if (pos != pass.size() && pass.size() != 4)
            throw invalid_argument("Invalid password!");
        }
        catch (const invalid_argument&) {
            cout << "Invalid password!" << endl;
            reponce = 'y';
            continue;
        }
        catch (const out_of_range&) {
            cout << "I need a four-digit password!" << endl;
            reponce = 'y';
            continue;
        }
        userlogin.password = admin.password;
        if (checkUserName(users, admin.nameuser, admin.password) == -1){
            reponce = 'y';
            cout << "this user {" << admin.nameuser << "} not found.";
            cin.clear();
            cin.get();
            continue;
        }
        else
            mainMenu(information, users, userlogin);
    } while (reponce == 'y');
    
}

int main(){
    vector<user> users;
    vector<info> information;
    loginMenu(users, information);
    return 0;
}