#include <iostream>                 // Input-output stream
using namespace std;                // Standard namespace

//  Abstract Base Class
class LibraryItem {
protected:
    char title[50];                 // Stores title
    char author[50];                // Stores author/director
    char dueDate[20];               // Stores due date

public:
    virtual void checkOut() = 0;     // Pure virtual function
    virtual void returnItem() = 0;   // Pure virtual function
    virtual void displayDetails() const = 0; // Pure virtual function

    void setTitle(const char* t) {   // Function to set title
        int i = 0;                   // Loop counter
        while (t[i] != '\0') {       // Loop until end of string
            title[i] = t[i];         // Copy character
            i++;                     // Move to next character
        }
        title[i] = '\0';             // Add string terminator
    }

    void setAuthor(const char* a) {  // Function to set author
        int i = 0;                   // Loop counter
        while (a[i] != '\0') {       // Loop until end of string
            author[i] = a[i];        // Copy character
            i++;                     // Move to next character
        }
        author[i] = '\0';            // Add string terminator
    }

    void setDueDate(const char* d) { // Function to set due date
        int i = 0;                   // Loop counter
        while (d[i] != '\0') {       // Loop until end of string
            dueDate[i] = d[i];       // Copy character
            i++;                     // Move to next character
        }
        dueDate[i] = '\0';           // Add string terminator
    }

    virtual ~LibraryItem() {}         // Virtual destructor
};

// Book Class
class Book : public LibraryItem {
private:
    int isbn;                        // ISBN number

public:
    Book(const char* t, const char* a, int i) {
        if (i <= 0)
            throw 1;                 // Exception for invalid ISBN

        setTitle(t);                 // Set title
        setAuthor(a);                // Set author
        isbn = i;                    // Assign ISBN
        setDueDate("Not Issued");    // Initial status
    }

    void checkOut() override {
        setDueDate("15 Days");       // Set due date
        cout << "Book checked out.\n";
    }

    void returnItem() override {
        setDueDate("Returned");      // Update status
        cout << "Book returned.\n";
    }

    void displayDetails() const override {
        cout << "[Book] " << title
             << " | " << author
             << " | ISBN: " << isbn
             << " | Due: " << dueDate << endl;
    }
};

// Dvd Class
class DVD : public LibraryItem {
private:
    int duration;                    // Duration in minutes

public:
    DVD(const char* t, const char* a, int d) {
        if (d <= 0)
            throw 2;                 // Exception for invalid duration

        setTitle(t);                 // Set title
        setAuthor(a);                // Set director
        duration = d;                // Assign duration
        setDueDate("Not Issued");    // Initial status
    }

    void checkOut() override {
        setDueDate("7 Days");        // Set due date
        cout << "DVD checked out.\n";
    }

    void returnItem() override {
        setDueDate("Returned");      // Update status
        cout << "DVD returned.\n";
    }

    void displayDetails() const override {
        cout << "[DVD] " << title
             << " | Director: " << author
             << " | Duration: " << duration
             << " mins | Due: " << dueDate << endl;
    }
};

//  Magazine Class
class Magazine : public LibraryItem {
private:
    int issueNumber;                 // Issue number

public:
    Magazine(const char* t, int issue) {
        if (issue <= 0)
            throw 3;                 // Exception for invalid issue

        setTitle(t);                 // Set title
        setAuthor("N/A");            // No author
        issueNumber = issue;         // Assign issue number
        setDueDate("Not Issued");    // Initial status
    }

    void checkOut() override {
        setDueDate("5 Days");        // Set due date
        cout << "Magazine checked out.\n";
    }

    void returnItem() override {
        setDueDate("Returned");      // Update status
        cout << "Magazine returned.\n";
    }

    void displayDetails() const override {
        cout << "[Magazine] " << title
             << " | Issue: " << issueNumber
             << " | Due: " << dueDate << endl;
    }
};


int main() {
    LibraryItem* items[10];          // Array of base class pointers
    int count = 0;                   // Number of items
    int choice;                      // User choice

    do {
        cout << "\n===== Library Management System =====\n";
        cout << "1. Add Book\n";
        cout << "2. Add DVD\n";
        cout << "3. Add Magazine\n";
        cout << "4. Display Items\n";
        cout << "5. Check Out\n";
        cout << "6. Return Item\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        cin >> choice;               // Read user choice

        try {
            if (choice == 1 && count < 10) {
                char t[50], a[50];
                int isbn;
                cout << "Title: ";
                cin >> t;            // Input title
                cout << "Author: ";
                cin >> a;            // Input author
                cout << "ISBN: ";
                cin >> isbn;         // Input ISBN

                items[count++] = new Book(t, a, isbn); // Create Book
            }
            else if (choice == 2 && count < 10) {
                char t[50], d[50];
                int dur;
                cout << "Title: ";
                cin >> t;
                cout << "Director: ";
                cin >> d;
                cout << "Duration: ";
                cin >> dur;

                items[count++] = new DVD(t, d, dur);   // Create DVD
            }
            else if (choice == 3 && count < 10) {
                char t[50];
                int issue;
                cout << "Title: ";
                cin >> t;
                cout << "Issue Number: ";
                cin >> issue;

                items[count++] = new Magazine(t, issue); // Create Magazine
            }
            else if (choice == 4) {
                for (int i = 0; i < count; i++)
                    items[i]->displayDetails();        // Polymorphic call
            }
            else if (choice == 5) {
                int i;
                cout << "Enter index: ";
                cin >> i;
                items[i]->checkOut();                  // Checkout item
            }
            else if (choice == 6) {
                int i;
                cout << "Enter index: ";
                cin >> i;
                items[i]->returnItem();                // Return item
            }
        }
        catch (...) {
            cout << "Exception handled: Invalid input.\n"; // Catch all errors
        }

    } while (choice != 0);            // Loop until exit

    for (int i = 0; i < count; i++)
        delete items[i];              // Free allocated memory

}

//  OUTPUT

//  ===== Library Management System =====
//  1. Add Book
//  2. Add DVD
//  3. Add Magazine
//  4. Display Items
//  5. Check Out
//  6. Return Item
//  0. Exit
//  Choice: 1
//  Title: Cpp
//  Author: Orange
//  ISBN: 12345

//  ===== Library Management System =====
//  1. Add Book
//  2. Add DVD
//  3. Add Magazine
//  4. Display Items
//  5. Check Out
//  6. Return Item
//  0. Exit
//  Choice: 2
//  Title: Matrix
//  Director: Neo
//  Duration: 120

//  ===== Library Management System =====
//  1. Add Book
//  2. Add DVD
//  3. Add Magazine
//  4. Display Items
//  5. Check Out
//  6. Return Item
//  0. Exit
//  Choice: 3
//  Title: Tech
//  Issue Number: 5

//  ===== Library Management System =====
//  1. Add Book
//  2. Add DVD
//  3. Add Magazine
//  4. Display Items
//  5. Check Out
//  6. Return Item
//  0. Exit
//  Choice: 4
//  [Book] Cpp | Orange | ISBN: 12345 | Due: Not Issued
//  [DVD] Matrix | Director: Neo | Duration: 120 mins | Due: Not Issued
//  [Magazine] Tech | Issue: 5 | Due: Not Issued
//  ===== Library Management System =====
//  1. Add Book
//  2. Add DVD
//  3. Add Magazine
//  4. Display Items
//  5. Check Out
//  6. Return Item
//  0. Exit
//  Choice: 5
//  Enter index: 0
//  Book checked out.

//  ===== Library Management System =====
//  1. Add Book
//  2. Add DVD
//  3. Add Magazine
//  4. Display Items
//  5. Check Out
//  6. Return Item
//  0. Exit
//  Choice: 4
//  [Book] Cpp | Orange | ISBN: 12345 | Due: 15 Days
//  [DVD] Matrix | Director: Neo | Duration: 120 mins | Due: Not Issued
//  [Magazine] Tech | Issue: 5 | Due: Not Issued

//  ===== Library Management System =====
//  1. Add Book
//  2. Add DVD
//  3. Add Magazine
//  4. Display Items
//  5. Check Out
//  6. Return Item
//  0. Exit
//  Choice: 6
//  Enter index: 0
//  Book returned.

//  ===== Library Management System =====
//  1. Add Book
//  2. Add DVD
//  3. Add Magazine
//  4. Display Items
//  5. Check Out
//  6. Return Item
//  0. Exit
//  Choice: 1
//  Title: Test
//  Author: Red
//  ISBN: -5
//  Exception handled: Invalid input.

//  ===== Library Management System =====
//  1. Add Book
//  2. Add DVD
//  3. Add Magazine
//  4. Display Items
//  5. Check Out
//  6. Return Item
//  0. Exit
//  Choice: 0

