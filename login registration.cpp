#include <iostream>
#include <fstream>
#include <string>
using namespace std;
const string FILE_NAME = "users.txt";
bool userExists(string username)
{
    ifstream file(FILE_NAME);
    string user, password;
    while (file >> user >> password)
    {
        if (user == username)
            return true;
    }
    return false;
}
void registerUser()
{
    string username, password;
    cout << "Enter new username: ";
    cin >> username;
    if (userExists(username))
    {
        cout << "Username already exists!\n";
        return;
    }
    cout << "Enter password (minimum 4 characters): ";
    cin >> password;
    if (password.length() < 4)
    {
        cout << "Password is too short!\n";
        return;
    }
    ofstream file(FILE_NAME, ios::app);
    if (!file)
    {
        cout << "Unable to save user!\n";
        return;
    }
    file << username << " " << password << endl;
    cout << "Registration successful!\n";
}
void loginUser()
{
    string username, password;
    string savedUser, savedPassword;
    cout << "Enter username: ";
    cin >> username;
    cout << "Enter password: ";
    cin >> password;
    ifstream file(FILE_NAME);
    while (file >> savedUser >> savedPassword)
    {
        if (savedUser == username && savedPassword == password)
        {
            cout << "Login successful!\n";
            cout << "Welcome, " << username << "!\n";
            return;
        }
    }
    cout << "Invalid username or password!\n";
}
int main()
{
    int choice;
    do
    {
        cout << "\n===== Login System =====\n";
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        switch (choice)
        {
            case 1:
                registerUser();
                break;
            case 2:
                loginUser();
                break;
            case 0:
                cout << "Goodbye!\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    }
    while (choice != 0);
    return 0;
}