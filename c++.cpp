#include <iostream>
#include <string>
#include <iomanip> // For formatting
using namespace std;

class Book {
private:
    string title;
    string author;
    string ISBN;
    bool available;

public:
    // Method to set book details
    void setBookDetails(string t, string a, string i, bool av) {
        title = t;
        author = a;
        ISBN = i;
        available = av;
    }

    // Method to display book details
    void displayBookDetails() {
        cout << left << setw(25) << title 
             << setw(25) << author 
             << setw(15) << ISBN 
             << setw(12) << (available ? "Available" : "Borrowed") << endl;
    }

    // Method to borrow a book
    bool borrowBook() {
        if (available) {
            available = false;
            return true; // Successfully borrowed
        }
        return false; // Book not available
    }

    // Method to return a book
    void returnBook() {
        available = true;
    }

    // Getter for ISBN
    string getISBN() {
        return ISBN;
    }

    // Getter for availability
    bool isAvailable() {
        return available;
    }

    // Getter for title
    string getTitle() {
        return title;
    }
};

void displayWelcomeMessage() {
    cout << "=============================================\n";
    cout << "   WELCOME TO LIBRARY MANAGEMENT SYSTEM\n";
    cout << "=============================================\n\n";
}

void displayInstructions() {
    cout << "\nINSTRUCTIONS:\n";
    cout << "1. Enter '1' to view all books in the library\n";
    cout << "2. Enter '2' to borrow a book (you'll need the ISBN)\n";
    cout << "3. Enter '3' to return a book (you'll need the ISBN)\n";
    cout << "4. Enter '0' to exit the system\n";
}

void displayAllBooks(Book library[], int size) {
    cout << "\nLIBRARY BOOK COLLECTION:\n";
    cout << left << setw(25) << "TITLE" 
         << setw(25) << "AUTHOR" 
         << setw(15) << "ISBN" 
         << setw(12) << "STATUS" << endl;
    cout << string(80, '-') << endl;
    
    for (int i = 0; i < size; i++) {
        library[i].displayBookDetails();
    }
}

int main() {
    const int NUM_BOOKS = 5;
    Book library[NUM_BOOKS];

    // Initialize books
    library[0].setBookDetails("The Great Gatsby", "F. Scott Fitzgerald", "9780743273565", true);
    library[1].setBookDetails("To Kill a Mockingbird", "Harper Lee", "9780061120084", true);
    library[2].setBookDetails("1984", "George Orwell", "9780451524935", true);
    library[3].setBookDetails("Pride and Prejudice", "Jane Austen", "9780141439518", true);
    library[4].setBookDetails("The Hobbit", "J.R.R. Tolkien", "9780547928227", true);

    displayWelcomeMessage();
    displayInstructions();

    string input;
    string inputISBN;
    
    while (true) {
        cout << "\nEnter your choice (1-3, or 0 to exit): ";
        getline(cin, input);

        if (input == "0") {
            cout << "Thank you for using the Library System. Goodbye!\n";
            break;
        }
        else if (input == "1") {
            displayAllBooks(library, NUM_BOOKS);
        }
        else if (input == "2") {
            cout << "Enter ISBN of the book you want to borrow: ";
            getline(cin, inputISBN);

            bool found = false;
            bool borrowed = false;

            for (int i = 0; i < NUM_BOOKS; i++) {
                if (library[i].getISBN() == inputISBN) {
                    found = true;
                    if (library[i].isAvailable()) {
                        library[i].borrowBook();
                        cout << "\nSUCCESS: You have borrowed \"" << library[i].getTitle() << "\"\n";
                        borrowed = true;
                    } else {
                        cout << "ERROR: This book is already borrowed.\n";
                    }
                    break;
                }
            }

            if (!found) {
                cout << "ERROR: Book with ISBN " << inputISBN << " not found.\n";
            }

            if (borrowed) {
                cout << "\nUpdated Library Status:\n";
                displayAllBooks(library, NUM_BOOKS);
            }
        }
        else if (input == "3") {
            cout << "Enter ISBN of the book you want to return: ";
            getline(cin, inputISBN);

            bool found = false;

            for (int i = 0; i < NUM_BOOKS; i++) {
                if (library[i].getISBN() == inputISBN) {
                    found = true;
                    if (!library[i].isAvailable()) {
                        library[i].returnBook();
                        cout << "\nSUCCESS: You have returned \"" << library[i].getTitle() << "\"\n";
                    } else {
                        cout << "ERROR: This book wasn't borrowed.\n";
                    }
                    break;
                }
            }

            if (!found) {
                cout << "ERROR: Book with ISBN " << inputISBN << " not found.\n";
            }

            cout << "\nUpdated Library Status:\n";
            displayAllBooks(library, NUM_BOOKS);
        }
        else {
            cout << "Invalid input. Please try again.\n";
            displayInstructions();
        }
    }

    return 0;
}