#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

class Book {
public:
    int bookID;
    string title;
    string author;
    bool issued;
};

void addBook() {
    Book b;

    cout << "\nEnter Book ID: ";
    cin >> b.bookID;

    cin.ignore();

    cout << "Enter Book Title: ";
    getline(cin, b.title);

    cout << "Enter Author Name: ";
    getline(cin, b.author);

    b.issued = false;

    ofstream file("books.txt", ios::app);
    file << b.bookID << "|"
         << b.title << "|"
         << b.author << "|"
         << b.issued << endl;

    file.close();

    cout << "\nBook Added Successfully!\n";
}

void displayBooks() {
    ifstream file("books.txt");

    Book b;
    string line;

    cout << "\n===== BOOK LIST =====\n";

    while (getline(file, line)) {
        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);
        size_t p3 = line.find('|', p2 + 1);

        b.bookID = stoi(line.substr(0, p1));
        b.title = line.substr(p1 + 1, p2 - p1 - 1);
        b.author = line.substr(p2 + 1, p3 - p2 - 1);
        b.issued = stoi(line.substr(p3 + 1));

        cout << "Book ID: " << b.bookID << endl;
        cout << "Title: " << b.title << endl;
        cout << "Author: " << b.author << endl;
        cout << "Status: "
             << (b.issued ? "Issued" : "Available")
             << endl;
        cout << "-------------------\n";
    }

    file.close();
}

void issueBook() {
    int id;
    bool found = false;

    cout << "Enter Book ID to Issue: ";
    cin >> id;

    ifstream file("books.txt");
    vector<Book> books;
    string line;
    Book b;

    while (getline(file, line)) {
        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);
        size_t p3 = line.find('|', p2 + 1);

        b.bookID = stoi(line.substr(0, p1));
        b.title = line.substr(p1 + 1, p2 - p1 - 1);
        b.author = line.substr(p2 + 1, p3 - p2 - 1);
        b.issued = stoi(line.substr(p3 + 1));

        if (b.bookID == id) {
            if (!b.issued) {
                b.issued = true;
                cout << "Book Issued Successfully!\n";
            } else {
                cout << "Book Already Issued!\n";
            }
            found = true;
        }

        books.push_back(b);
    }

    file.close();

    ofstream out("books.txt");

    for (auto bk : books) {
        out << bk.bookID << "|"
            << bk.title << "|"
            << bk.author << "|"
            << bk.issued << endl;
    }

    out.close();

    if (!found)
        cout << "Book Not Found!\n";
}

void returnBook() {
    int id;
    bool found = false;

    cout << "Enter Book ID to Return: ";
    cin >> id;

    ifstream file("books.txt");
    vector<Book> books;
    string line;
    Book b;

    while (getline(file, line)) {
        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);
        size_t p3 = line.find('|', p2 + 1);

        b.bookID = stoi(line.substr(0, p1));
        b.title = line.substr(p1 + 1, p2 - p1 - 1);
        b.author = line.substr(p2 + 1, p3 - p2 - 1);
        b.issued = stoi(line.substr(p3 + 1));

        if (b.bookID == id) {
            b.issued = false;
            found = true;
            cout << "Book Returned Successfully!\n";
        }

        books.push_back(b);
    }

    file.close();

    ofstream out("books.txt");

    for (auto bk : books) {
        out << bk.bookID << "|"
            << bk.title << "|"
            << bk.author << "|"
            << bk.issued << endl;
    }

    out.close();

    if (!found)
        cout << "Book Not Found!\n";
}

void searchBook() {
    cin.ignore();

    string keyword;
    bool found = false;

    cout << "Enter Title or Author: ";
    getline(cin, keyword);

    ifstream file("books.txt");

    string line;
    Book b;

    while (getline(file, line)) {
        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);
        size_t p3 = line.find('|', p2 + 1);

        b.bookID = stoi(line.substr(0, p1));
        b.title = line.substr(p1 + 1, p2 - p1 - 1);
        b.author = line.substr(p2 + 1, p3 - p2 - 1);
        b.issued = stoi(line.substr(p3 + 1));

        if (b.title.find(keyword) != string::npos ||
            b.author.find(keyword) != string::npos) {

            cout << "\nBook Found\n";
            cout << "Book ID: " << b.bookID << endl;
            cout << "Title: " << b.title << endl;
            cout << "Author: " << b.author << endl;

            found = true;
        }
    }

    file.close();

    if (!found)
        cout << "No Matching Book Found!\n";
}

int main() {
    int choice;

    do {
        cout << "\n===== LIBRARY MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Book\n";
        cout << "2. Display Books\n";
        cout << "3. Issue Book\n";
        cout << "4. Return Book\n";
        cout << "5. Search Book\n";
        cout << "6. Exit\n";

        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            addBook();
            break;
        case 2:
            displayBooks();
            break;
        case 3:
            issueBook();
            break;
        case 4:
            returnBook();
            break;
        case 5:
            searchBook();
            break;
        case 6:
            cout << "Thank You!\n";
            break;
        default:
            cout << "Invalid Choice!\n";
        }

    } while (choice != 6);

    return 0;
}
