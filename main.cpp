#include <iostream>
#include <string>
#include <vector>
#include <fstream>
using namespace std;

class Book {
private:
    string title;
    string author;
    int year;
    bool borrowed;

public:
    Book(string t, string a, int y) {
        title = t;
        author = a;
        year = y;
        borrowed = false;
    }

    void display() {
        cout << "Title: " << title << ", Author: " << author
             << ", Year: " << year
             << ", Borrowed: " << (borrowed ? "Yes" : "No") << endl;
    }

    void borrowBook() {
        borrowed = true;
    }

    void returnBook() {
        borrowed = false;
    }

    void save(ofstream &file) {
        file << title << ";" << author << ";" << year << ";" << borrowed << endl;
    }

    string getAuthor() { return author; }
    string getTitle() { return title; }
};

class EBook : public Book {
private:
    double sizeMB;

public:
    EBook(string t, string a, int y, double s) : Book(t, a, y) {
        sizeMB = s;
    }

    void download() {
        cout << "Download the eBook..." << endl;
    }

    void display() {
        Book::display();
        cout << "Size " << sizeMB << "MB" << endl;
    }

    void save(ofstream &file) {
        file << getTitle() << ";" << getAuthor() << ";" << sizeMB << endl;
    }
};

class Library {
private:
    vector<Book> books;
    vector<EBook> ebooks;

public:
    void addBook(Book b) {
        books.push_back(b);
    }

    void addEBook(EBook e) {
        ebooks.push_back(e);
    }

    void displayAll() {
        cout << "--- Books ---" << endl;
        for (auto &b : books)
            b.display();
        cout << "--- EBooks ---" << endl;
        for (auto &e : ebooks)
            e.display();
    }

    void searchByAuthor(string name) {
        for (auto &b : books)
            if (b.getAuthor() == name)
                b.display();
        for (auto &e : ebooks)
            if (e.getAuthor() == name)
                e.display();
    }

    void borrowBook(string title) {
        for (auto &b : books)
            if (b.getTitle() == title)
                b.borrowBook();
    }

    void returnBook(string title) {
        for (auto &b : books)
            if (b.getTitle() == title)
                b.returnBook();
    }

    void saveToFile() {
        ofstream file("library.txt");
        for (auto &b : books)
            b.save(file);
        for (auto &e : ebooks)
            e.save(file);
    }
};

int main() {
    Library lib;
    int choice;

    do {
        cout << "\n--- Library Menu ---\n";
        cout << "1. Add Book\n";
        cout << "2. Add EBook\n";
        cout << "3. Display All\n";
        cout << "4. Search Author\n";
        cout << "5. Borrow Book\n";
        cout << "6. Return Book\n";
        cout << "7. Quit\n";
        cout << "Choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1: {
                string t, a;
                int y;
                cout << "Enter title: ";
                getline(cin, t);
                cout << "Enter author: ";
                getline(cin, a);
                cout << "Enter year: ";
                cin >> y;
                cin.ignore();
                Book b(t, a, y);
                lib.addBook(b);
                break;
            }
            case 2: {
                string t, a;
                int y;
                double s;
                cout << "Enter title: ";
                getline(cin, t);
                cout << "Enter author: ";
                getline(cin, a);
                cout << "Enter year: ";
                cin >> y;
                cout << "Enter size (MB): ";
                cin >> s;
                cin.ignore();
                EBook e(t, a, y, s);
                lib.addEBook(e);
                break;
            }
            case 3:
                lib.displayAll();
                break;
            case 4: {
                string name;
                cout << "Enter author: ";
                getline(cin, name);
                lib.searchByAuthor(name);
                break;
            }
            case 5: {
                string title;
                cout << "Enter title: ";
                getline(cin, title);
                lib.borrowBook(title);
                break;
            }
            case 6: {
                string title;
                cout << "Enter title: ";
                getline(cin, title);
                lib.returnBook(title);
                break;
            }
            case 7:
                cout << "Exiting program.\n";
                break;
            default:
                cout << "Invalid choice." << endl;
        }
    } while (choice != 7);

    lib.saveToFile();
    return 0;
}



