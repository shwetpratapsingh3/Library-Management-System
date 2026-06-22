#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <sstream>
#include <algorithm>

using namespace std;

// Class representing a Book entity in the library
class Book {
private:
    int bookID;
    string title;
    string author;
    bool isIssued;
    string borrowerName;

public:
    // Constructor
    Book() : bookID(0), title(""), author(""), isIssued(false), borrowerName("N/A") {}

    // Getters
    int getBookID() const { return bookID; }
    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    bool getIssuedStatus() const { return isIssued; }
    string getBorrowerName() const { return borrowerName; }

    // Setters
    void setBookDetails(int id, string t, string a, bool issued, string borrower) {
        bookID = id;
        title = t;
        author = a;
        isIssued = issued;
        borrowerName = borrower;
    }

    // Capture inputs securely from terminal
    void inputBookDetails() {
        cout << "\nEnter Unique Book ID (Integer): ";
        while (!(cin >> bookID)) {
            cout << "Invalid input. Enter a valid numeric Book ID: ";
            cin.clear();
            cin.ignore(10000, '\n');
        }
        cin.ignore(); // Clear buffer
        
        cout << "Enter Book Title: ";
        getline(cin, title);
        
        cout << "Enter Author Name: ";
        getline(cin, author);
        
        isIssued = false;
        borrowerName = "N/A";
    }

    // Set issue status
    void issueTo(const string& borrower) {
        isIssued = true;
        borrowerName = borrower;
    }

    // Reset issue status
    void returnBook() {
        isIssued = false;
        borrowerName = "N/A";
    }

    // Print a single formatted row
    void displayRowFormat() const {
        string status = isIssued ? "Issued" : "Available";
        cout << left << setw(10) << bookID 
             << setw(30) << title 
             << setw(25) << author 
             << setw(15) << status 
             << setw(20) << borrowerName << endl;
    }
};

// Global File Allocation Configuration
const string LIBRARY_FILE = "library_catalog.txt";

// Helper utility to convert a string to lowercase for case-insensitive search
string toLowerCase(string str) {
    transform(str.begin(), str.end(), str.begin(), ::tolower);
    return str;
}

// Feature 1: Add a New Book
void addNewBook() {
    Book b;
    b.inputBookDetails();

    // Prevent duplicate Book IDs
    ifstream verify(LIBRARY_FILE);
    string line;
    if (verify.is_open()) {
        while (getline(verify, line)) {
            stringstream ss(line);
            string idStr;
            getline(ss, idStr, ',');
            if (!idStr.empty() && stoi(idStr) == b.getBookID()) {
                cout << "\n[Error] Book ID " << b.getBookID() << " already exists in the catalog!\n";
                verify.close();
                return;
            }
        }
        verify.close();
    }

    // Append raw entry to the catalog database file (CSV layout)
    ofstream outfile(LIBRARY_FILE, ios::app);
    if (outfile.is_open()) {
        outfile << b.getBookID() << "," 
                << b.getTitle() << "," 
                << b.getAuthor() << "," 
                << b.getIssuedStatus() << "," 
                << b.getBorrowerName() << "\n";
        outfile.close();
        cout << "\n[Success] Book registered and added to database.\n";
    } else {
        cout << "\n[Error] Failed to connect with system catalog file.\n";
    }
}

// Feature 2: Display All Registered Books
void displayAllBooks() {
    ifstream infile(LIBRARY_FILE);
    string line;

    if (!infile.is_open()) {
        cout << "\n[Info] No books found in catalog. Add a book first.\n";
        return;
    }

    cout << "\n==================================================================================================\n";
    cout << "                                     CURRENT LIBRARY CATALOG                                      \n";
    cout << "==================================================================================================\n";
    cout << left << setw(10) << "Book ID" 
         << setw(30) << "Title" 
         << setw(25) << "Author" 
         << setw(15) << "Status" 
         << setw(20) << "Borrower" << endl;
    cout << "--------------------------------------------------------------------------------------------------\n";

    bool dataFound = false;
    while (getline(infile, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string idStr, titleStr, authorStr, statusStr, borrowerStr;

        getline(ss, idStr, ',');
        getline(ss, titleStr, ',');
        getline(ss, authorStr, ',');
        getline(ss, statusStr, ',');
        getline(ss, borrowerStr, ',');

        Book b;
        b.setBookDetails(stoi(idStr), titleStr, authorStr, (statusStr == "1"), borrowerStr);
        b.displayRowFormat();
        dataFound = true;
    }

    if (!dataFound) {
        cout << "                                No books currently cataloged.                                     \n";
    }
    cout << "==================================================================================================\n";
    infile.close();
}

// Feature 3: Search Books (by Title or Author)
void searchBooks() {
    ifstream infile(LIBRARY_FILE);
    if (!infile.is_open()) {
        cout << "\n[Info] Catalog database is empty. Unable to run query filters.\n";
        return;
    }

    cin.ignore(); // Clean buffer
    string query;
    cout << "\nEnter Search Query (Title or Author name fragment): ";
    getline(cin, query);
    query = toLowerCase(query);

    cout << "\n==================================================================================================\n";
    cout << "                                         MATCHING SEARCH RESULTS                                  \n";
    cout << "==================================================================================================\n";
    cout << left << setw(10) << "Book ID" 
         << setw(30) << "Title" 
         << setw(25) << "Author" 
         << setw(15) << "Status" 
         << setw(20) << "Borrower" << endl;
    cout << "--------------------------------------------------------------------------------------------------\n";

    string line;
    bool foundMatch = false;

    while (getline(infile, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string idStr, titleStr, authorStr, statusStr, borrowerStr;

        getline(ss, idStr, ',');
        getline(ss, titleStr, ',');
        getline(ss, authorStr, ',');
        getline(ss, statusStr, ',');
        getline(ss, borrowerStr, ',');

        // Perform substring match
        if (toLowerCase(titleStr).find(query) != string::npos || toLowerCase(authorStr).find(query) != string::npos) {
            Book b;
            b.setBookDetails(stoi(idStr), titleStr, authorStr, (statusStr == "1"), borrowerStr);
            b.displayRowFormat();
            foundMatch = true;
        }
    }

    if (!foundMatch) {
        cout << "                                No matches found for: \"" << query << "\"\n";
    }
    cout << "==================================================================================================\n";
    infile.close();
}

// Feature 4: Issue and Return Transaction Module
// mode = 1 (Issue), mode = 2 (Return)
void processTransaction(int mode) {
    int targetID;
    cout << "\nEnter the Book ID: ";
    cin >> targetID;

    ifstream infile(LIBRARY_FILE);
    ofstream outfile("temp_catalog.txt");

    if (!infile.is_open()) {
        cout << "\n[Error] The catalog database file does not exist.\n";
        return;
    }

    string line;
    bool bookFound = false;

    while (getline(infile, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string idStr, titleStr, authorStr, statusStr, borrowerStr;

        getline(ss, idStr, ',');
        getline(ss, titleStr, ',');
        getline(ss, authorStr, ',');
        getline(ss, statusStr, ',');
        getline(ss, borrowerStr, ',');

        int currentID = stoi(idStr);
        bool currentStatus = (statusStr == "1");

        if (currentID == targetID) {
            bookFound = true;
            Book b;
            b.setBookDetails(currentID, titleStr, authorStr, currentStatus, borrowerStr);

            if (mode == 1) { // Issue Protocol
                if (b.getIssuedStatus()) {
                    cout << "\n[Alert] Book is already issued to: " << b.getBorrowerName() << "\n";
                } else {
                    string borrower;
                    cin.ignore();
                    cout << "Enter Borrower's Name: ";
                    getline(cin, borrower);
                    b.issueTo(borrower);
                    cout << "\n[Success] Book successfully issued to: " << borrower << "\n";
                }
            } 
            else if (mode == 2) { // Return Protocol
                if (!b.getIssuedStatus()) {
                    cout << "\n[Alert] This book is already inside the catalog (Not currently issued).\n";
                } else {
                    b.returnBook();
                    cout << "\n[Success] Book returned successfully. Status updated to Available.\n";
                }
            }
            // Overwrite details
            outfile << b.getBookID() << "," 
                    << b.getTitle() << "," 
                    << b.getAuthor() << "," 
                    << b.getIssuedStatus() << "," 
                    << b.getBorrowerName() << "\n";
        } else {
            // Write normal unchanged line
            outfile << idStr << "," << titleStr << "," << authorStr << "," << statusStr << "," << borrowerStr << "\n";
        }
    }

    infile.close();
    outfile.close();

    remove(LIBRARY_FILE.c_str());
    rename("temp_catalog.txt", LIBRARY_FILE.c_str());

    if (!bookFound) {
        cout << "\n[Error] Book with ID " << targetID << " was not found in the database.\n";
    }
}

// Program main driver menu
int main() {
    int choice;

    while (true) {
        cout << "\n==================================================\n";
        cout << "       SMART LIBRARY MANAGEMENT SYSTEM (C++)      \n";
        cout << "==================================================\n";
        cout << "1. Add New Book to Catalog\n";
        cout << "2. View All Books in Catalog\n";
        cout << "3. Search Book by Title or Author\n";
        cout << "4. Issue Book\n";
        cout << "5. Return Book\n";
        cout << "6. Exit Application Workspace\n";
        cout << "--------------------------------------------------\n";
        cout << "Enter your operational choice (1-6): ";

        if (!(cin >> choice)) {
            cout << "\n[Alert] Invalid character entry! Please input an option number (1-6).\n";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        switch (choice) {
            case 1: addNewBook(); break;
            case 2: displayAllBooks(); break;
            case 3: searchBooks(); break;
            case 4: processTransaction(1); break; // Code 1 = Issue
            case 5: processTransaction(2); break; // Code 2 = Return
            case 6:
                cout << "\nClosing the active library database channel. Exiting...\n";
                return 0;
            default:
                cout << "\n[Warning] Input out of limits! Choose a valid selection between 1 and 6.\n";
        }
    }
    return 0;
}