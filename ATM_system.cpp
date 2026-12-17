#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

#define fileinfo "info.txt"

#define CHECK_EXIT(value) if (!getline(cin, value) || value == "q") { return; }

enum infochoises{
    QuickWithdraw = 1, 
    NormalWithdraw = 2, 
    Deposit = 3, 
    CheckBalence = 4, 
    Logout = 5
};

struct login{
    string accontnumber;
    int pincode;
};

struct info{
    string AccountNumber;
    string Name;
    int Pincode;
    string Phone;
    long double Balence;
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
        client.Pincode = stoi(data[2]);
        client.Phone = data[3];
        client.Balence = stold(data[4]);

        clients.push_back(client);
    }
    return clients;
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
             << client.Balence << endl;
    }
    file.close();
}

int    checkAccountNumber(vector<info> &information, string &Accontnumber, int &pincode){
    for(int i = 0; i <information.size(); i++){
        if ((information[i].AccountNumber == Accontnumber) && (information[i].Pincode == pincode)){
            return i;
        }
    }
    return -1;
}

void    DepositMenu(vector<info> &information, int indexOfAccontnumber){
    system("tput clear");
    long double count;
    cout << "\n\n ===============================================" << endl;
    cout << "|\t\t\tDeposit Screen\t\t|" << endl;
    cout << "|===============================================|" << endl;
    cout << " -> your balence is : " << information[indexOfAccontnumber].Balence << endl;
    cout << " -> How much would you like to Deposit (q > quit) : ";
    while (true){
        string input;
        CHECK_EXIT(input);
        if (input.empty()){
            cout << " -> Invalid input. Try again: ";
            continue;
        }
        size_t pos;
        try{
            count = stold(input, &pos);
        }
        catch (const invalid_argument &error){
            cout << " -> Invalid input. Try again: ";
            continue;
        }
        if (count < 100){
            cout << " -> This amount cannot be Deposital. please enter a different amount : ";
        }
        else if (count < information[indexOfAccontnumber].Balence && pos == input.size() ){
            information[indexOfAccontnumber].Balence += count;
            cout << " -> your balence is : " << information[indexOfAccontnumber].Balence << endl;
            SaveClientsToFile(information);
            break;
        }
        else
            cout << " -> The Deposit amount exceeds your balance; please enter a different amount : ";
    }
    cout << "\n -> The Deposit was completed successfully, press enter to continue...";
    cin.get();
}

void    NormalWithdrawMenu(vector<info> &information, int indexOfAccontnumber){
    system("tput clear");
    long double count;
    cout << "\n\n ===============================================" << endl;
    cout << "|\t\tNormal Withdraw Screen\t\t|" << endl;
    cout << "|===============================================|" << endl;
    cout << " -> your balence is : " << information[indexOfAccontnumber].Balence << endl;
    cout << " -> How much would you like to withdraw (q > quit) : ";
    while (true){
        string input;
        CHECK_EXIT(input);
        if (input.empty()){
            cout << " -> Invalid input. Try again: ";
            continue;
        }
        size_t pos;
        try{
            count = stold(input, &pos);
        }
        catch (const invalid_argument &error){
            cout << " -> Invalid input. Try again: ";
            continue;
        }
        if (count < 100){
            cout << " -> This amount cannot be withdrawn. please enter a different amount : ";
        }
        else if (count < information[indexOfAccontnumber].Balence && pos == input.size() ){
            information[indexOfAccontnumber].Balence -= count;
            cout << " -> your balence is : " << information[indexOfAccontnumber].Balence << endl;
            SaveClientsToFile(information);
            break;
        }
        else
            cout << " -> The withdrawal amount exceeds your balance; please enter a different amount : ";
    }
    cout << "\n -> The withdrawal was completed successfully, press enter to continue...";
    cin.get();
}

void    withdrawCount(vector<info> &information, int indexOfAccontnumber, int choose){
    switch (choose){
    case 1:
        if(information[indexOfAccontnumber].Balence > 20)
            information[indexOfAccontnumber].Balence -= 20;
        else
            cout << " -> your balence is less then 20$..." << endl;
        break;
    case 2:
        if(information[indexOfAccontnumber].Balence > 50)
            information[indexOfAccontnumber].Balence -= 50;
        else
            cout << " -> your balence is less then 50$..." << endl;
        break;
    case 3:
        if(information[indexOfAccontnumber].Balence > 100)
            information[indexOfAccontnumber].Balence -= 100;
        else
            cout << " -> your balence is less then 100$..." << endl;
        break;
    case 4:
        if(information[indexOfAccontnumber].Balence > 200)
            information[indexOfAccontnumber].Balence -= 200;
        else
            cout << " -> your balence is less then 200$..." << endl;
        break;
    case 5:
        if(information[indexOfAccontnumber].Balence > 400)
            information[indexOfAccontnumber].Balence -= 400;
        else
            cout << " -> your balence is less then 400$..." << endl;
        break;
    case 6:
        if(information[indexOfAccontnumber].Balence > 600)
            information[indexOfAccontnumber].Balence -= 600;
        else
            cout << " -> your balence is less then 600$..." << endl;
        break;
    case 7:
        if(information[indexOfAccontnumber].Balence > 1000)
            information[indexOfAccontnumber].Balence -= 1000;
        else
            cout << " -> your balence is less then 1000$..." << endl;
        break;
    default:
        break;
    }
}

void    QuickWithdrawMenu(vector<info> &information, int indexOfAccontnumber){
    system("tput clear");
    short choose;
    cout << "\n\n ===============================================" << endl;
    cout << "|\t\tQuick Withdraw Screen\t\t|" << endl;
    cout << "|===============================================|" << endl;
    cout << "|\t[1] 20$\t\t\t[2] 50$\t\t|" << endl;
    cout << "|\t[3] 100$\t\t[4] 200$\t|" << endl;
    cout << "|\t[5] 400$\t\t[6] 600$\t|" << endl;
    cout << "|\t[7] 1000$\t\t[8] Exit\t|" << endl;
    cout << "|_______________________________________________|" << endl;
    cout << " -> your balence is : " << information[indexOfAccontnumber].Balence << "$" << endl;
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
        catch (const invalid_argument &error){
            cout << " -> Invalid input. Try again: ";
            continue;
        }
        if (choose >= 1 && choose <= 8 && pos == input.size()){
            withdrawCount(information, indexOfAccontnumber, choose);
            cout << " -> your balence is : " << information[indexOfAccontnumber].Balence << endl;
            SaveClientsToFile(information);
            break;
        }
        cout << " -> Choose between 1 and 8: ";
    }
    cout << "\n -> press enter to continue...";

    cin.get();
}

void    CheckBalenceMenu(vector<info> &information, int indexOfAcontnumber){
    system("tput clear");
    cout << "\n\n ===============================================" << endl;
    cout << "|\t\tcheck Balence Screen\t\t|" << endl;
    cout << "|===============================================|" << endl;
    cout << " -> your balence is : " << information[indexOfAcontnumber].Balence << endl;
    cout << "\n -> press enter to continue...";
    cin.get();
}

void    ExercisingOptionInChoise(infochoises choose, vector<info> &informaiotn, string &Accontnumber, int &pincode){
    switch (choose){
    case infochoises::QuickWithdraw:
        QuickWithdrawMenu(informaiotn, checkAccountNumber(informaiotn, Accontnumber, pincode));
        break;
    case infochoises::NormalWithdraw:
        NormalWithdrawMenu(informaiotn, checkAccountNumber(informaiotn, Accontnumber, pincode));
        break;
    case infochoises::Deposit:
        DepositMenu(informaiotn, checkAccountNumber(informaiotn, Accontnumber, pincode));
        break;
    case infochoises::CheckBalence:
        CheckBalenceMenu(informaiotn, checkAccountNumber(informaiotn, Accontnumber, pincode));
        break;
    case infochoises::Logout:
        break;
    default:
        break;
    }
}

void    mainMenu(vector<info> &information, string &Accontnumber, int &pincode){
    short choose;
    do{
        system("tput clear");
        information = convertStringToInfo();
        cout << "\n\n ===============================================" << endl;
        cout << "|\t\tATM Main Menu Screen\t\t|" << endl;
        cout << "|===============================================|" << endl;
        cout << "|\t[1] Quick withdraw.\t\t\t|" << endl;
        cout << "|\t[2] Normal withdraw.\t\t\t|" << endl;
        cout << "|\t[3] Deposit.\t\t\t\t|" << endl;
        cout << "|\t[4] Check Balence.\t\t\t|" << endl;
        cout << "|\t[5] logout.\t\t\t\t|" << endl;
        cout << "|_______________________________________________|" << endl;
        cout << " -> Choose what do you want to do ? [1-5] : ";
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
            if (choose >= 1 && choose <= 5 && pos == input.size()){
                ExercisingOptionInChoise((infochoises)choose, information, Accontnumber, pincode);
                break;
            }
            cout << " -> Choose between 1 and 5: ";
        }
    }while((infochoises)choose >= 1 && (infochoises)choose <= 4);
}

void    loginMenu(vector<info> information){
    char reponce = 'n';
    do{
        system("tput clear");
        info admin;
        string enetered;
        information = convertStringToInfo();
        cout << "\n\n =======================================================" << endl;
        cout << "|\t\t\tlogin Scren\t\t\t|" << endl;
        cout << "|=======================================================|" << endl;
        cout << " -> enter Accontnumber (q > quit): ";
        CHECK_EXIT(admin.AccountNumber);
        cout << " -> enter pincode          : ";
        string pass;
        CHECK_EXIT(pass);
        try {
            size_t pos;
            admin.Pincode = stoi(pass, &pos);
            if (pos != pass.size() && pass.size() != 4)
            throw invalid_argument("Invalid picode!");
        }
        catch (const invalid_argument&) {
            cout << "Invalid pincode!" << endl;
            reponce = 'y';
            continue;
        }
        catch (const out_of_range&) {
            cout << "I need a four-digit picode!" << endl;
            reponce = 'y';
            continue;
        }
        if (checkAccountNumber(information, admin.AccountNumber, admin.Pincode) == -1){
            reponce = 'y';
            cout << "Accont number {" << admin.AccountNumber << "} or pincode {" << admin.Pincode << "} not correct .";
            cin.clear();
            cin.get();
            continue;
        }
        else{
            mainMenu(information, admin.AccountNumber, admin.Pincode);
            reponce = 'y';
        }
    } while (reponce == 'y');
    
}

int main(){
    vector<info> information;
    loginMenu(information);
    return 0;
}