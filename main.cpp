#include<bits/stdc++.h>
using namespace std;

struct User{
    string username;
    string password;
};

User users[100];
int totalUsers = 0;

int findUser(string username){
    for (int i = 0; i < totalUsers; i++){
        if (users[i].username == username)
            return i;
    }

    return -1;
}

void saveUsers(){
    ofstream file("users.txt");

    for (int i = 0; i < totalUsers; i++){
        file << users[i].username << " "
             << users[i].password << endl;
    }

    file.close();
}

void loadUsers(){
    ifstream file("users.txt");

    totalUsers = 0;

    while (totalUsers < 100 &&
           file >> users[totalUsers].username
                >> users[totalUsers].password){
        totalUsers++;
    }

    file.close();
}

void registerUser(){
    if (totalUsers >= 100){
        cout << "User limit reached!\n";
        return;
    }

    string username, password;

    cout << "Enter Username: ";
    cin >> username;

    if (username == "admin" || findUser(username) != -1){
        cout << "Username already exists or is reserved!\n";
        return;
    }

    cout << "Enter Password: ";
    cin >> password;

    if (password.length() < 4){
        cout << "Password must contain at least 4 characters!\n";
        return;
    }

    users[totalUsers].username = username;
    users[totalUsers].password = password;

    totalUsers++;

    saveUsers();

    cout << "Registration Successful!\n";
}

int login(string &loggedUsername){
    string username, password;

    cout << "Username: ";
    cin >> username;

    cout << "Password: ";
    cin >> password;

    if (username == "admin" && password == "1234"){
        loggedUsername = "admin";
        cout << "Admin Login Successful!\n";
        return 2;
    }

    int index = findUser(username);

    if (index != -1 && users[index].password == password){
        loggedUsername = username;
        cout << "Login Successful!\n";
        return 1;
    }

    cout << "Invalid Username or Password!\n";
    return 0;
}

void addUser(){
    if (totalUsers >= 100){
        cout << "User limit reached!\n";
        return;
    }

    string username, password;

    cout << "Enter Username: ";
    cin >> username;

    if (username == "admin" || findUser(username) != -1){
        cout << "Username already exists!\n";
        return;
    }

    cout << "Enter Password: ";
    cin >> password;

    if (password.length() < 4){
        cout << "Password too short!\n";
        return;
    }

    users[totalUsers].username = username;
    users[totalUsers].password = password;

    totalUsers++;

    saveUsers();

    cout << "User Added Successfully!\n";
}

void displayUsers(){
    if (totalUsers == 0){
        cout << "No users found!\n";
        return;
    }

    cout << "\n--- Registered Users ---\n";

    for (int i = 0; i < totalUsers; i++){
        cout << i + 1 << ". "
             << users[i].username << endl;
    }
}

void searchUser(){
    string username;

    cout << "Enter Username: ";
    cin >> username;

    int index = findUser(username);

    if (index != -1){
        cout << "User Found!\n";
        cout << "Username: " << users[index].username << endl;
    }
    else{
        cout << "User Not Found!\n";
    }
}

void updateUser(string loggedUsername, bool isAdmin){
    string username;

    if (isAdmin){
        cout << "Enter Username to Update: ";
        cin >> username;
    }
    else{
        username = loggedUsername;
    }

    int index = findUser(username);

    if (index == -1){
        cout << "User Not Found!\n";
        return;
    }

    string newUsername, newPassword;

    cout << "Enter New Username: ";
    cin >> newUsername;

    if (newUsername == "admin" ||
        (findUser(newUsername) != -1 &&
         newUsername != users[index].username)){
        cout << "Username already exists!\n";
        return;
    }

    cout << "Enter New Password: ";
    cin >> newPassword;

    if (newPassword.length() < 4){
        cout << "Password too short!\n";
        return;
    }

    users[index].username = newUsername;
    users[index].password = newPassword;

    saveUsers();

    cout << "User Updated Successfully!\n";
}

void deleteUser(string loggedUsername, bool isAdmin){
    string username;

    if (isAdmin){
        cout << "Enter Username to Delete: ";
        cin >> username;
    }
    else{
        username = loggedUsername;
    }

    int index = findUser(username);

    if (index == -1){
        cout << "User Not Found!\n";
        return;
    }

    for (int i = index; i < totalUsers - 1; i++){
        users[i] = users[i + 1];
    }

    totalUsers--;

    saveUsers();

    cout << "User Deleted Successfully!\n";
}

void sortUsers(){
    User temp;

    for (int i = 0; i < totalUsers - 1; i++){
        for (int j = 0; j < totalUsers - i - 1; j++){
            if (users[j].username > users[j + 1].username){
                temp = users[j];
                users[j] = users[j + 1];
                users[j + 1] = temp;
            }
        }
    }

    saveUsers();

    cout << "Users Sorted Successfully!\n";

    displayUsers();
}

void dashboard(string username, bool isAdmin){
    int choice;

    do{
        cout << "\n===== DASHBOARD =====\n";
        cout << "1. Add User\n";
        cout << "2. Display Users\n";
        cout << "3. Search User\n";
        cout << "4. Update User\n";
        cout << "5. Delete User\n";
        cout << "6. Sort Users\n";
        cout << "7. Logout\n";

        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice){
            case 1:
                if (isAdmin)
                    addUser();
                else
                    cout << "Admin permission required!\n";
                break;

            case 2:
                if (isAdmin)
                    displayUsers();
                else
                    cout << "Admin permission required!\n";
                break;

            case 3:
                searchUser();
                break;

            case 4:
                updateUser(username, isAdmin);
                break;

            case 5:
                deleteUser(username, isAdmin);
                break;

            case 6:
                if (isAdmin)
                    sortUsers();
                else
                    cout << "Admin permission required!\n";
                break;

            case 7:
                cout << "Logged Out!\n";
                break;

            default:
                cout << "Invalid Choice!\n";
        }

    } while (choice != 7);
}

int main(){
    loadUsers();

    int choice;
    string loggedUsername;
    int status;

    do{
        cout << "\n===== LOGIN MANAGEMENT SYSTEM =====\n";
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";
        cout << "Choice: ";

        cin >> choice;

        switch (choice){
            case 1:
                registerUser();
                break;

            case 2:
                status = login(loggedUsername);

                if (status == 1 || status == 2){
                    dashboard(loggedUsername, status == 2);
                }
                break;

            case 3:
                cout << "Program Closed!\n";
                break;

            default:
                cout << "Invalid Choice!\n";
        }
    } while (choice != 3);

    return 0;
}
