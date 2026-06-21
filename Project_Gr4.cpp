#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>
#include <iomanip>
#include <ctime>
#include <cstdlib>
#include <stdexcept>
using namespace std;
struct User{
    string username;
    string fullName;
    string phone;
    string email;
    string address;
    string password;
    string role;
};
struct UserNode{
    User data;
    UserNode* next;
};
struct Book {
    string bookID;
    string title;
    string author;
    string category;
    int year;
    int quantity;
    bool isAvailable;
    Book* next;
};
struct BorrowRecord {
    string recordID;
    string bookID;
    string username;
    string borrowDate;
    string returnDate;
    string status;
    BorrowRecord* next;
};
struct Transaction {
    string transactionID;
    string username;
    string action;
    string timestamp;
    Transaction* next;
};
void setColor(int color){
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}
const int RED = 12;
const int GREEN = 10;
const int YELLOW = 14;
const int WHITE = 15;
const int CYAN = 11;
const int MAGENTA = 13;
void clearInput() {
    cin.clear();
    cin.ignore(1000, '\n');
}
void displayUserInfo(const User& u);
void displayBookInfo(const Book& b);
void logAction(const string& user, const string& action);
void validateRecord(const Book& b);
class DataManager {
public:
    virtual void displayData() = 0;
    virtual void saveToFile() = 0;
    virtual void loadFromFile() = 0;
    virtual ~DataManager() {}
};
class Record {
public:
    virtual string getID() = 0;
    virtual string getName() = 0;
    virtual void display() = 0;
    virtual ~Record() {}
};
class BookRecord : public Record {
private:
    Book* book;
public:
    BookRecord(Book* b) { book = b; }
    string getID() override { return book->bookID; }
    string getName() override { return book->title; }
    void display() override;
    friend void displayBookInfo(const Book& b);
    ~BookRecord() {}
};
class BorrowRecordData : public Record {
private:
    BorrowRecord* record;
public:
    BorrowRecordData(BorrowRecord* r) { record = r; }
    string getID() override { return record->recordID; }
    string getName() override { return record->username; }
    void display() override;
    ~BorrowRecordData() {}
};
class TransactionData : public Record {
private:
    Transaction* transaction;
public:
    TransactionData(Transaction* t) { transaction = t; }
    string getID() override { return transaction->transactionID; }
    string getName() override { return transaction->username; }
    void display() override;
    ~TransactionData() {}
};
class UserManager : public DataManager {
private:
    UserNode* head;
    User parseLine(string line){
        User u;
        string data[7];
        int start = 0;
        int index = 0;
        for(size_t i = 0; i <= line.length(); i++)
        {
            if(i == line.length() || line[i] == '|')
            {
                if(index < 7){
                    data[index] = line.substr(start, i - start);
                }
                start = i + 1;
                index++;
            }
        }
        if(index == 6){
            u.username = data[0];
			u.fullName = data[1];
			u.phone    = data[2];
			u.email    = data[3];
			u.address  = data[4];
			u.password = data[5];
			u.role     = data[6];
            return u;
        }
        if(index < 7){
            u.username = "";
            u.phone = "";
            u.email = "";
            u.address = "";
            u.password = "";
            u.role = "";
            return u;
        }
        u.username = data[0];
        u.fullName = data[1];
        u.phone    = data[2];
        u.email    = data[3];
        u.address  = data[4];
        u.password = data[5];
        u.role     = data[6];
        return u;
    }
    void appendNode(User u){
        UserNode* newNode = new UserNode;
        newNode->data = u;
        newNode->next = NULL;
        if(head == NULL){
            head = newNode;
        }else{
            UserNode* temp = head;
            while(temp->next != NULL){
                temp = temp->next;
            }
            temp->next = newNode;
        }
    }
public:
    UserManager(){
        head = NULL;
        loadFromFile();
    }
    ~UserManager(){
        UserNode* temp = head;
        while(temp != NULL){
            UserNode* toDelete = temp;
            temp = temp->next;
            delete toDelete;
        }
        head = NULL;
    }
    void loadFromFile(){
        ifstream file("user.txt");
        if (!file.is_open()){
            return;
        }
        string line;
        while (getline(file, line)){
            int len = line.length();
            if (len > 0){
                char lastChar = line.at(len - 1);
                if (lastChar == '\r')
                {
                    line = line.erase(len - 1);
                }
            }
            if (line == ""){
                continue;
            }
            User u = parseLine(line);
            if (u.username.empty()) {
                continue;
            }
            appendNode(u);
        }
        file.close();
    }
    int usernameExists(string username){
        UserNode* temp = head;
        while(temp != NULL)
        {
            if(temp->data.username == username)
                return 1;
            temp = temp->next;
        }
        return 0;
    }
    int deleteUser(string username){
        UserNode* temp = head;
        UserNode* prev = NULL;
        while(temp != NULL){
            if(temp->data.username == username){
                if(prev == NULL){
                    head = temp->next;
                }else{
                    prev->next = temp->next;
                }
                delete temp;
                saveToFile();
                return 1;
            }
            prev = temp;
            temp = temp->next;
        }
        return 0;
    }
    int login(string username, string password, string &outRole){
        UserNode* temp = head;
        while (temp != NULL){
            string u = temp->data.username;
            string p = temp->data.password;
            if (u == username && p == password){
                outRole = temp->data.role;
                return 1;
            }
            temp = temp->next;
        }
        return 0;
    }
    void addUser(User u){
        appendNode(u);
        ofstream file("user.txt", ios::app);
        if(file.is_open())
        {
            file << u.username << "|"
                 << u.fullName << "|"
                 << u.phone    << "|"
                 << u.email    << "|"
                 << u.address  << "|"
                 << u.password << "|"
                 << u.role     << endl;
            file.close();
        }
    }
    void displayData() override{
    cout << left;
    cout << setw(25) << "Username"
         << setw(30) << "Full Name"
         << setw(22) << "Phone Number"
         << setw(30) << "Email"
		 << setw(35) << "Address"
         << setw(8) << "Role"
         << endl;
    cout << string(140, '-') << endl;
    UserNode* temp = head;
    while(temp != NULL){
        cout << setw(25) << temp->data.username
      		 << setw(30) << temp->data.fullName
      		 << setw(22) << temp->data.phone
             << setw(30) << temp->data.email
             << setw(30) << temp->data.address
             << setw(8) << temp->data.role
             << endl;
        temp = temp->next;
    }
}    
    void saveToFile() override{
        ofstream file("user.txt");
        UserNode* temp = head;
        while(temp != NULL){
            file << temp->data.username << "|"
                 << temp->data.fullName << "|"
                 << temp->data.phone    << "|"
                 << temp->data.email    << "|"
                 << temp->data.address  << "|"
                 << temp->data.password << "|"
                 << temp->data.role     << "\n";
            temp = temp->next;
        }
        file.close();
    }
    int getRole(string username, string &outRole){
        UserNode* temp = head;
        while(temp != NULL){
            if(temp->data.username == username){
                outRole = temp->data.role;
                return 1;
            }
            temp = temp->next;
        }
        return 0;
    }
    void displayDataByRole(string role1, string role2 = ""){
        cout << left;
        cout << setw(25) << "Username" 
             << setw(30) << "Full Name"
             << setw(22) << "Phone Number"
             << setw(30) << "Email" 
             << setw(35) << "Address"
             << setw(8)  << "Role" << endl;
        cout << string(150, '-') << endl;
        UserNode* temp = head;
        while(temp != NULL){
            if(temp->data.role == role1 || (!role2.empty() && temp->data.role == role2)){
                cout << setw(25) << temp->data.username
                     << setw(30) << temp->data.fullName
                     << setw(22) << temp->data.phone
                     << setw(30) << temp->data.email
                     << setw(30) << temp->data.address
                     << setw(8) << temp->data.role
                     << endl;
            }
            temp = temp->next;
        }
    }
    friend void displayUserInfo(const User& u);
    friend void logAction(const string& user, const string& action);
    friend void displayBorrowInfo(const BorrowRecord& br);
};
string currentUser = "";
string currentRole = "";
bool goToAdminMenu = false;
void loadBooksFromFile();
void saveBooksToFile();
void displayBook(Book* book);
void displayAllBooks();
void searchByID();
void searchByTitle();
void searchByAuthor();
void searchByCategory();
void searchByYear();
void sortRecords();
void bubbleSortByID(Book* arr[], int n, bool ascending = true);
void bubbleSortByTitle(Book* arr[], int n, bool ascending = true);
void bubbleSortByAuthor(Book* arr[], int n, bool ascending = true);
void bubbleSortByYear(Book* arr[], int n, bool ascending = true);
void bubbleSortByCategory(Book* arr[], int n, bool ascending = true);
void deleteBookByID(string id);
void generateReport();
void saveReportToFile();
void viewSavedReport();
void manageBorrow();
void searchBorrowRecords();
void borrowBook();
void returnBook();
void viewBorrowRecords();
void loadBorrowFromFile();
void saveBorrowToFile();
void loadTransactionLog();
void saveTransactionLog();
void addTransaction(string action);
void registerCustomer();
bool loginCustomer();
void logoutCustomer();
void registerAdmin();
void addBook();
void editBook();
void deleteBook();
void generateSummaryReport();
void editBookAdmin();
void displayBookAdmin();
void searchBookAdmin();
void sortBookAdmin();
void deleteBookAdmin();
void summaryReportAdmin();
void viewBooks();
void searchBooks();
void manageUsers();
void mainMenu();
void displayBook(string bookID);
bool searchByTitle(string keyword, Book* results[], int& resultCount);
void generateReport(string filename);
void customerSummaryReport();
void myBorrowingReport();
void sortBorrowRecords();
void enhancedManageUsers();
void displayBorrowInfo(const BorrowRecord& br);
bool validEmail(string email);
bool usernameExists(string username);
void createAccount(string createdBy, bool canChooseRole);
UserManager userManager;
Book* bookHead = NULL;
BorrowRecord* borrowHead = NULL;
Transaction* transactionHead = NULL;
int bookCount = 0;
int borrowCount = 0;
int transactionCount = 0;
const int MAX_BOOKS = 100;
string getCurrentTimestamp() {
    time_t now = time(0);
    string dt = string(ctime(&now));
    if (!dt.empty() && dt[dt.length() - 1] == '\n') {
        dt.erase(dt.length() - 1);
    }
    return dt;
}
int generateID() {
    static int id = 1000;
    return ++id;
}
void displayUserInfo(const User& u) {
    setColor(CYAN);
    cout << "User Information:\n";
    cout << "Username: " << u.username << "\n";
    cout << "Username: " << u.fullName << "\n";
    cout << "Phone: " << u.phone << "\n";
    cout << "Email: " << u.email << "\n";
    cout << "Address: " << u.address << "\n";
    cout << "Role: " << u.role << "\n";
    setColor(WHITE);
}
void displayBookInfo(const Book& b) {
    setColor(CYAN);
    cout << "Book Information:\n";
    cout << "ID: " << b.bookID << "\n";
    cout << "Title: " << b.title << "\n";
    cout << "Author: " << b.author << "\n";
    cout << "Category: " << b.category << "\n";
    cout << "Year: " << b.year << "\n";
    cout << "Quantity: " << b.quantity << "\n";
    setColor(WHITE);
}
void logAction(const string& user, const string& action) {
    cout << "[LOG] User: " << user << " | Action: " << action << " | Time: " << getCurrentTimestamp();
}
void validateRecord(const Book& b) {
    if (b.bookID.empty() || b.title.empty()) {
        throw runtime_error("Invalid book record: Missing required fields");
    }
}
void BookRecord::display() {
    if (book != NULL) {
        cout << "Book ID: " << book->bookID << " | Title: " << book->title << endl;
    }
}
void BorrowRecordData::display() {
    if (record != NULL) {
        cout << "Record ID: " << record->recordID << " | User: " << record->username << " | Status: " << record->status << endl;
    }
}
void TransactionData::display() {
    if (transaction != NULL) {
        cout << "Transaction ID: " << transaction->transactionID << " | User: " << transaction->username << " | Action: " << transaction->action << endl;
    }
}
int main(){
    try {
        loadBooksFromFile();
        loadBorrowFromFile();
        loadTransactionLog();
        int choice;
        while(true){
            system("cls");
            cout << "\n==================================================\n";
            cout << "          VISTA SMART LIBRARY SYSTEM\n";
            cout << "==================================================\n";
            setColor(WHITE);
            cout << "1. Login\n";
            cout << "2. Register\n";
            cout << "3. Exit\n";
            cout << "Choice : ";
            cin >> choice;
            cin.ignore(1000, '\n');
            if (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                setColor(RED);
                cout << "\nInvalid Choice! Please enter a number.\n";
                setColor(WHITE);
                system("pause");
                continue;
            }
            if(choice == 1)
            {
                if(loginCustomer())
                {
                    system("cls");
                    mainMenu();
                }
            }else if(choice == 2){
                registerCustomer();
            }
            else if(choice == 3){
                setColor(GREEN);
                cout << "\nThank You. Goodbye!\n";
                setColor(WHITE);
                break;
            }else{
                setColor(RED);
                cout << "\nInvalid Choice!\n";
                setColor(WHITE);
                system("pause");
            }
        }
    }
    catch (const exception& e) {
        setColor(RED);
        cout << "\nFatal Error: " << e.what() << endl;
        setColor(WHITE);
        system("pause");
    }
    return 0;
}
	bool isChar(char c){
	    return ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'));
}
bool validEmail(string email){
    int At = -1, Dot = -1;
    int AtCount = 0, DotCount = 0;
    for (size_t i = 0; i < email.length(); i++) {
        if (email[i] == '@') {
            At = i;
            AtCount++;
        }
        else if (email[i] == '.') {
            Dot = i;
            DotCount++;
        }
    }
    if (AtCount != 1){
        return 0;
    }
    if (DotCount < 1){
        return 0;
    }
    if (At == -1 || Dot == -1){
        return 0;
    }
    if (At > Dot){
        return 0;
    }
    if (Dot >= (int)(email.length() - 1) || At == 0){
        return 0;
    }
    if (Dot - At <= 1){
        return 0;
    }
    return 1;
}
bool usernameExists(string username){
    return userManager.usernameExists(username);
}
void registerCustomer(){
    createAccount("self", false);
}
bool loginCustomer(){
    while(true){
        system("cls");
        string username, password;
        cout << "\n==================================================\n";
        cout << "                      LOGIN\n";
        cout << "==================================================\n";
        setColor(WHITE);
        cout << "Username : ";
        getline(cin, username);
        cout << "Password : ";
        getline(cin, password);
        string role;
        if(userManager.login(username, password, role)){
            currentUser = username;
            currentRole = role;
            setColor(GREEN);
            cout << "\nLogin Successful!\n";
            setColor(WHITE);
            addTransaction("LOGIN");
            system("pause");
            return true;
        }
        setColor(RED);
        cout << "\nInvalid Username Or Password. Please try again.\n";
        setColor(WHITE);
        cout << "\n--------------------------------------------------\n";
        cout << "[T] Try Again\n";
        cout << "[B] Back To Menu\n";
        cout << "--------------------------------------------------\n";
        cout << "Choice : ";
        string choice;
        getline(cin, choice);
        if(choice == "B" || choice == "b"){
            system("cls");
            return 0;
        }else if(choice == "T" || choice == "t"){
            continue;
        }else{
            setColor(RED);
            cout << "\nInvalid Choice!\n";
            setColor(WHITE);
            system("pause");
            continue;
        }
    }
}
void logoutCustomer(){
    addTransaction("LOGOUT");
    currentUser = "";
    currentRole = "";
    setColor(GREEN);
    cout << "\nLogout Successful!\n";
    setColor(WHITE);
    system("pause");
    system("cls");
}
void registerAdmin(){
    createAccount("admin", false);
}
void manageUsersAdmin(){
    int choice;
    while(true){
        system("cls");
        setColor(CYAN);
        cout << "\n==================================================\n";
        cout << "               MANAGE USERS (Admin)\n";
        cout << "==================================================\n";
        setColor(WHITE);
        cout << "\n1. View All Users\n";
        cout << "2. Delete User Account\n";
        cout << "3. Back\n";
        cout << "\nChoice: ";
        cin >> choice;
        cin.ignore();
        if(choice == 1){
            userManager.displayDataByRole("user");
            system("pause");
        }
        else if(choice == 2){
            while(true){
                string username;
                userManager.displayDataByRole("user");
                cout << endl;
                cout << "\nEnter username to delete: ";
                getline(cin, username);
                string targetRole;
                if (username == currentUser) {
                    setColor(RED);
                    cout << "\nCannot delete your own account!\n";
                    setColor(WHITE);
                } else if (!userManager.getRole(username, targetRole) ||
                           (targetRole != "user")) {
                    setColor(RED);
                    cout << "\nUser '" << username << "' User not found or cannot be manage. Please try another.\n";
                    setColor(WHITE);
                } else {
                    setColor(YELLOW);
                    cout << "\nAre you sure you want to delete user '" << username << "'? (Y/N): ";
                    char confirm;
                    cin >> confirm;
                    cin.ignore();
                    if (confirm == 'Y' || confirm == 'y') {
                        if (userManager.deleteUser(username)) {
                            setColor(GREEN);
                            cout << "\nUser deleted successfully!\n";
                            setColor(WHITE);
                            addTransaction("DELETE_USER: " + username);
                        } else {
                            setColor(RED);
                            cout << "\nFailed to delete user!\n";
                            setColor(WHITE);
                        }
                    } else {
                        setColor(YELLOW);
                        cout << "\nDeletion cancelled.\n";
                        setColor(WHITE);
                    }
                }
                cout << "\n1. Continue Delete Account\n";
                cout << "2. Back to Menu\n";
                cout << "\nChoice: ";
                int subChoice;
                cin >> subChoice;
                cin.ignore();
                if(subChoice == 2){
                    break;
                }
                else if(subChoice == 1){
                    continue;
                }
                else{
                    setColor(RED);
                    cout << "\nInvalid Choice! Returning to menu.\n";
                    setColor(WHITE);
                    system("pause");
                    break;
                }
            }
        }
        else if(choice == 3){
            return;
        }
        else{
            setColor(RED);
            cout << "\nInvalid Choice!\n";
            setColor(WHITE);
            system("pause");
        }
    }
}
void createAccount(string createdBy, bool canChooseRole){
    system("cls");
    User newUser;
    string confirmPassword;
    string choice;
    string roleChoice;
    cout << "\n==================================================\n";
    cout << "                 REGISTER ACCOUNT\n";
    cout << "==================================================\n";
    setColor(WHITE);
    if(canChooseRole){
        while(true){
            cout << "Role [1]Admin [2]User [B]Back : ";
            getline(cin, roleChoice);
            if(roleChoice == "B" || roleChoice == "b"){
                return;
            }
            if(roleChoice == "1" || roleChoice == "2")
                break;
            setColor(RED);
            cout << "\nInvalid Choice. Please enter 1, 2, or B.\n\n";
            setColor(WHITE);
        }
    }
    while(true){
        cout << "Username : ";
        getline(cin, newUser.username);
        if(newUser.username.empty()){
            setColor(RED);
            cout << "\nUsername cannot be empty.\n\n";
            setColor(WHITE);
            continue;
        }
        if(usernameExists(newUser.username)){
            setColor(RED);
            cout << "\nUsername already exists. Please change another.\n\n";
            setColor(WHITE);
            continue;
        }
        break;
    }
    while(true){
        cout << "Full Name : ";
        getline(cin, newUser.fullName);
        if(newUser.fullName.empty()){
            setColor(RED);
            cout << "\nFull name cannot be empty! Please try again.\n\n";
            setColor(WHITE);
            continue;
        }
        break;
    }
    while (true){
	    cout << "Phone Number (digits only): ";
	    getline(cin, newUser.phone);
	    if (newUser.phone == ""){
	        setColor(RED);
	        cout << "\nPhone number cannot be empty. Please try again.\n\n";
	        setColor(WHITE);
	        continue;
	    }
	    int phoneLength = newUser.phone.length();
	    if (phoneLength < 9 || phoneLength > 12){
	        setColor(RED);
	        cout << "\nInvalid phone number. Please try again.\n\n";
	        setColor(WHITE);
	        continue;
	    }
	    int validPhone = 1;
	    for (int i = 0; i < phoneLength; i++){
	        if (newUser.phone[i] < '0' || newUser.phone[i] > '9'){
	            validPhone = 0;
	        }
	    }
	    if (validPhone == 0){
	        setColor(RED);
	        cout << "\nPhone number must contain only digits.\n\n";
	        setColor(WHITE);
	        continue;
	    }
	    break;
		}
	    while(true){
	        cout << "Email (optional) : ";
	        getline(cin, newUser.email);
	        if(newUser.email.empty()){
	            break;
	        }
	        if(!validEmail(newUser.email)){
	            setColor(RED);
	            cout << "\nPlease enter an valid email.\n";
	            cout << "Example: user@domain.com\n\n";
	            setColor(WHITE);
	            continue;
	        }
	    break;
    }
    cout << "Address (optional) : ";
    getline(cin, newUser.address);
    while(true){
        cout << "Password : ";
        getline(cin, newUser.password);
        if(newUser.password.empty())
        {
            setColor(RED);
            cout << "\nPassword cannot be empty! Please try again.\n\n";
            setColor(WHITE);
            continue;
        }else if (newUser.password.length() < 8){
        setColor(RED);
        cout << "\nPassword must be at least 8 characters and include special character. Please try again.\n\n";
        setColor(WHITE);
        continue;
    	}
    	int hasSpecial = 0;
    for (int i = 0; i < newUser.password.length(); i++){
        char c = newUser.password[i];
        if (!((c >= 'A' && c <= 'Z') ||
              (c >= 'a' && c <= 'z') ||
              (c >= '0' && c <= '9')))
        {
            hasSpecial = 1;
        }
    }
	    if (hasSpecial == 0){
	        setColor(RED);
	        cout << "\nPassword must be at least 8 characters and include special character. Please try again.\n\n";
	        setColor(WHITE);
	        continue;
	    }
	break;
    }
    while(true){
        cout << "Confirm Password : ";
        getline(cin, confirmPassword);
        if(confirmPassword.empty()){
            setColor(RED);
            cout << "\nConfirm Password cannot be empty! Please try again.\n\n";
            setColor(WHITE);
            continue;
        }
        if(newUser.password != confirmPassword){
            setColor(RED);
            cout << "\nPassword does not match! Please try again.\n\n";
            setColor(WHITE);
            continue;
        }
        break;
    }
    cout << "\n--------------------------------------------------\n";
    cout << "[R] Register Now\n";
    cout << "[C] Cancel Registration\n";
    cout << "--------------------------------------------------\n";
    cout << "Choice : ";
    getline(cin, choice);
    if(choice == "C" || choice == "c"){
        return;
    }
    if(choice != "R" && choice != "r"){
        setColor(RED);
        cout << "\nInvalid Choice!\n";
        setColor(WHITE);
        system("pause");
        return;
    }
    if(canChooseRole){
        newUser.role = (roleChoice == "1") ? "admin" : "user";
    }else{
        newUser.role = "user";
    }
    userManager.addUser(newUser);
    addTransaction("REGISTER");
    setColor(GREEN);
    cout << "\nRegistration Successful!\n";
    setColor(WHITE);
    if(createdBy == "self"){
        currentUser = newUser.username;
        currentRole = "user";
        system("pause");
        mainMenu();
    }
    else{
        system("pause");
    }
}
void mainMenu(){
    int choice;
    while(true){
    	if (currentUser.empty() || currentRole.empty()) {
            system("cls");
            setColor(YELLOW);
            cout << "\nYou have been logged out!\n";
            setColor(WHITE);
            system("pause");
            return; 
        }
        system("cls");
        cout << "\n==================================================\n";
        cout << "          VISTA SMART LIBRARY SYSTEM\n";
        cout << "==================================================\n";
        setColor(WHITE);
        cout << "Logged in as: " << currentUser << " (" << currentRole << ")\n\n";
        int menuAction[20];
        int optionCount = 0;
        menuAction[++optionCount] = 1;
        cout << optionCount << ". View Books\n";
        menuAction[++optionCount] = 2;
        cout << optionCount << ". Search Books\n";
        if(currentRole == "admin" || currentRole == "superadmin"){
            menuAction[++optionCount] = 3;
            cout << optionCount << ". Add Book\n";
            menuAction[++optionCount] = 4;
            cout << optionCount << ". Edit Book\n";
            menuAction[++optionCount] = 5;
            cout << optionCount << ". Delete Book\n";
            menuAction[++optionCount] = 6;
            cout << optionCount << ". Search Record\n";
            menuAction[++optionCount] = 7;
            cout << optionCount << ". Sort Record\n";
            menuAction[++optionCount] = 8;
            cout << optionCount << ". Summary Report\n";
        }
        if(currentRole == "user" || currentRole == "admin" || currentRole == "superadmin"){
            menuAction[++optionCount] = 9;
            cout << optionCount << ". Borrow/Return Book\n";
        }
        if(currentRole == "admin"){
            menuAction[++optionCount] = 10;
            cout << optionCount << ". Manage Users\n";
            menuAction[++optionCount] = 11;
            cout << optionCount << ". Create New User\n";
        }
        if(currentRole == "superadmin"){
            menuAction[++optionCount] = 10;
            cout << optionCount << ". Manage Users\n";
            menuAction[++optionCount] = 11;
            cout << optionCount << ". Create Admin/User Account\n";
        }
        int logoutOption = ++optionCount;
        menuAction[logoutOption] = 0;
        cout << "\n" << logoutOption << ". Logout\n";
        cout << "--------------------------------------------------\n";
        cout << "Choice : ";
        cin >> choice;
        cin.ignore(1000, '\n');
        if(cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            setColor(RED);
            cout << "\nInvalid Choice!\n";
            setColor(WHITE);
            system("pause");
            continue;
        }
        int action = -1;
        if(choice >= 1 && choice <= optionCount){
            action = menuAction[choice];
        }
        try {
            switch(action){
                case 1:
                    viewBooks();
                    break;
                case 2:
                    searchBooks();
                    break;
                case 3:
                    if(currentRole == "admin" || currentRole == "superadmin")
                        addBook();
                    else {
                        setColor(RED);
                        cout << "\nAccess Denied!\n";
                        setColor(WHITE);
                        system("pause");
                    }
                    break;
                case 4:
                    if(currentRole == "admin" || currentRole == "superadmin")
                        editBook();
                    else {
                        setColor(RED);
                        cout << "\nAccess Denied!\n";
                        setColor(WHITE);
                        system("pause");
                    }
                    break;
                case 5:
                    if(currentRole == "admin" || currentRole == "superadmin")
                        deleteBook();
                    else {
                        setColor(RED);
                        cout << "\nAccess Denied!\n";
                        setColor(WHITE);
                        system("pause");
                    }
                    break;
                case 6:
                    if(currentRole == "admin" || currentRole == "superadmin")
                        searchBookAdmin();
                    else {
                        setColor(RED);
                        cout << "\nAccess Denied!\n";
                        setColor(WHITE);
                        system("pause");
                    }
                    break;
                case 7:
                    if(currentRole == "admin" || currentRole == "superadmin")
                        sortBookAdmin();
                    else {
                        setColor(RED);
                        cout << "\nAccess Denied!\n";
                        setColor(WHITE);
                        system("pause");
                    }
                    break;
                case 8:
                    if(currentRole == "admin" || currentRole == "superadmin")
                        summaryReportAdmin();
                    else {
                        setColor(RED);
                        cout << "\nAccess Denied!\n";
                        setColor(WHITE);
                        system("pause");
                    }
                    break;
                case 9:
                    if(currentRole == "user" || currentRole == "admin" || currentRole == "superadmin")
                        manageBorrow();
                    else {
                        setColor(RED);
                        cout << "\nAccess Denied!\n";
                        setColor(WHITE);
                        system("pause");
                    }
                    break;
                case 10:
                    if(currentRole == "admin")
                        manageUsersAdmin();
                    else if(currentRole == "superadmin")
                        manageUsers();
                    else {
                        setColor(RED);
                        cout << "\nAccess Denied!\n";
                        setColor(WHITE);
                        system("pause");
                    }
                    break;
                case 11:
                	if(currentRole == "admin")
                        registerAdmin();
                    else if(currentRole == "superadmin")
                        createAccount("superadmin", true);
                    else {
                        setColor(RED);
                        cout << "\nAccess Denied!\n";
                        setColor(WHITE);
                        system("pause");
                    }
                    break;
                case 0:
                    logoutCustomer();
                    return;
                default:
                    setColor(RED);
                    cout << "\nInvalid Choice!\n";
                    setColor(WHITE);
                    system("pause");
            }
        }
        catch (const exception& e) {
            setColor(RED);
            cout << "\nError: " << e.what() << endl;
            setColor(WHITE);
            system("pause");
        }
    }
}
void viewBooks(){
    system("cls");
    setColor(CYAN);
    cout << "\n==================================================\n";
    cout << "                    VIEW BOOKS\n";
    cout << "==================================================\n";
    setColor(WHITE);
    displayAllBooks();
    system("pause");
}
void searchBooks(){
    system("cls");
    setColor(CYAN);
    cout << "\n==================================================\n";
    cout << "                   SEARCH BOOKS\n";
    cout << "==================================================\n";
    setColor(WHITE);
    cout << "\n1. Search by Title\n";
    cout << "2. Search by Author\n";
    cout << "3. Search by Category\n";
    cout << "4. Back to Menu\n";
    cout << "\nChoice: ";
    int choice;
    cin >> choice;
    if (cin.fail()) {
        clearInput();
        setColor(RED);
        cout << "\nInvalid Choice!\n";
        setColor(WHITE);
        system("pause");
        return;
    }
    cin.ignore();
    switch(choice) {
        case 1: searchByTitle(); break;
        case 2: searchByAuthor(); break;
        case 3: searchByCategory(); break;
        case 4: return;
        default:
            setColor(RED);
            cout << "\nInvalid Choice!\n";
            setColor(WHITE);
            system("pause");
    }
}
void addBook(){
    system("cls");
    setColor(CYAN);
    cout << "\n==================================================\n";
    cout << "                   ADD NEW BOOK\n";
    cout << "==================================================\n";
    setColor(WHITE);
    try {
        Book* newBook = new Book();
        cout << "\nEnter Book ID: ";
        cin >> newBook->bookID;
        cin.ignore();
        Book* current = bookHead;
        while (current != NULL){
            if (current->bookID == newBook->bookID){
                setColor(RED);
                cout << "\nBook ID already exists!\n";
                setColor(WHITE);
                delete newBook;
                system("pause");
                return;
            }
            current = current->next;
        }
        cout << "Enter Title: ";
        getline(cin, newBook->title);
        cout << "Enter Author: ";
        getline(cin, newBook->author);
        cout << "Enter Category: ";
        getline(cin, newBook->category);
        cout << "Enter Year: ";
        cin >> newBook->year;
        if (cin.fail()){
            cin.clear();
            cin.ignore(1000, '\n');
            delete newBook;
            throw runtime_error("Invalid year entered");
        }
        cout << "Enter Quantity: ";
        cin >> newBook->quantity;
        if (cin.fail()){
            cin.clear();
            cin.ignore(1000, '\n');
            delete newBook;
            throw runtime_error("Invalid quantity entered");
        }
        cin.ignore(1000, '\n');
        newBook->isAvailable = (newBook->quantity > 0);
        newBook->next = bookHead;
        bookHead = newBook;
        bookCount++;
        validateRecord(*newBook);
        saveBooksToFile();
        addTransaction("ADD_BOOK: " + newBook->bookID);
        setColor(GREEN);
        cout << "\nBook added successfully!\n";
        setColor(WHITE);
    }
    catch(const exception& e)
	{
        setColor(RED);
        cout << "\nError: " << e.what() << endl;
        setColor(WHITE);
    }
    system("pause");
}
void editBook(){
    system("cls");
    setColor(CYAN);
    cout << "\n==================================================\n";
    cout << "                    EDIT BOOK\n";
    cout << "==================================================\n";
    setColor(WHITE);
    if (bookHead == NULL){
        setColor(RED);
        cout << "\nNo books available!\n";
        setColor(WHITE);
        system("pause");
        return;
    }
    string id;
    cout << "\nEnter Book ID to edit: ";
    getline(cin, id);
    Book* current = bookHead;
    Book* bookToEdit = NULL;
    while (current != NULL) {
        if (current->bookID == id){
            bookToEdit = current;
            break;
        }
        current = current->next;
    }
    if (bookToEdit == NULL){
        setColor(RED);
        cout << "\nBook with ID " << id << " not found!\n";
        setColor(WHITE);
        system("pause");
        return;
    }
    setColor(YELLOW);
    cout << "\nCURRENT BOOK DETAILS\n";
    setColor(WHITE);
    displayBook(bookToEdit);
    cout << "\nEnter new details (press Enter to keep current):\n";
    string newTitle;
    cout << "Title (" << bookToEdit->title << "): ";
    getline(cin, newTitle);
    if (!newTitle.empty()) bookToEdit->title = newTitle;
    string newAuthor;
    cout << "Author (" << bookToEdit->author << "): ";
    getline(cin, newAuthor);
    if (!newAuthor.empty()) bookToEdit->author = newAuthor;
    string newCategory;
    cout << "Category (" << bookToEdit->category << "): ";
    getline(cin, newCategory);
    if (!newCategory.empty()) bookToEdit->category = newCategory;
    string newYear;
    cout << "Year (" << bookToEdit->year << "): ";
    getline(cin, newYear);
    if (!newYear.empty()){
        try {
            bookToEdit->year = stoi(newYear);
        } catch (const exception&) {
            setColor(RED);
            cout << "\nInvalid year, keeping previous value.\n";
            setColor(WHITE);
        }
    }
    string newQuantity;
    cout << "Quantity (" << bookToEdit->quantity << "): ";
    getline(cin, newQuantity);
    if (!newQuantity.empty()){
        try {
            bookToEdit->quantity = stoi(newQuantity);
            bookToEdit->isAvailable = (bookToEdit->quantity > 0);
        } catch (const exception&){
            setColor(RED);
            cout << "\nInvalid quantity, keeping previous value.\n";
            setColor(WHITE);
        }
    }
    try{
        validateRecord(*bookToEdit);
        saveBooksToFile();
        addTransaction("EDIT_BOOK: " + bookToEdit->bookID);
        setColor(GREEN);
        cout << "\nBook updated successfully!\n";
        setColor(WHITE);
    }
    catch(const exception& e){
        setColor(RED);
        cout << "\nError: " << e.what() << endl;
        setColor(WHITE);
    }
    system("pause");
}
void displayAllBooks(){
    system("cls");
    setColor(CYAN);
    cout << "\n==================================================\n";
    cout << "                    ALL BOOKS\n";
    cout << "==================================================\n";
    setColor(WHITE);
    if (bookHead == NULL){
        setColor(RED);
        cout << "\nNo books available!\n";
        setColor(WHITE);
        return;
    }
    Book* current = bookHead;
    int count = 0;
    cout << "\n " << left << setw(6) << "ID" << left << setw(25) << "Title" << left << setw(21) << "Author" << left << setw(15) << "Category" << left << setw(6) << "Year" << left << setw(5) << "Qty" << "Status\n";
    cout << "===================================================================================\n";
    while (current != NULL) {
        string title = current->title;
        if (title.length() > 22) title = title.substr(0, 19) + "...";
        string author = current->author;
        if (author.length() > 20) author = author.substr(0, 17) + "...";
        cout << " " << left << setw(6) << current->bookID
             << left << setw(25) << title
             << left << setw(21) << author
             << left << setw(15) << current->category
             << left << setw(6) << current->year
             << left << setw(5) << current->quantity
             << (current->isAvailable ? "Avail" : "Borrow") << "\n";
        current = current->next;
        count++;
    }
    setColor(CYAN);
    cout << "\n==================================================\n";
    setColor(WHITE);
    cout << "Total Books: " << count << "\n";
    setColor(CYAN);
    cout << "==================================================\n";
    setColor(WHITE);
}
void displayBook(Book* book){
    if (book == NULL) return;
    setColor(CYAN);
    cout << "\n==================================================\n";
    cout << "                   BOOK DETAILS\n";
    cout << "==================================================\n";
    setColor(WHITE);
    cout << "Book ID     : " << book->bookID << "\n";
    cout << "Title       : " << book->title << "\n";
    cout << "Author      : " << book->author << "\n";
    cout << "Category    : " << book->category << "\n";
    cout << "Year        : " << book->year << "\n";
    cout << "Quantity    : " << book->quantity << "\n";
    cout << "Status      : " << (book->isAvailable ? "Available" : "Borrowed") << "\n";
    setColor(CYAN);
    cout << "==================================================\n";
    setColor(WHITE);
}
void searchBookAdmin(){
    int choice;
    do {
        system("cls");
        setColor(CYAN);
        cout << "\n==================================================\n";
        cout << "                  SEARCH RECORD\n";
        cout << "==================================================\n";
        setColor(WHITE);
        cout << "\n1. Search by Book ID (Binary Search)\n";
        cout << "2. Search by Title\n";
        cout << "3. Search by Author\n";
        cout << "4. Search by Category\n";
        cout << "5. Search by Year\n";
        cout << "6. Back to Admin Menu\n";
        cout << "\nChoice: ";
        cin >> choice;
        if (cin.fail()) {
            clearInput();
            choice = 0;
        } else {
            clearInput();
        }
        switch(choice) {
            case 1: searchByID(); break;
            case 2: searchByTitle(); break;
            case 3: searchByAuthor(); break;
            case 4: searchByCategory(); break;
            case 5: searchByYear(); break;
            case 6:
                return;
            default:
                setColor(RED);
                cout << "\nInvalid Choice!\n";
                setColor(WHITE);
                system("pause");
        }
        if (goToAdminMenu == true) {
            goToAdminMenu = false;
            return;
        }
    } while(choice != 6);
}
void searchByID(){
    system("cls");
    setColor(CYAN);
    cout << "\n==================================================\n";
    cout << "                   SEARCH BY ID\n";
    cout << "==================================================\n";
    setColor(WHITE);
    Book* arr[MAX_BOOKS];
    int n = 0;
    Book* current = bookHead;
    while (current != NULL && n < MAX_BOOKS) {
        arr[n++] = current;
        current = current->next;
    }
    bubbleSortByID(arr, n);
    string id;
    cout << "\nEnter Book ID(B001-B050): ";
    getline(cin, id);
    while (!id.empty() && (id.front() == ' ' || id.front() == '\t')) id.erase(id.begin());
    while (!id.empty() && (id.back() == ' ' || id.back() == '\t' || id.back() == '\r')) id.pop_back();
    for (int i = 0; i < id.length(); i++) id[i] = toupper(id[i]);
    int first = 0;
    int last = n - 1;
    int mid;
    int found = 0;
    Book* foundBook = NULL;
    while((found == 0) && (first <= last))
    {
        mid = (first + last) / 2;
        if(id == arr[mid]->bookID)
        {
            found = 1;
            foundBook = arr[mid];
        }
        else
        {
            if(id < arr[mid]->bookID)
            {
                last = mid - 1;
            }
            else
            {
                first = mid + 1;
            }
        }
    }
    setColor(CYAN);
    cout << "\n==================================================\n";
    cout << "                  SEARCH RESULTS\n";
    cout << "==================================================\n";
    setColor(WHITE);
    if (found) {
        cout << "\n " << left << setw(6) << "ID" << left << setw(25) << "Title" << left << setw(21) << "Author" << left << setw(15) << "Category" << left << setw(6) << "Year" << left << setw(5) << "Qty" << "Status\n";
        cout << "===================================================================================\n";
        string dispTitle = foundBook->title;
        if (dispTitle.length() > 22) dispTitle = dispTitle.substr(0, 19) + "...";
        string dispAuthor = foundBook->author;
        if (dispAuthor.length() > 20) dispAuthor = dispAuthor.substr(0, 17) + "...";
        cout << " " << left << setw(6) << foundBook->bookID
             << left << setw(25) << dispTitle
             << left << setw(21) << dispAuthor
             << left << setw(15) << foundBook->category
             << left << setw(6) << foundBook->year
             << left << setw(5) << foundBook->quantity
             << (foundBook->isAvailable ? "Avail" : "Borrow") << "\n";
    } else {
        setColor(RED);
        cout << "\n      Book with ID " << id << " not found!\n";
        setColor(WHITE);
    }
    cout << "\n==================================================\n";
    setColor(CYAN);
    cout << "1. Back to Search Menu\n";
    cout << "2. Back to Main Menu\n";
    setColor(WHITE);
    cout << "==================================================\n";
    cout << "Choice: ";
    int choice = 0;
    cin >> choice;
    clearInput();
    if (cin.fail()) {
        choice = 1;
    }
    if (choice == 2) {
        goToAdminMenu = true;
    }
    return;
}
void searchByTitle(){
    system("cls");
    setColor(CYAN);
    cout << "\n==================================================\n";
    cout << "                 SEARCH BY TITLE\n";
    cout << "==================================================\n";
    setColor(WHITE);
    cout << "\nAvailable Titles:\n";
    cout << "--------------------------------------------------\n";
    {
        Book* listCurrent = bookHead;
        while (listCurrent != NULL) {
            cout << " - " << listCurrent->title << "\n";
            listCurrent = listCurrent->next;
        }
    }
    cout << "--------------------------------------------------\n";
    string title;
    cout << "\nEnter Title: ";
    getline(cin, title);
    
    if (title.empty()) {
        setColor(RED);
        cout << "\nPlease enter a valid title to search!\n";
        setColor(WHITE);
        cout << "\n==================================================\n";
        setColor(CYAN);
        cout << "1. Back to Search Menu\n";
        cout << "2. Back to Main Menu\n";
        setColor(WHITE);
        cout << "==================================================\n";
        cout << "Choice: ";
        int choice = 0;
        cin >> choice;
        cin.ignore();
        if (cin.fail()) {
            choice = 1;
        }
        if (choice == 1) {
            searchBooks();
            return;
        } else if (choice == 2) {
            goToAdminMenu = true;
            return;
        }
        return;
    }
    Book* current = bookHead;
    bool found = false;
    setColor(CYAN);
    cout << "\n==================================================\n";
    cout << "                  SEARCH RESULTS\n";
    cout << "==================================================\n";
    setColor(WHITE);
    cout << "\n " << left << setw(6) << "ID" << left << setw(25) << "Title" << left << setw(21) << "Author" << left << setw(15) << "Category" << left << setw(6) << "Year" << left << setw(5) << "Qty" << "Status\n";
    cout << "===================================================================================\n";
    while (current != NULL) {
        string bookTitle = current->title;
        string searchTitle = title;
        for(int i=0;i<bookTitle.length();i++)
            bookTitle[i]=tolower(bookTitle[i]);
        for(int i=0;i<searchTitle.length();i++)
            searchTitle[i]=tolower(searchTitle[i]);
        if(bookTitle.find(searchTitle) != string::npos)
        {
            string dispTitle = current->title;
            if (dispTitle.length() > 22) dispTitle = dispTitle.substr(0, 19) + "...";
            string dispAuthor = current->author;
            if (dispAuthor.length() > 20) dispAuthor = dispAuthor.substr(0, 17) + "...";
            cout << " " << left << setw(6) << current->bookID
                 << left << setw(25) << dispTitle
                 << left << setw(21) << dispAuthor
                 << left << setw(15) << current->category
                 << left << setw(6) << current->year
                 << left << setw(5) << current->quantity
                 << (current->isAvailable ? "Avail" : "Borrow") << "\n";
            found = true;
        }
        current = current->next;
    }
    if (!found) {
         setColor(RED);
        cout << "\n==================================================\n";
        cout << "      No books found with title: " << title << "\n";
        cout << "==================================================\n";
        setColor(WHITE);
    }
    cout << "\n==================================================\n";
    setColor(CYAN);
    cout << "1. Back to Search Menu\n";
    cout << "2. Back to Main Menu\n";
    setColor(WHITE);
    cout << "==================================================\n";
    cout << "Choice: ";
    int choice = 0;
    cin >> choice;
    cin.ignore();
    if (cin.fail()) {
        choice = 1;
    }
    if (choice == 1) {
        searchBooks();
        return;
    } else if (choice == 2) {
        goToAdminMenu = true;
        return;
    }
    return;
}
void searchByAuthor(){
    system("cls");
    setColor(CYAN);
    cout << "\n==================================================\n";
    cout << "                 SEARCH BY AUTHOR\n";
    cout << "==================================================\n";
    setColor(WHITE);
    cout << "\nAvailable Authors:\n";
    cout << "--------------------------------------------------\n";
    {
        string seenAuthors[MAX_BOOKS];
        int seenCount = 0;
        Book* listCurrent = bookHead;
        while (listCurrent != NULL) {
            bool already = false;
            for (int i = 0; i < seenCount; i++) {
                if (seenAuthors[i] == listCurrent->author) { already = true; break; }
            }
            if (!already && seenCount < MAX_BOOKS) {
                seenAuthors[seenCount++] = listCurrent->author;
                cout << " - " << listCurrent->author << "\n";
            }
            listCurrent = listCurrent->next;
        }
    }
    cout << "--------------------------------------------------\n";
    string author;
    cout << "\nEnter Author: ";
    getline(cin, author);
    
    if (author.empty()) {
        setColor(RED);
        cout << "\nPlease enter a valid author name to search!\n";
        setColor(WHITE);
        cout << "\n==================================================\n";
        setColor(CYAN);
        cout << "1. Back to Search Menu\n";
        cout << "2. Back to Main Menu\n";
        setColor(WHITE);
        cout << "==================================================\n";
        cout << "Choice: ";
        int choice = 0;
        cin >> choice;
        cin.ignore();
        if (cin.fail()) {
            choice = 1;
        }
        if (choice == 1) {
            searchBooks();
            return;
        } else if (choice == 2) {
            goToAdminMenu = true;
            return;
        }
        return;
    }
    Book* current = bookHead;
    bool found = false;
    setColor(CYAN);
    cout << "\n==================================================\n";
    cout << "                  SEARCH RESULTS\n";
    cout << "==================================================\n";
    setColor(WHITE);
    cout << "\n " << left << setw(6) << "ID" << left << setw(25) << "Title" << left << setw(21) << "Author" << left << setw(15) << "Category" << left << setw(6) << "Year" << left << setw(5) << "Qty" << "Status\n";
    cout << "===================================================================================\n";
    while (current != NULL) {
        string bookAuthor = current->author;
        string searchAuthor = author;
        for(int i=0;i<bookAuthor.length();i++)
            bookAuthor[i]=tolower(bookAuthor[i]);
        for(int i=0;i<searchAuthor.length();i++)
            searchAuthor[i]=tolower(searchAuthor[i]);
        if(bookAuthor.find(searchAuthor) != string::npos)
        {
            string dispTitle = current->title;
            if (dispTitle.length() > 22) dispTitle = dispTitle.substr(0, 19) + "...";
            string dispAuthor = current->author;
            if (dispAuthor.length() > 20) dispAuthor = dispAuthor.substr(0, 17) + "...";
            cout << " " << left << setw(6) << current->bookID
                 << left << setw(25) << dispTitle
                 << left << setw(21) << dispAuthor
                 << left << setw(15) << current->category
                 << left << setw(6) << current->year
                 << left << setw(5) << current->quantity
                 << (current->isAvailable ? "Avail" : "Borrow") << "\n";
            found = true;
        }
        current = current->next;
    }
    if (!found) {
        setColor(RED);
        cout << "\n==================================================\n";
        cout << "      No books found by author: " << author << "\n";
        cout << "==================================================\n";
        setColor(WHITE);
    }
    cout << "\n==================================================\n";
    setColor(CYAN);
    cout << "1. Back to Search Menu\n";
    cout << "2. Back to Main Menu\n";
    setColor(WHITE);
    cout << "==================================================\n";
    cout << "Choice: ";
    int choice = 0;
    cin >> choice;
    cin.ignore();
    if (cin.fail()) {
        choice = 1;
    }
    if (choice == 1) {
        searchBooks();
        return;
    } else if (choice == 2) {
        goToAdminMenu = true;
        return;
    }
    return;
}
void searchByCategory(){
    system("cls");
    setColor(CYAN);
    cout << "\n==================================================\n";
    cout << "                SEARCH BY CATEGORY\n";
    cout << "==================================================\n";
    setColor(WHITE);
    cout << "\nAvailable Categories:\n";
    cout << "--------------------------------------------------\n";
    {
        string seenCategories[MAX_BOOKS];
        int seenCount = 0;
        Book* listCurrent = bookHead;
        while (listCurrent != NULL) {
            bool already = false;
            for (int i = 0; i < seenCount; i++) {
                if (seenCategories[i] == listCurrent->category) { already = true; break; }
            }
            if (!already && seenCount < MAX_BOOKS) {
                seenCategories[seenCount++] = listCurrent->category;
                cout << " - " << listCurrent->category << "\n";
            }
            listCurrent = listCurrent->next;
        }
    }
    cout << "--------------------------------------------------\n";
    string category;
    cout << "\nEnter Category: ";
    getline(cin, category);
    if (category.empty()) {
        setColor(RED);
        cout << "\nPlease enter a valid category to search!\n";
        setColor(WHITE);
        cout << "\n==================================================\n";
        setColor(CYAN);
        cout << "1. Back to Search Menu\n";
        cout << "2. Back to Main Menu\n";
        setColor(WHITE);
        cout << "==================================================\n";
        cout << "Choice: ";
        int choice = 0;
        cin >> choice;
        cin.ignore();
        if (cin.fail()) {
            choice = 1;
        }
        if (choice == 1) {
            searchBooks();
            return;
        } else if (choice == 2) {
            goToAdminMenu = true;
            return;
        }
        return;
    }
    Book* current = bookHead;
    bool found = false;
    setColor(CYAN);
    cout << "\n==================================================\n";
    cout << "                  SEARCH RESULTS\n";
    cout << "==================================================\n";
    setColor(WHITE);
    cout << "\n " << left << setw(6) << "ID" << left << setw(25) << "Title" << left << setw(21) << "Author" << left << setw(15) << "Category" << left << setw(6) << "Year" << left << setw(5) << "Qty" << "Status\n";
    cout << "===================================================================================\n";
    while (current != NULL) {
        string bookCategory = current->category;
        string searchCategory = category;
        for(int i=0;i<bookCategory.length();i++)
            bookCategory[i]=tolower(bookCategory[i]);
        for(int i=0;i<searchCategory.length();i++)
            searchCategory[i]=tolower(searchCategory[i]);
        if(bookCategory.find(searchCategory) != string::npos)
        {
            string dispTitle = current->title;
            if (dispTitle.length() > 22) dispTitle = dispTitle.substr(0, 19) + "...";
            string dispAuthor = current->author;
            if (dispAuthor.length() > 20) dispAuthor = dispAuthor.substr(0, 17) + "...";
            cout << " " << left << setw(6) << current->bookID
                 << left << setw(25) << dispTitle
                 << left << setw(21) << dispAuthor
                 << left << setw(15) << current->category
                 << left << setw(6) << current->year
                 << left << setw(5) << current->quantity
                 << (current->isAvailable ? "Avail" : "Borrow") << "\n";
            found = true;
        }
        current = current->next;
    }
    if (!found) {
        setColor(RED);
        cout << "\n==================================================\n";
        cout << "      No books found in category: " << category << "\n";
        cout << "==================================================\n";
        setColor(WHITE);
    }
    cout << "\n==================================================\n";
    setColor(CYAN);
    cout << "1. Back to Search Menu\n";
    cout << "2. Back to Main Menu\n";
    setColor(WHITE);
    cout << "==================================================\n";
    cout << "Choice: ";
    int choice = 0;
    cin >> choice;
    cin.ignore();
    if (cin.fail()) {
        choice = 1;
    }
    if (choice == 1) {
        searchBooks();
        return;
    } else if (choice == 2) {
        goToAdminMenu = true;
        return;
    }
    return;
}
void searchByYear(){
    system("cls");
    setColor(CYAN);
    cout << "\n==================================================\n";
    cout << "                 SEARCH BY YEAR\n";
    cout << "==================================================\n";
    setColor(WHITE);
    Book* arr[MAX_BOOKS];
    int n = 0;
    Book* current = bookHead;
    while (current != NULL && n < MAX_BOOKS) {
        arr[n++] = current;
        current = current->next;
    }
    int minYear = (n > 0) ? arr[0]->year : 0;
    int maxYear = (n > 0) ? arr[0]->year : 0;
    for (int i = 1; i < n; i++) {
        if (arr[i]->year < minYear) minYear = arr[i]->year;
        if (arr[i]->year > maxYear) maxYear = arr[i]->year;
    }
    string yearStr;
    cout << "\nSearch by Year: (" << minYear << "-" << maxYear << "): ";
    getline(cin, yearStr);
    while (!yearStr.empty() && (yearStr.front() == ' ' || yearStr.front() == '\t')) yearStr.erase(yearStr.begin());
    while (!yearStr.empty() && (yearStr.back() == ' ' || yearStr.back() == '\t' || yearStr.back() == '\r')) yearStr.pop_back();
    bool validYear = !yearStr.empty();
    for (int i = 0; i < yearStr.length(); i++) {
        if (!isdigit((unsigned char)yearStr[i])) { validYear = false; break; }
    }
    setColor(CYAN);
    cout << "\n==================================================\n";
    cout << "                  SEARCH RESULTS\n";
    cout << "==================================================\n";
    setColor(WHITE);
    if (!validYear) {
        setColor(RED);
        cout << "\n      Please enter a valid year!\n";
        setColor(WHITE);
    } else {
        int year = atoi(yearStr.c_str());
        bool found = false;
        cout << "\n " << left << setw(6) << "ID" << left << setw(25) << "Title" << left << setw(21) << "Author" << left << setw(15) << "Category" << left << setw(6) << "Year" << left << setw(5) << "Qty" << "Status\n";
        cout << "===================================================================================\n";
        for (int i = 0; i < n; i++) {
            if (arr[i]->year == year) {
                string dispTitle = arr[i]->title;
                if (dispTitle.length() > 22) dispTitle = dispTitle.substr(0, 19) + "...";
                string dispAuthor = arr[i]->author;
                if (dispAuthor.length() > 20) dispAuthor = dispAuthor.substr(0, 17) + "...";
                cout << " " << left << setw(6) << arr[i]->bookID
                     << left << setw(25) << dispTitle
                     << left << setw(21) << dispAuthor
                     << left << setw(15) << arr[i]->category
                     << left << setw(6) << arr[i]->year
                     << left << setw(5) << arr[i]->quantity
                     << (arr[i]->isAvailable ? "Avail" : "Borrow") << "\n";
                found = true;
            }
        }
        if (!found) {
            setColor(RED);
            cout << "\n      No books found for year: " << year << "\n";
            setColor(WHITE);
        }
    }
    cout << "\n==================================================\n";
    setColor(CYAN);
    cout << "1. Back to Search Menu\n";
    cout << "2. Back to Main Menu\n";
    setColor(WHITE);
    cout << "==================================================\n";
    cout << "Choice: ";
    int choice = 0;
    cin >> choice;
    clearInput();
    if (cin.fail()) {
        choice = 1;
    }
    if (choice == 2) {
        goToAdminMenu = true;
    }
    return;
}
void sortBookAdmin(){
    sortRecords();
}
void sortRecords(){
    system("cls");
    setColor(CYAN);
    cout << "\n==================================================\n";
    cout << "                   SORT RECORDS\n";
    cout << "==================================================\n";
    setColor(WHITE);
    if (bookHead == NULL) {
        setColor(RED);
        cout << "\nNo books available to sort!\n";
        setColor(WHITE);
        system("pause");
        return;
    }
    Book* arr[MAX_BOOKS];
    int n = 0;
    Book* current = bookHead;
    while (current != NULL && n < MAX_BOOKS) {
        arr[n++] = current;
        current = current->next;
    }
    cout << "\n1. Sort by Book ID (Bubble Sort)\n";
    cout << "2. Sort by Title (Bubble Sort)\n";
    cout << "3. Sort by Author (Bubble Sort)\n";
    cout << "4. Sort by Year (Bubble Sort)\n";
    cout << "5. Sort by Category (Bubble Sort)\n";
    cout << "6. Back\n";
    cout << "\nChoice: ";
    int choice;
    cin >> choice;
    if (cin.fail()) {
        clearInput();
        setColor(RED);
        cout << "\nInvalid Choice!\n";
        setColor(WHITE);
        system("pause");
        return;
    }
    clearInput();
    if (choice == 6) {
        return;
    }
    if (choice < 1 || choice > 5) {
        setColor(RED);
        cout << "\nInvalid Choice!\n";
        setColor(WHITE);
        system("pause");
        return;
    }
    string fieldName;
    switch(choice) {
        case 1: fieldName = "Book ID"; break;
        case 2: fieldName = "Title"; break;
        case 3: fieldName = "Author"; break;
        case 4: fieldName = "Year"; break;
        case 5: fieldName = "Category"; break;
    }
    setColor(CYAN);
    cout << "\n==================================================\n";
    cout << "              SORT ORDER - " << fieldName << "\n";
    cout << "==================================================\n";
    setColor(WHITE);
    cout << "\n1. Ascending\n";
    cout << "2. Descending\n";
    cout << "\nChoice: ";
    int orderChoice;
    cin >> orderChoice;
    if (cin.fail()) {
        clearInput();
        setColor(RED);
        cout << "\nInvalid Choice!\n";
        setColor(WHITE);
        system("pause");
        return;
    }
    clearInput();
    if (orderChoice != 1 && orderChoice != 2) {
        setColor(RED);
        cout << "\nInvalid Choice!\n";
        setColor(WHITE);
        system("pause");
        return;
    }
    bool ascending = (orderChoice == 1);
    switch(choice) {
        case 1:
            cout << "\nSorting by ID using Bubble Sort (" << (ascending ? "Ascending" : "Descending") << ")...\n";
            bubbleSortByID(arr, n, ascending);
            break;
        case 2:
            cout << "\nSorting by Title using Bubble Sort (" << (ascending ? "Ascending" : "Descending") << ")...\n";
            bubbleSortByTitle(arr, n, ascending);
            break;
        case 3:
            cout << "\nSorting by Author using Bubble Sort (" << (ascending ? "Ascending" : "Descending") << ")...\n";
            bubbleSortByAuthor(arr, n, ascending);
            break;
        case 4:
            cout << "\nSorting by Year using Bubble Sort (" << (ascending ? "Ascending" : "Descending") << ")...\n";
            bubbleSortByYear(arr, n, ascending);
            break;
        case 5:
            cout << "\nSorting by Category using Bubble Sort (" << (ascending ? "Ascending" : "Descending") << ")...\n";
            bubbleSortByCategory(arr, n, ascending);
            break;
    }
    setColor(GREEN);
    cout << "\nBooks sorted successfully!\n";
    setColor(WHITE);
	setColor(CYAN);
	cout << "\n==================================================\n";
	cout << "                 SORTED BOOK LIST\n";
	cout << "==================================================\n";
	setColor(WHITE);
	cout << "\n " << left << setw(6) << "ID" << left << setw(25) << "Title" << left << setw(21) << "Author" << left << setw(15) << "Category" << left << setw(6) << "Year" << left << setw(5) << "Qty" << "Status\n";
	cout << "===================================================================================\n";
	for(int i=0;i<n;i++)
	{
	    string title = arr[i]->title;
	    if(title.length() > 22)
	        title = title.substr(0,19) + "...";
	    string author = arr[i]->author;
	    if(author.length() > 20)
	        author = author.substr(0,17) + "...";
	    cout << " " << left << setw(6) << arr[i]->bookID
	         << left << setw(25) << title
	         << left << setw(21) << author
	         << left << setw(15) << arr[i]->category
	         << left << setw(6) << arr[i]->year
	         << left << setw(5) << arr[i]->quantity
	         << (arr[i]->isAvailable ? "Avail" : "Borrow")
	         << "\n";
	}
	system("pause");
	}
bool bookIDLessThan(const string& a, const string& b){ 
    size_t ai = 0, bi = 0;
    while (ai < a.size() && !isdigit((unsigned char)a[ai])) ai++;
    while (bi < b.size() && !isdigit((unsigned char)b[bi])) bi++;
    string aPrefix = a.substr(0, ai);
    string bPrefix = b.substr(0, bi);
    if (aPrefix != bPrefix)
        return aPrefix < bPrefix; 
    string aNum = a.substr(ai);
    string bNum = b.substr(bi);
    if (!aNum.empty() && !bNum.empty()) {
        bool aAllDigits = true, bAllDigits = true;
        for (char c : aNum) if (!isdigit((unsigned char)c)) aAllDigits = false;
        for (char c : bNum) if (!isdigit((unsigned char)c)) bAllDigits = false;
        if (aAllDigits && bAllDigits) {
            if (aNum.length() != bNum.length())
                return aNum.length() < bNum.length(); 
            return aNum < bNum; 
        }
    }
    return a < b; 
}
void bubbleSortByID(Book* arr[], int n, bool ascending)
{
    Book* save;
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n - 1; j++)
        {
            bool swapNeeded = ascending ? bookIDLessThan(arr[j + 1]->bookID, arr[j]->bookID)
                                         : bookIDLessThan(arr[j]->bookID, arr[j + 1]->bookID);
            if(swapNeeded)
            {
                save = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = save;
            }
        }
    }
}
string toLowerStr(const string& s)
{
    string result = s;
    for (size_t i = 0; i < result.length(); i++)
        result[i] = tolower((unsigned char)result[i]);
    return result;
}
void bubbleSortByTitle(Book* arr[], int n, bool ascending)
{
    Book* save;
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n - 1; j++)
        {
            string a = toLowerStr(arr[j]->title);
            string b = toLowerStr(arr[j + 1]->title);
            bool swapNeeded = ascending ? (a > b) : (a < b);
            if(swapNeeded)
            {
                save = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = save;
            }
        }
    }
}
void bubbleSortByAuthor(Book* arr[], int n, bool ascending)
{
    Book* save;
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n - 1; j++)
        {
            string a = toLowerStr(arr[j]->author);
            string b = toLowerStr(arr[j + 1]->author);
            bool swapNeeded = ascending ? (a > b) : (a < b);
            if(swapNeeded)
            {
                save = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = save;
            }
        }
    }
}
void bubbleSortByYear(Book* arr[], int n, bool ascending)
{
    Book* save;
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n - 1; j++)
        {
            bool swapNeeded = ascending ? (arr[j]->year > arr[j + 1]->year)
                                         : (arr[j]->year < arr[j + 1]->year);
            if(swapNeeded)
            {
                save = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = save;
            }
        }
    }
}
void bubbleSortByCategory(Book* arr[], int n, bool ascending)
{
    Book* save;
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n - 1; j++)
        {
            string a = toLowerStr(arr[j]->category);
            string b = toLowerStr(arr[j + 1]->category);
            bool swapNeeded = ascending ? (a > b) : (a < b);
            if(swapNeeded)
            {
                save = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = save;
            }
        }
    }
}
void deleteBook(){
    system("cls");
    setColor(CYAN);
    cout << "\n==================================================\n";
    cout << "                   DELETE BOOK\n";
    cout << "==================================================\n";
    setColor(WHITE);
    	if (bookHead == NULL)
		{
        	setColor(RED);
        	cout << "\nNo books available to delete!\n";
        	setColor(WHITE);
        	system("pause");
        	return;
   		}
    displayAllBooks();
    string id;
    cout << "\nEnter Book ID to delete: ";
    getline(cin, id);
    	Book* current = bookHead;
    	Book* foundBook = NULL;
    while (current != NULL){
        if (current->bookID == id){
            foundBook = current;
            break;
        }
        current = current->next;
    }
    if (foundBook == NULL){
        setColor(RED);
        cout << "\nBook with ID " << id << " not found!\n";
        setColor(WHITE);
        system("pause");
        return;
    }
    setColor(YELLOW);
    cout << "\nBOOK FOUND\n";
    setColor(WHITE);
    displayBook(foundBook);
    cout << "\nAre you sure you want to delete this book? (Y/N): ";
    char confirm;
    cin >> confirm;
    cin.ignore();
    if (confirm == 'Y' || confirm == 'y'){
        deleteBookByID(id);
    } else {
        setColor(YELLOW);
        cout << "\nDeletion cancelled.\n";
        setColor(WHITE);
    }
    system("pause");
}
void deleteBookByID(string id)
{
    if (bookHead == NULL){
        setColor(RED);
        cout << "\nNo books available!\n";
        setColor(WHITE);
        return;
    }
    Book* current = bookHead;
    bool found = false;
    while (current != NULL){
        if (current->bookID == id){
            found = true;
            break;
        }
        current = current->next;
    }
    if (!found){
        setColor(RED);
        cout << "\nBook with ID " << id << " not found!\n";
        setColor(WHITE);
        return;
    }
    BorrowRecord* br = borrowHead;
    while (br != NULL){
        if (br->bookID == id && br->status == "Not Returned"){
            setColor(RED);
            cout << "\nCannot delete: this book has unreturned copies on loan!\n";
            setColor(WHITE);
            return;
        }
        br = br->next;
    }
    Book* prev = NULL;
    current = bookHead;
    while (current != NULL && current->bookID != id){
        prev = current;
        current = current->next;
    }
    if (current == NULL) return;
    if (prev == NULL){
        bookHead = current->next;
    } else{
        prev->next = current->next;
    }
    delete current;
    bookCount--;
    saveBooksToFile();
    addTransaction("DELETE_BOOK: " + id);
    setColor(GREEN);
    cout << "\nBook deleted successfully!\n";
    setColor(WHITE);
}
void generateReport(){
    system("cls");
    if (bookHead == NULL){
        setColor(RED);
        cout << "\nNo books available!\n";
        setColor(WHITE);
        return;
    }
    Book* arr[MAX_BOOKS];
    int n = 0;
    Book* current = bookHead;
    while (current != NULL && n < MAX_BOOKS){
        arr[n++] = current;
        current = current->next;
    }
    int totalBooks = n;
    int totalQuantity = 0;
    int availableCount = 0;
    int borrowedCount = 0;
    int oldestYear = 9999, newestYear = 0;
    struct CategoryCount{
        string name;
        int count;
    };
    CategoryCount categories[20];
    int catCount = 0;
    for (int i = 0; i < n; i++){
        totalQuantity += arr[i]->quantity;
        if (arr[i]->isAvailable) availableCount++;
        else borrowedCount++;
        if (arr[i]->year < oldestYear) oldestYear = arr[i]->year;
        if (arr[i]->year > newestYear) newestYear = arr[i]->year;
        bool found = false;
        for (int j = 0; j < catCount; j++){
            if (categories[j].name == arr[i]->category){
                categories[j].count++;
                found = true;
                break;
            }
        }
        if (!found){
            categories[catCount].name = arr[i]->category;
            categories[catCount].count = 1;
            catCount++;
        }
    }
    for (int i = 0; i < catCount - 1; i++) {
        for (int j = i + 1; j < catCount; j++) {
            if (categories[i].name > categories[j].name) {
                CategoryCount temp = categories[i];
                categories[i] = categories[j];
                categories[j] = temp;
            }
        }
    }
    setColor(YELLOW);
    cout << "\n==================================================\n";
    cout << "              LIBRARY SUMMARY REPORT\n";
    cout << "==================================================\n";
    setColor(WHITE);
    cout << "Report Generated: " << getCurrentTimestamp();
    setColor(CYAN);
    cout << "==================================================\n";
    setColor(WHITE);
    cout << "\n";
    setColor(CYAN);
    cout << "\n=== General Statistics ===\n";
    setColor(WHITE);
    cout << "Total Books in System  : " << totalBooks << "\n";
    cout << "Total Copies Available : " << totalQuantity << "\n";
    cout << "Books Available        : " << availableCount << "\n";
    cout << "Books Borrowed         : " << borrowedCount << "\n";
    cout << "Oldest Book Year       : " << oldestYear << "\n";
    cout << "Newest Book Year       : " << newestYear << "\n";
    cout << "\n";
    setColor(CYAN);
    cout << "\n=== Category Distribution ===\n";
    setColor(CYAN);
    cout << left << setw(20) << "Category" << "Count\n";
    cout << "------------------------------\n";
    setColor(WHITE);
    for (int i = 0; i < catCount; i++){
    	if (i % 2 == 0) {
            setColor(GREEN);
        } else {
            setColor(YELLOW);
        }
        cout << " " << categories[i].name << ": " << categories[i].count << " books\n";
    }
    setColor(WHITE);
    cout << "\n";
    setColor(CYAN);
    cout << "\n=== Complete Book List ===\n";
    setColor(WHITE);
    setColor(YELLOW);
    cout << left << setw(8) << "ID"
         << left << setw(40) << "Title"
         << left << setw(22) << "Author"
         << left << setw(14) << "Category"
         << left << setw(8) << "Year"
         << left << setw(6) << "Qty"
         << "Status\n";
    setColor(CYAN);
    cout << "------------------------------------------------------------------------------------------------------------------------\n";
    setColor(WHITE);
    for (int i = 0; i < n; i++){
        string title = arr[i]->title;
        if (title.length() > 38) {
            title = title.substr(0, 35) + "...";
        }
        string author = arr[i]->author;
        if (author.length() > 20) {
            author = author.substr(0, 17) + "...";
        }
        if (i % 2 == 0) {
            setColor(WHITE);
        } else {
            setColor(CYAN);
        }
        cout << left << setw(8) << arr[i]->bookID
             << left << setw(40) << title
             << left << setw(22) << author
             << left << setw(14) << arr[i]->category
             << left << setw(8) << arr[i]->year
             << left << setw(6) << arr[i]->quantity
             << (arr[i]->isAvailable ? "Available" : "Borrowed") << "\n";
    }
    setColor(WHITE);
    setColor(CYAN);
    cout << "==================================================\n";
    setColor(WHITE);
    saveReportToFile();
}
void saveReportToFile(){
    ofstream file("summary_report.txt");
    if (!file.is_open()){
        setColor(RED);
        cout << "\nError: Could not create report file!\n";
        setColor(WHITE);
        return;
    }
    Book* arr[MAX_BOOKS];
    int n = 0;
    Book* current = bookHead;
    while (current != NULL && n < MAX_BOOKS){
        arr[n++] = current;
        current = current->next;
    }
    int totalBooks = n;
    int totalQuantity = 0;
    int availableCount = 0;
    int borrowedCount = 0;
    int oldestYear = 9999, newestYear = 0;
    struct CategoryCount{
        string name;
        int count;
    };
    CategoryCount categories[20];
    int catCount = 0;
    for (int i = 0; i < n; i++){
        totalQuantity += arr[i]->quantity;
        if (arr[i]->isAvailable) availableCount++;
        else borrowedCount++;
        if (arr[i]->year < oldestYear) oldestYear = arr[i]->year;
        if (arr[i]->year > newestYear) newestYear = arr[i]->year;
        bool found = false;
        for (int j = 0; j < catCount; j++){
            if (categories[j].name == arr[i]->category){
                categories[j].count++;
                found = true;
                break;
            }
        }
        if (!found) {
            categories[catCount].name = arr[i]->category;
            categories[catCount].count = 1;
            catCount++;
        }
    }
     for (int i = 0; i < catCount - 1; i++) {
        for (int j = i + 1; j < catCount; j++) {
            if (categories[i].name > categories[j].name) {
                CategoryCount temp = categories[i];
                categories[i] = categories[j];
                categories[j] = temp;
            }
        }
    }
    file << "==================================================\n";
    file << "          VISTA SMART LIBRARY SYSTEM\n";
    file << "           SUMMARY REPORT\n";
    file << "==================================================\n";
    file << "Report Generated: " << getCurrentTimestamp() << "\n\n";
    file << "=== GENERAL STATISTICS ===\n";
    file << "Total Books in System  : " << totalBooks << "\n";
    file << "Total Copies Available : " << totalQuantity << "\n";
    file << "Books Available        : " << availableCount << "\n";
    file << "Books Borrowed         : " << borrowedCount << "\n";
    file << "Oldest Book Year       : " << oldestYear << "\n";
    file << "Newest Book Year       : " << newestYear << "\n\n";
    file << "=== CATEGORY DISTRIBUTION ===\n";
    file << left << setw(25) << "Category" << "Count\n";
    file << "------------------------------------------\n";
    for (int i = 0; i < catCount; i++){
        file << "  " << categories[i].name << ": " << categories[i].count << " books\n";
    }
    file << "\n=== COMPLETE BOOK LIST ===\n";
    file << left << setw(8) << "ID"
         << left << setw(40) << "Title"
         << left << setw(22) << "Author"
         << left << setw(14) << "Category"
         << left << setw(8) << "Year"
         << left << setw(6) << "Qty"
         << "Status\n";
    file << "------------------------------------------------------------------------------------------------------------\n";
    for (int i = 0; i < n; i++) {
        string title = arr[i]->title;
        if (title.length() > 38) {
            title = title.substr(0, 35) + "...";
        }
        string author = arr[i]->author;
        if (author.length() > 20){
            author = author.substr(0, 17) + "...";
        }
        file << left << setw(8) << arr[i]->bookID
             << left << setw(40) << title
             << left << setw(22) << author
             << left << setw(14) << arr[i]->category
             << left << setw(8) << arr[i]->year
             << left << setw(6) << arr[i]->quantity
             << (arr[i]->isAvailable ? "Available" : "Borrowed") << "\n";
    }
    file << "\n==================================================\n";
    file << "End of Report\n";
    file.close();
    setColor(GREEN);
    cout << "\nReport saved to: summary_report.txt\n";
    setColor(WHITE);
}
void viewSavedReport(){
    system("cls");
    setColor(CYAN);
    cout << "\n==================================================\n";
    cout << "                VIEW SAVED REPORT\n";
    cout << "==================================================\n";
    setColor(WHITE);
    ifstream file("summary_report.txt");
    if (!file.is_open()){
        setColor(RED);
        cout << "\nNo report found! Please generate a report first.\n";
        setColor(WHITE);
        system("pause");
        return;
    }
    string line;
    while (getline(file, line)){
        cout << line << "\n";
    }
    file.close();
    system("pause");
}
void generateSummaryReport(){
     generateReport();
}
void editBookAdmin(){
    editBook();
}
void displayBookAdmin(){
    displayAllBooks();
}
void deleteBookAdmin(){
    deleteBook();
}
void summaryReportAdmin() {
    system("cls");
    setColor(CYAN);
    cout << "\n==================================================\n";
    cout << "                  SUMMARY REPORT\n";
    cout << "==================================================\n";
    setColor(WHITE);
    if (bookHead == NULL) {
        setColor(RED);
        cout << "\nNo books available!\n";
        setColor(WHITE);
        system("pause");
        return;
    }
    cout << "\n1. Generate New Report\n";
    cout << "2. View Saved Report\n";
    cout << "3. Back\n";
    cout << "\nChoice: ";
    int choice;
    cin >> choice;
    if (cin.fail()) {
        clearInput();
        setColor(RED);
        cout << "\nInvalid Choice!\n";
        setColor(WHITE);
        system("pause");
        return;
    }
    cin.ignore();
    switch(choice) {
        case 1: generateReport(); break;
        case 2: viewSavedReport(); break;
        case 3: return;
        default:
            setColor(RED);
            cout << "\nInvalid Choice!\n";
            setColor(WHITE);
            system("pause");
    }
}
void manageUsers(){
    enhancedManageUsers();
}
void loadBooksFromFile(){
    ifstream file("books.txt");
    if (!file.is_open()) {
        cout << "books.txt not found! Please make sure the file exists.\n";
        return;
    }
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        string data[6];
        int start = 0, index = 0;
        for (size_t i = 0; i <= line.length(); i++) {
            if (i == line.length() || line[i] == '|') {
                if (index < 6) {
                    data[index] = line.substr(start, i - start);
                }
                start = i + 1;
                index++;
            }
        }
        if (index >= 6) {
            try {
                Book* newBook = new Book();
                newBook->bookID = data[0];
                newBook->title = data[1];
                newBook->author = data[2];
                newBook->category = data[3];
                newBook->year = stoi(data[4]);
                newBook->quantity = stoi(data[5]);
                newBook->isAvailable = (newBook->quantity > 0);
                newBook->next = bookHead;
                bookHead = newBook;
                bookCount++;
            } catch (const exception& e) {
                cout << "[ERROR] Failed to parse line: " << line << endl;
            }
        }
    }
    file.close();
    cout << "[DEBUG] Loaded " << bookCount << " books from file.\n";
}
void saveBooksToFile(){
    ofstream file("books.txt");
    Book* current = bookHead;
    while (current != NULL) {
        file << current->bookID << "|"
             << current->title << "|"
             << current->author << "|"
             << current->category << "|"
             << current->year << "|"
             << current->quantity << "\n";
        current = current->next;
    }
    file.close();
}
void loadBorrowFromFile(){
    ifstream file("borrow_records.txt");
    if (!file.is_open()) {
        return;
    }
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        BorrowRecord* newRecord = new BorrowRecord();
        string data[6];
        int start = 0, index = 0;
        for (size_t i = 0; i <= line.length(); i++) {
            if (i == line.length() || line[i] == '|') {
                if (index < 6) {
                    data[index] = line.substr(start, i - start);
                }
                start = i + 1;
                index++;
            }
        }
        if (index >= 6) {
            newRecord->recordID = data[0];
            newRecord->bookID = data[1];
            newRecord->username = data[2];
            newRecord->borrowDate = data[3];
            newRecord->returnDate = data[4];
            newRecord->status = data[5];
            newRecord->next = borrowHead;
            borrowHead = newRecord;
            borrowCount++;
        } else {
            delete newRecord;
        }
    }
    file.close();
}
void saveBorrowToFile(){
    ofstream file("borrow_records.txt");
    BorrowRecord* current = borrowHead;
    while (current != NULL) {
        file << current->recordID << "|"
             << current->bookID << "|"
             << current->username << "|"
             << current->borrowDate << "|"
             << current->returnDate << "|"
             << current->status << "\n";
        current = current->next;
    }
    file.close();
}
void loadTransactionLog(){
    ifstream file("transaction_log.txt");
    if (!file.is_open()) {
        return;
    }
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        Transaction* newTransaction = new Transaction();
        string data[4];
        int start = 0, index = 0;
        for (size_t i = 0; i <= line.length(); i++) {
            if (i == line.length() || line[i] == '|') {
                if (index < 4) {
                    data[index] = line.substr(start, i - start);
                }
                start = i + 1;
                index++;
            }
        }
        if (index >= 4) {
            newTransaction->transactionID = data[0];
            newTransaction->username = data[1];
            newTransaction->action = data[2];
            newTransaction->timestamp = data[3];
            newTransaction->next = transactionHead;
            transactionHead = newTransaction;
            transactionCount++;
        } else {
            delete newTransaction;
        }
    }
    file.close();
}
void saveTransactionLog(){
    ofstream file("transaction_log.txt");
    Transaction* current = transactionHead;
    while (current != NULL) {
        file << current->transactionID << "|"
             << current->username << "|"
             << current->action << "|"
             << current->timestamp << "\n";
        current = current->next;
    }
    file.close();
}
void addTransaction(string action) {
    Transaction* newTransaction = new Transaction();
    newTransaction->transactionID = "T" + to_string(generateID());
    newTransaction->username = currentUser;
    newTransaction->action = action;
    newTransaction->timestamp = getCurrentTimestamp();
    newTransaction->next = transactionHead;
    transactionHead = newTransaction;
    transactionCount++;
    saveTransactionLog();
}
void manageBorrow(){
    system("cls");
    setColor(CYAN);
    cout << "\n==================================================\n";
    cout << "               BORROW/RETURN BOOKS\n";
    cout << "==================================================\n";
    setColor(WHITE);
    if (currentRole == "admin" || currentRole == "superadmin") {
        cout << "\n1. Borrow Book\n";
        cout << "2. Return Book\n";
        cout << "3. View My Borrow Records\n";
        cout << "4. Search My Borrow Records\n";
        cout << "5. My Borrowing Summary\n";
        cout << "6. All Customers Summary Report\n";
        cout << "7. Logout\n";
    } else {
        cout << "\n1. Borrow Book\n";
        cout << "2. Return Book\n";
        cout << "3. View My Borrow Records\n";
        cout << "4. Search My Borrow Records\n";
        cout << "5. My Borrowing Summary\n";
        cout << "6. Logout\n";
    }
    cout << "\nChoice: ";
    int choice;
    cin >> choice;
    if (cin.fail()) {
        clearInput();
        setColor(RED);
        cout << "\nInvalid Choice!\n";
        setColor(WHITE);
        system("pause");
        return;
    }
    cin.ignore();
    if (currentRole == "admin" || currentRole == "superadmin") {
        switch(choice) {
            case 1: borrowBook(); break;
            case 2: returnBook(); break;
            case 3: viewBorrowRecords(); break;
            case 4: searchBorrowRecords(); break;
            case 5: myBorrowingReport(); break;
            case 6: customerSummaryReport(); break;
            case 7: 
                logoutCustomer(); 
                return;  
            default:
                setColor(RED);
                cout << "\nInvalid Choice!\n";
                setColor(WHITE);
                system("pause");
        }
    } else {
        switch(choice) {
            case 1: borrowBook(); break;
            case 2: returnBook(); break;
            case 3: viewBorrowRecords(); break;
            case 4: searchBorrowRecords(); break;
            case 5: myBorrowingReport(); break;
            case 6: 
                logoutCustomer(); 
                return;  
            default:
                setColor(RED);
                cout << "\nInvalid Choice!\n";
                setColor(WHITE);
                system("pause");
        }
    }
}
void borrowBook(){
    system("cls");
    setColor(CYAN);
    cout << "\n==================================================\n";
    cout << "                   BORROW BOOK\n";
    cout << "==================================================\n";
    setColor(WHITE);
    displayAllBooks();
    string bookID;
    cout << "\nEnter Book ID to Borrow: ";
    getline(cin, bookID);
    Book* book = bookHead;
    while (book != NULL) {
        if (book->bookID == bookID) {
            if (book->quantity > 0) {
                book->quantity--;
                if (book->quantity == 0) {
                    book->isAvailable = false;
                }
                BorrowRecord* newRecord = new BorrowRecord();
                newRecord->recordID = "BR" + to_string(generateID());
                newRecord->bookID = bookID;
                newRecord->username = currentUser;
                newRecord->borrowDate = getCurrentTimestamp();
                newRecord->returnDate = "Not Yet";
                newRecord->status = "Not Returned";
                newRecord->next = borrowHead;
                borrowHead = newRecord;
                borrowCount++;
                saveBooksToFile();
                saveBorrowToFile();
                addTransaction("BORROW_BOOK: " + bookID);
                setColor(GREEN);
                cout << "\n==================================================\n";
                cout << "              BOOK BORROWED SUCCESSFULLY!\n";
                cout << "==================================================\n";
                setColor(YELLOW);
                cout << "\nYOUR RECORD ID: " << newRecord->recordID << "\n";
                setColor(WHITE);
                cout << "\nBook: " << book->title << "\n";
                cout << "Borrow Date: " << newRecord->borrowDate << "\n";
                cout << "Status: Not Returned\n";
                cout << "\nIMPORTANT: Keep this Record ID for returning the book!\n";
                setColor(GREEN);
                cout << "==================================================\n";
                setColor(WHITE);
                system("pause");
                return;
            } else {
                setColor(RED);
                cout << "\nBook is not available!\n";
                setColor(WHITE);
                system("pause");
                return;
            }
        }
        book = book->next;
    }
    setColor(RED);
    cout << "\nBook not found!\n";
    setColor(WHITE);
    system("pause");
}
void returnBook(){
    system("cls");
    setColor(CYAN);
    cout << "\n==================================================\n";
    cout << "                   RETURN BOOK\n";
    cout << "==================================================\n";
    setColor(WHITE);
    cout << "\n1. Return by Book ID\n";
    cout << "2. Return by Record ID\n";
    cout << "3. Back\n";
    cout << "\nChoice: ";
    int choice;
    cin >> choice;
    if (cin.fail()) {
        clearInput();
        setColor(RED);
        cout << "\nInvalid Choice!\n";
        setColor(WHITE);
        system("pause");
        return;
    }
    cin.ignore();
    if (choice == 3) {
        return;  
    }
    if (choice == 2) {
        string recordID;
        cout << "\nEnter Borrow Record ID: ";
        getline(cin, recordID);
        BorrowRecord* record = borrowHead;
        while (record != NULL) {
            if (record->recordID == recordID && record->status == "Not Returned" && record->username == currentUser) {
                Book* book = bookHead;
                while (book != NULL) {
                    if (book->bookID == record->bookID) {
                        book->quantity++;
                        book->isAvailable = true;
                        break;
                    }
                    book = book->next;
                }
                record->status = "Returned";
                record->returnDate = getCurrentTimestamp();
                saveBooksToFile();
                saveBorrowToFile();
                addTransaction("RETURN_BOOK: " + record->bookID);
                setColor(GREEN);
                cout << "\nBook returned successfully!\n";
                setColor(WHITE);
                system("pause");
                return;
            }
            record = record->next;
        }
        setColor(RED);
        cout << "\nRecord not found, not yours, or already returned!\n";
        setColor(WHITE);
        system("pause");
        return;
    }
    if (choice == 1) {
        string bookID;
        cout << "\nEnter Book ID to return: ";
        getline(cin, bookID);
        BorrowRecord* record = borrowHead;
        BorrowRecord* foundRecords[MAX_BOOKS];
        int recordCount = 0;
        while (record != NULL) {
            if (record->bookID == bookID && record->status == "Not Returned" && record->username == currentUser) {
                foundRecords[recordCount++] = record;
            }
            record = record->next;
        }
        if (recordCount == 0) {
            setColor(RED);
            cout << "\nNo active borrow records found for Book ID: " << bookID << "\n";
            setColor(WHITE);
            system("pause");
            return;
        }
        if (recordCount == 1) {
            setColor(YELLOW);
            cout << "\nFound 1 active record for this book.\n";
            setColor(WHITE);
            Book* book = bookHead;
            while (book != NULL) {
                if (book->bookID == foundRecords[0]->bookID) {
                    book->quantity++;
                    book->isAvailable = true;
                    break;
                }
                book = book->next;
            }
            foundRecords[0]->status = "Returned";
            foundRecords[0]->returnDate = getCurrentTimestamp();
            saveBooksToFile();
            saveBorrowToFile();
            addTransaction("RETURN_BOOK: " + foundRecords[0]->bookID);
            setColor(GREEN);
            cout << "\nBook returned successfully!\n";
            setColor(WHITE);
            system("pause");
            return;
        }
        setColor(CYAN);
        cout << "\n==================================================\n";
        cout << "        MULTIPLE ACTIVE RECORDS FOUND\n";
        cout << "==================================================\n";
        setColor(WHITE);
        cout << left << setw(4) << "No."
             << left << setw(15) << "Record ID"
             << left << setw(20) << "Borrow Date"
             << "Status\n";
        cout << "============================================================\n";
        for (int i = 0; i < recordCount; i++) {
            cout << left << setw(4) << (i + 1)
                 << left << setw(15) << foundRecords[i]->recordID
                 << left << setw(20) << foundRecords[i]->borrowDate
                 << foundRecords[i]->status << "\n";
        }
        cout << "\nEnter the number of the record to return (0 to cancel): ";
        int selection;
        cin >> selection;
        if (cin.fail()) {
            clearInput();
            setColor(RED);
            cout << "\nInvalid Choice!\n";
            setColor(WHITE);
            system("pause");
            return;
        }
        cin.ignore();
        if (selection == 0) {
            setColor(YELLOW);
            cout << "\nReturn cancelled.\n";
            setColor(WHITE);
            system("pause");
            return;
        }
        if (selection >= 1 && selection <= recordCount) {
            Book* book = bookHead;
            while (book != NULL) {
                if (book->bookID == foundRecords[selection - 1]->bookID) {
                    book->quantity++;
                    book->isAvailable = true;
                    break;
                }
                book = book->next;
            }
            foundRecords[selection - 1]->status = "Returned";
            foundRecords[selection - 1]->returnDate = getCurrentTimestamp();
            saveBooksToFile();
            saveBorrowToFile();
            addTransaction("RETURN_BOOK: " + foundRecords[selection - 1]->bookID);
            setColor(GREEN);
            cout << "\nBook returned successfully!\n";
            setColor(WHITE);
        } else {
            setColor(RED);
            cout << "\nInvalid selection!\n";
            setColor(WHITE);
        }
        system("pause");
        return;
    }
    setColor(RED);
    cout << "\nInvalid Choice!\n";
    setColor(WHITE);
    system("pause");
}
void viewBorrowRecords(){
    system("cls");
    setColor(CYAN);
    cout << "\n==================================================\n";
    cout << "                  BORROW RECORDS\n";
    cout << "==================================================\n";
    setColor(WHITE);
    if (borrowHead == NULL) {
        setColor(RED);
        cout << "\nNo borrow records available!\n";
        setColor(WHITE);
        system("pause");
        return;
    }
    cout << "\nRecords for User: " << currentUser << "\n\n";
    cout << left << setw(12) << "Record ID"
         << left << setw(10) << "Book ID"
         << left << setw(28) << "Borrow Date"
         << left << setw(28) << "Return Date"
         << "Status\n";
    cout << "==========================================================================================\n";
    BorrowRecord* record = borrowHead;
    int count = 0;
    while (record != NULL) {
        if (record->username == currentUser) {
            string returnDateDisplay = record->returnDate;
            if (returnDateDisplay == "Not Yet") {
                returnDateDisplay = "-";
            }
            cout << left << setw(12) << record->recordID
                 << left << setw(10) << record->bookID
                 << left << setw(28) << record->borrowDate
                 << left << setw(28) << returnDateDisplay
                 << record->status << "\n";
            count++;
        }
        record = record->next;
    }
    setColor(CYAN);
    cout << "\n==================================================\n";
    setColor(WHITE);
    cout << "Total Records: " << count << "\n";
    system("pause");
}
void displayBook(string bookID) {
    Book* current = bookHead;
    while (current != NULL) {
        if (current->bookID == bookID) {
            displayBook(current);
            return;
        }
        current = current->next;
    }
    setColor(RED);
    cout << "\nBook not found!\n";
    setColor(WHITE);
}
bool searchByTitle(string keyword, Book* results[], int& resultCount) {
    resultCount = 0;
    Book* current = bookHead;
    bool found = false;
    while (current != NULL && resultCount < MAX_BOOKS) {
        string bookTitle = current->title;
        string searchTitle = keyword;
        for (int i = 0; i < bookTitle.length(); i++)
            bookTitle[i] = tolower(bookTitle[i]);
        for (int i = 0; i < searchTitle.length(); i++)
            searchTitle[i] = tolower(searchTitle[i]);
        if (bookTitle.find(searchTitle) != string::npos) {
            results[resultCount++] = current;
            found = true;
        }
        current = current->next;
    }
    return found;
}
void generateReport(string filename) {
    ofstream file(filename.c_str());
    if (!file.is_open()) {
        setColor(RED);
        cout << "\nError: Could not create report file!\n";
        setColor(WHITE);
        return;
    }
    Book* arr[MAX_BOOKS];
    int n = 0;
    Book* current = bookHead;
    while (current != NULL && n < MAX_BOOKS) {
        arr[n++] = current;
        current = current->next;
    }
    int totalBooks = n;
    int totalQuantity = 0;
    int availableCount = 0;
    int borrowedCount = 0;
    int oldestYear = 9999, newestYear = 0;
    struct CategoryCount{
        string name;
        int count;
    };
    CategoryCount categories[20];
    int catCount = 0;
    for (int i = 0; i < n; i++){
        totalQuantity += arr[i]->quantity;
        if (arr[i]->isAvailable) availableCount++;
        else borrowedCount++;
        if (arr[i]->year < oldestYear) oldestYear = arr[i]->year;
        if (arr[i]->year > newestYear) newestYear = arr[i]->year;
        bool found = false;
        for (int j = 0; j < catCount; j++){
            if (categories[j].name == arr[i]->category){
                categories[j].count++;
                found = true;
                break;
            }
        }
        if (!found){
            categories[catCount].name = arr[i]->category;
            categories[catCount].count = 1;
            catCount++;
        }
    }
    for (int i = 0; i < catCount - 1; i++) {
        for (int j = i + 1; j < catCount; j++) {
            if (categories[i].name > categories[j].name) {
                CategoryCount temp = categories[i];
                categories[i] = categories[j];
                categories[j] = temp;
            }
        }
    }
    file << "==================================================\n";
    file << "          VISTA SMART LIBRARY SYSTEM\n";
    file << "           SUMMARY REPORT\n";
    file << "==================================================\n";
    file << "Report Generated: " << getCurrentTimestamp() << "\n\n";
    file << "=== GENERAL STATISTICS ===\n";
    file << "Total Books in System  : " << totalBooks << "\n";
    file << "Total Copies Available : " << totalQuantity << "\n";
    file << "Books Available        : " << availableCount << "\n";
    file << "Books Borrowed         : " << borrowedCount << "\n";
    file << "Oldest Book Year       : " << oldestYear << "\n";
    file << "Newest Book Year       : " << newestYear << "\n\n";
    file << "=== CATEGORY DISTRIBUTION ===\n";
    file << left << setw(25) << "Category" << "Count\n";
    file << "------------------------------------------\n";
    for (int i = 0; i < catCount; i++){
        file << "  " << categories[i].name << ": " << categories[i].count << " books\n";
    }
    file << "\n=== COMPLETE BOOK LIST ===\n";
    file << left << setw(8) << "ID"
         << left << setw(40) << "Title"
         << left << setw(22) << "Author"
         << left << setw(14) << "Category"
         << left << setw(8) << "Year"
         << left << setw(6) << "Qty"
         << "Status\n";
    file << "------------------------------------------------------------------------------------------------------------\n";
    for (int i = 0; i < n; i++) {
        string title = arr[i]->title;
        if (title.length() > 38) {
            title = title.substr(0, 35) + "...";
        }
        string author = arr[i]->author;
        if (author.length() > 20){
            author = author.substr(0, 17) + "...";
        }
        file << left << setw(8) << arr[i]->bookID
             << left << setw(40) << title
             << left << setw(22) << author
             << left << setw(14) << arr[i]->category
             << left << setw(8) << arr[i]->year
             << left << setw(6) << arr[i]->quantity
             << (arr[i]->isAvailable ? "Available" : "Borrowed") << "\n";
    }
    file << "\n==================================================\n";
    file << "End of Report\n";
    file.close();
    setColor(GREEN);
    cout << "\nReport saved to: " << filename << "\n";
    setColor(WHITE);
}
void myBorrowingReport() {
    system("cls");
    setColor(CYAN);
    cout << "\n==================================================\n";
    cout << "             CUSTOMER SUMMARY REPORT\n";
    cout << "==================================================\n";
    setColor(WHITE);
    if (currentUser.empty()) {
        setColor(RED);
        cout << "\nNo user logged in!\n";
        setColor(WHITE);
        system("pause");
        return;
    }
    int totalBorrowed = 0;
    int totalReturned = 0;
    int currentlyBorrowed = 0;
    BorrowRecord* record = borrowHead;
    while (record != NULL) {
        if (record->username == currentUser) {
            totalBorrowed++;
            if (record->status == "Returned") {
                totalReturned++;
            } else {
                currentlyBorrowed++;
            }
        }
        record = record->next;
    }
    setColor(CYAN);
    cout << "==================================================\n";
    cout << "               BORROWING STATISTICS\n";
    cout << "==================================================\n";
    setColor(WHITE);
    cout << "Customer: " << currentUser << "\n\n";
    cout << "Total Books Borrowed    : " << totalBorrowed << "\n";
    cout << "Total Books Returned    : " << totalReturned << "\n";
    cout << "Currently Borrowed      : " << currentlyBorrowed << "\n";
    if (currentlyBorrowed > 0) {
        setColor(CYAN);
        cout << "\n==================================================\n";
        cout << "             CURRENTLY BORROWED BOOKS\n";
        cout << "==================================================\n";
        setColor(WHITE);
        record = borrowHead;
        cout << left << setw(12) << "Record ID"
             << left << setw(10) << "Book ID"
             << left << setw(35) << "Title"           
             << left << setw(28) << "Borrow Date"     
             << "Status\n";
        cout << "==========================================================================================\n";
        while (record != NULL) {
            if (record->username == currentUser && record->status == "Not Returned") {
                string bookTitle = "Unknown";
                Book* book = bookHead;
                while (book != NULL) {
                    if (book->bookID == record->bookID) {
                        bookTitle = book->title;
                        if (bookTitle.length() > 33) bookTitle = bookTitle.substr(0, 30) + "...";
                        break;
                    }
                    book = book->next;
                }
                
                cout << left << setw(12) << record->recordID
                     << left << setw(10) << record->bookID
                     << left << setw(35) << bookTitle
                     << left << setw(28) << record->borrowDate
                     << record->status << "\n";
            }
            record = record->next;
        }
    }
    string filename = "customer_report_" + currentUser + ".txt";
    ofstream file(filename.c_str());
    if (file.is_open()) {
        file << "==================================================\n";
        file << "           CUSTOMER SUMMARY REPORT\n";
        file << "==================================================\n";
        file << "Customer: " << currentUser << "\n";
        file << "Report Generated: " << getCurrentTimestamp() << "\n\n";
        file << "=== BORROWING STATISTICS ===\n";
        file << "Total Books Borrowed    : " << totalBorrowed << "\n";
        file << "Total Books Returned    : " << totalReturned << "\n";
        file << "Currently Borrowed      : " << currentlyBorrowed << "\n";
        if (currentlyBorrowed > 0) {
            file << "\n=== CURRENTLY BORROWED BOOKS ===\n";
            record = borrowHead;
            while (record != NULL) {
                if (record->username == currentUser && record->status == "Not Returned") {
                    file << "  Record: " << record->recordID
                         << " | Book: " << record->bookID
                         << " | Borrowed: " << record->borrowDate << "\n";
                }
                record = record->next;
            }
        }
        file << "\n==================================================\n";
        file << "End of Report\n";
        file.close();
        setColor(GREEN);
        cout << "\nReport saved to: " << filename << "\n";
        setColor(WHITE);
    }
    setColor(CYAN);
    cout << "\n==================================================\n";
    setColor(WHITE);
    system("pause");
}
void customerSummaryReport() {
    system("cls");
    setColor(CYAN);
    cout << "\n==================================================\n";
    cout << "          ALL CUSTOMERS SUMMARY REPORT\n";
    cout << "==================================================\n";
    setColor(WHITE);
    if (borrowHead == NULL) {
        setColor(RED);
        cout << "\nNo borrow records available!\n";
        setColor(WHITE);
        system("pause");
        return;
    }
    string customers[MAX_BOOKS];
    int customerCount = 0;
    BorrowRecord* record = borrowHead;
    while (record != NULL) {
        bool exists = false;
        for (int i = 0; i < customerCount; i++) {
            if (customers[i] == record->username) {
                exists = true;
                break;
            }
        }
        if (!exists && record->username != "admin" && record->username != "superadmin") {
            customers[customerCount++] = record->username;
        }
        record = record->next;
    }
    if (customerCount == 0) {
        setColor(RED);
        cout << "\nNo customer records found!\n";
        setColor(WHITE);
        system("pause");
        return;
    }
    setColor(CYAN);
    cout << "\n";
    cout << left << setw(18) << "Customer"
         << left << setw(22) << "Total Borrowed"
         << left << setw(20) << "Total Returned"
         << "Currently Borrowed\n";
    cout << "======================================================================\n";
    setColor(WHITE);
    int totalAllBorrowed = 0;
    int totalAllReturned = 0;
    int totalAllCurrently = 0;
    for (int i = 0; i < customerCount; i++) {
        int totalBorrowed = 0;
        int totalReturned = 0;
        int currentlyBorrowed = 0;
        record = borrowHead;
        while (record != NULL) {
            if (record->username == customers[i]) {
                totalBorrowed++;
                if (record->status == "Returned") {
                    totalReturned++;
                } else {
                    currentlyBorrowed++;
                }
            }
            record = record->next;
        }
        totalAllBorrowed += totalBorrowed;
        totalAllReturned += totalReturned;
        totalAllCurrently += currentlyBorrowed;
        if (i % 2 == 0) {
            setColor(WHITE);
        } else {
            setColor(CYAN);
        }
        cout << left << setw(18) << customers[i]
             << left << setw(22) << totalBorrowed
             << left << setw(20) << totalReturned
             << currentlyBorrowed << "\n";
    }
    setColor(YELLOW);
    cout << "\n==================================================\n";
    cout << "                      TOTALS\n";
    cout << "==================================================\n";
    setColor(WHITE);
    cout << "Total Customers          : " << customerCount << "\n";
    cout << "Total Books Borrowed     : " << totalAllBorrowed << "\n";
    cout << "Total Books Returned     : " << totalAllReturned << "\n";
    cout << "Total Currently Borrowed : " << totalAllCurrently << "\n";
    string filename = "all_customers_summary.txt";
    ofstream file(filename.c_str());
    if (file.is_open()) {
        file << "==================================================\n";
        file << "          ALL CUSTOMERS SUMMARY REPORT\n";
        file << "==================================================\n";
        file << "Report Generated: " << getCurrentTimestamp() << "\n\n";
        file << left << setw(18) << "Customer"
             << left << setw(22) << "Total Borrowed"
             << left << setw(20) << "Total Returned"
             << "Currently Borrowed\n";
        file << "======================================================================\n";
        for (int i = 0; i < customerCount; i++) {
            int totalBorrowed = 0;
            int totalReturned = 0;
            int currentlyBorrowed = 0; 
            record = borrowHead;
            while (record != NULL) {
                if (record->username == customers[i]) {
                    totalBorrowed++;
                    if (record->status == "Returned") {
                        totalReturned++;
                    } else {
                        currentlyBorrowed++;
                    }
                }
                record = record->next;
            } 
            file << left << setw(18) << customers[i]
                 << left << setw(22) << totalBorrowed
                 << left << setw(20) << totalReturned
                 << currentlyBorrowed << "\n";
        }
        file << "\n==================================================\n";
        file << "                      TOTALS\n";
        file << "==================================================\n";
        file << "Total Customers          : " << customerCount << "\n";
        file << "Total Books Borrowed     : " << totalAllBorrowed << "\n";
        file << "Total Books Returned     : " << totalAllReturned << "\n";
        file << "Total Currently Borrowed : " << totalAllCurrently << "\n";
        file << "\n==================================================\n";
        file << "End of Report\n";
        file.close();
        setColor(GREEN);
        cout << "\nReport saved to: " << filename << "\n";
        setColor(WHITE);
    }
    system("pause");
}
void sortBorrowRecords() {
    system("cls");
    setColor(CYAN);
    cout << "\n==================================================\n";
    cout << "               SORT BORROW RECORDS\n";
    cout << "==================================================\n";
    setColor(WHITE);
    if (borrowHead == NULL) {
        setColor(RED);
        cout << "\nNo borrow records available!\n";
        setColor(WHITE);
        system("pause");
        return;
    }
    BorrowRecord* userRecords[MAX_BOOKS];
    int recordCount = 0;
    BorrowRecord* current = borrowHead;
    while (current != NULL && recordCount < MAX_BOOKS) {
        if (current->username == currentUser) {
            userRecords[recordCount++] = current;
        }
        current = current->next;
    }
    if (recordCount == 0) {
        setColor(RED);
        cout << "\nNo borrow records found for this user!\n";
        setColor(WHITE);
        system("pause");
        return;
    }
    cout << "\nSort by:\n";
    cout << "1. Borrow Date (Newest First)\n";
    cout << "2. Borrow Date (Oldest First)\n";
    cout << "3. Book ID\n";           
    cout << "4. Back\n";              
    cout << "\nChoice: ";
    int choice;
    cin >> choice;
    if (cin.fail()) {
        clearInput();
        setColor(RED);
        cout << "\nInvalid Choice!\n";
        setColor(WHITE);
        system("pause");
        return;
    }
    cin.ignore();
    if (choice == 4) {
        return;
    }
    BorrowRecord* temp;
    for (int i = 0; i < recordCount - 1; i++) {
        for (int j = 0; j < recordCount - i - 1; j++) {
            bool swapNeeded = false;
            switch(choice) {
                case 1:
                    if (userRecords[j]->borrowDate < userRecords[j+1]->borrowDate)
                        swapNeeded = true;
                    break;
                case 2:
                    if (userRecords[j]->borrowDate > userRecords[j+1]->borrowDate)
                        swapNeeded = true;
                    break;
                case 3:
                    if (userRecords[j]->bookID > userRecords[j+1]->bookID)
                        swapNeeded = true;
                    break;
                default:
                    setColor(RED);
                    cout << "\nInvalid Choice!\n";
                    setColor(WHITE);
                    system("pause");
                    return;
            }
            if (swapNeeded) {
                temp = userRecords[j];
                userRecords[j] = userRecords[j+1];
                userRecords[j+1] = temp;
            }
        }
    }
    setColor(CYAN);
    cout << "\n==================================================\n";
    cout << "              SORTED BORROW RECORDS\n";
    cout << "==================================================\n";
    setColor(WHITE);
    cout << left << setw(12) << "Record ID"
         << left << setw(10) << "Book ID"
         << left << setw(28) << "Borrow Date"
         << left << setw(28) << "Return Date"
         << "Status\n";
    cout << "==========================================================================================\n";
    for (int i = 0; i < recordCount; i++) {
        string returnDisplay = userRecords[i]->returnDate;
        if (returnDisplay == "Not Yet") {
            returnDisplay = "-";
        }
        cout << left << setw(12) << userRecords[i]->recordID
             << left << setw(10) << userRecords[i]->bookID
             << left << setw(28) << userRecords[i]->borrowDate
             << left << setw(28) << returnDisplay
             << userRecords[i]->status << "\n";
    }
    setColor(CYAN);
    cout << "\n==================================================\n";
    setColor(WHITE);
    cout << "Total Records: " << recordCount << "\n";
    system("pause");
}
void searchBorrowRecords() {
    while (true) {
        system("cls");
        setColor(CYAN);
        cout << "\n==================================================\n";
        cout << "              SEARCH BORROW RECORDS\n";
        cout << "==================================================\n";
        setColor(WHITE);
        if (borrowHead == NULL) {
            setColor(RED);
            cout << "\nNo borrow records available!\n";
            setColor(WHITE);
            system("pause");
            return;
        }
        BorrowRecord* userRecords[MAX_BOOKS];
        int recordCount = 0;
        BorrowRecord* current = borrowHead;
        while (current != NULL && recordCount < MAX_BOOKS) {
            if (current->username == currentUser) {
                userRecords[recordCount++] = current;
            }
            current = current->next;
        }
        if (recordCount == 0) {
            setColor(RED);
            cout << "\nYou have no borrow records!\n";
            setColor(WHITE);
            system("pause");
            return;
        }
        setColor(CYAN);
        cout << "\nYOUR BORROW RECORDS:\n";
        cout << "==================================================\n";
        setColor(WHITE);
        cout << left << setw(5) << "No."
             << left << setw(12) << "Record ID"
             << left << setw(10) << "Book ID"
             << left << setw(28) << "Title"
             << left << setw(28) << "Borrow Date"
             << "Status\n";
        cout << "==========================================================================================\n";
        for (int i = 0; i < recordCount; i++) {
            string title = "Unknown";
            Book* book = bookHead;
            while (book != NULL) {
                if (book->bookID == userRecords[i]->bookID) {
                    title = book->title;
                    if (title.length() > 26) title = title.substr(0, 23) + "...";
                    break;
                }
                book = book->next;
            }
            cout << left << setw(5) << (i + 1)
                 << left << setw(12) << userRecords[i]->recordID
                 << left << setw(10) << userRecords[i]->bookID
                 << left << setw(28) << title
                 << left << setw(28) << userRecords[i]->borrowDate
                 << userRecords[i]->status << "\n";
        }
        setColor(CYAN);
        cout << "\n==================================================\n";
        cout << "HOW TO SEARCH:\n";
        cout << "==================================================\n";
        setColor(WHITE);
        cout << "\n1. Enter NUMBER to view details (e.g., 1, 2, 3...)\n";
        cout << "2. Enter Record ID (e.g., BR1001)\n";
        cout << "3. Enter Book ID (e.g., B001)\n";
        cout << "4. Enter Book Title (e.g., Hunger Games)\n";
        cout << "5. Back to Menu\n";
        cout << "\n==================================================\n";
        cout << "Your choice: ";
        string input;
        getline(cin, input);
        if (input == "5") {
            return;
        }
        bool isNumber = true;
        for (size_t i = 0; i < input.length(); i++) {
            if (input[i] < '0' || input[i] > '9') {
                isNumber = false;
                break;
            }
        }
        if (isNumber) {
            int num = 0;
            for (size_t i = 0; i < input.length(); i++) {
                num = num * 10 + (input[i] - '0');
            }
            if (num >= 1 && num <= recordCount) {
                displayBorrowInfo(*userRecords[num - 1]);
            } else {
                setColor(RED);
                cout << "\nInvalid number! Please enter 1 to " << recordCount << "\n";
                setColor(WHITE);
            }
            system("pause");
            continue;
        }
        if (input.length() >= 2 && input.substr(0, 2) == "BR") {
            bool found = false;
            for (int i = 0; i < recordCount; i++) {
                if (userRecords[i]->recordID == input) {
                    displayBorrowInfo(*userRecords[i]);
                    found = true;
                    break;
                }
            }
            if (!found) {
                setColor(RED);
                cout << "\nRecord ID not found! Check the list above.\n";
                setColor(WHITE);
            }
            system("pause");
            continue;
        }
        if (input.length() >= 2 && input.substr(0, 1) == "B") {
            bool found = false;
            for (int i = 0; i < recordCount; i++) {
                if (userRecords[i]->bookID == input) {
                    displayBorrowInfo(*userRecords[i]);
                    found = true;
                }
            }
            if (!found) {
                setColor(RED);
                cout << "\nNo records found for Book ID: " << input << "\n";
                setColor(WHITE);
            }
            system("pause");
            continue;
        }
        bool foundByTitle = false;
        for (int i = 0; i < recordCount; i++) {
            string title = "Unknown";
            Book* book = bookHead;
            while (book != NULL) {
                if (book->bookID == userRecords[i]->bookID) {
                    title = book->title;
                    break;
                }
                book = book->next;
            }
            string searchTitle = input;
            string bookTitle = title;
            for (int j = 0; j < searchTitle.length(); j++) searchTitle[j] = tolower(searchTitle[j]);
            for (int j = 0; j < bookTitle.length(); j++) bookTitle[j] = tolower(bookTitle[j]);
            
            if (bookTitle.find(searchTitle) != string::npos) {
                displayBorrowInfo(*userRecords[i]);
                foundByTitle = true;
            }
        }
        if (!foundByTitle) {
            setColor(RED);
            cout << "\nNo records found for title: " << input << "\n";
            setColor(WHITE);
        }
        system("pause");
    }  
}      
void displayBorrowInfo(const BorrowRecord& br) {  
    setColor(CYAN);
    cout << "\n==================================================\n";
    cout << "            BORROW RECORD INFORMATION\n";
    cout << "==================================================\n";
    setColor(WHITE);
    cout << "Record ID  : " << br.recordID << "\n";
    cout << "Book ID    : " << br.bookID << "\n";
    cout << "User       : " << br.username << "\n";
    cout << "Borrow Date: " << br.borrowDate << "\n";
    if (br.returnDate == "Not Yet") {
        setColor(YELLOW);
        cout << "Return Date: Not Returned Yet\n";
        setColor(WHITE);
    } else {
        cout << "Return Date: " << br.returnDate << "\n";
    }
    if (br.status == "Not Returned") {
        setColor(RED);
        cout << "Status     : " << br.status << "\n";
    } else {
        setColor(GREEN);
        cout << "Status     : " << br.status << "\n";
    }
    setColor(WHITE);
    cout << "==================================================\n";
}
void enhancedManageUsers(){
    system("cls");
    setColor(CYAN);
    cout << "\n==================================================\n";
    cout << "            MANAGE USERS (SuperAdmin)\n";
    cout << "==================================================\n";
    setColor(WHITE);
    cout << "\n1. View All Users\n";
    cout << "2. Delete User Account\n";
    cout << "3. Back\n";
    cout << "\nChoice: ";
    int choice;
    cin >> choice;
    if (cin.fail()) {
        clearInput();
        setColor(RED);
        cout << "\nInvalid Choice!\n";
        setColor(WHITE);
        system("pause");
        return;
    }
    cin.ignore();
    if (choice == 1) {
        if(currentRole == "superadmin") {
                userManager.displayDataByRole("user", "admin"); 
            } 
            else {
                userManager.displayDataByRole("user"); 
            }
        system("pause");
    } else if(choice == 2){
            bool keepDeleting = true;
            while(keepDeleting){
                string username;
                
                if (currentRole == "superadmin") {
                    userManager.displayDataByRole("user", "admin");
                } else {
                    userManager.displayDataByRole("user");
                }
                cout << endl;
                cout << "\nEnter username to delete: ";
                getline(cin, username);
                string targetRole;
                
                if (username == currentUser) {
                    setColor(RED);
                    cout << "\nCannot delete your own account!\n";
                    setColor(WHITE);
                } 
                else if (!userManager.getRole(username, targetRole)) {
                    setColor(RED);
                    cout << "\nUser '" << username << "' not found. Please try another.\n";
                    setColor(WHITE);
                } 
                else if (currentRole != "superadmin" && targetRole != "user") {
                    setColor(RED);
                    cout << "\nAccess Denied! You can only manage normal users.\n";
                    setColor(WHITE);
                } 
                else if (currentRole == "superadmin" && targetRole == "superadmin") {
                    setColor(RED);
                    cout << "\nCannot delete a superadmin account!\n";
                    setColor(WHITE);
                } 
                else {
                    setColor(YELLOW);
                    cout << "\nAre you sure you want to delete user '" << username << "'? (Y/N): ";
                    char confirm;
                    cin >> confirm;
                    cin.ignore(1000, '\n');
                    if (confirm == 'Y' || confirm == 'y') {
                        if (userManager.deleteUser(username)) {
                            setColor(GREEN);
                            cout << "\nUser deleted successfully!\n";
                            setColor(WHITE);
                            addTransaction("DELETE_USER: " + username);
                        } else {
                            setColor(RED);
                            cout << "\nFailed to delete user!\n";
                            setColor(WHITE);
                        }
                    } else {
                        setColor(YELLOW);
                        cout << "\nDeletion cancelled.\n";
                        setColor(WHITE);
                    }
                }
                while(true) {
                    cout << "\n--------------------------------------------------\n";
                    cout << "[C] Continue Delete another account\n";
                    cout << "[B] Back to menu\n";
                    cout << "--------------------------------------------------\n";
                    cout << "Choice : ";
                    string subChoice;
                    getline(cin, subChoice);
                    if(subChoice == "C" || subChoice == "c"){
                        break; 
                    }
                    else if(subChoice == "B" || subChoice == "b"){
                        keepDeleting = false;
                        break;
                    }
                    else{
                        setColor(RED);
                        cout << "\nInvalid Choice! Please enter C or B.\n";
                        setColor(WHITE);
                    }
                }
            }
        }
        system("pause");
}
