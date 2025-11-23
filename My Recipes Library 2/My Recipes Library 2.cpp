#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Base class for all books
class RecipeBook {
protected:
    string title, author, isbn, addedDate;
    bool available;

public:
    RecipeBook(string t, string a, string i, bool av, string date)
        : title(t), author(a), isbn(i), available(av), addedDate(date) {
    }

    virtual ~RecipeBook() {}

    string getISBN() const { return isbn; }
    bool isAvailable() const { return available; }

    virtual void show() const {
        cout << "Title: " << title << endl;
        cout << "Author: " << author << endl;
        cout << "ISBN: " << isbn << endl;
        cout << "Available: " << (available ? "Yes" : "No") << endl;
        cout << "Date Added: " << addedDate << endl << endl;
    }

    void borrow() {
        if (available) {
            available = false;
            cout << "You have borrowed \"" << title << "\"" << endl;
        }
        else {
            cout << "Sorry, \"" << title << "\" is not available, someone got it first." << endl;
        }
    }

    void returnCopy() {
        available = true;
        cout << "Returned: " << title << endl;
    }
};

// Subclass for physical recipe books
class PhysicalRecipeBook : public RecipeBook {
    string shelfLocation;
public:
    PhysicalRecipeBook(string t, string a, string i, bool av, string date, string shelf)
        : RecipeBook(t, a, i, av, date), shelfLocation(shelf) {
    }

    void show() const override {
        RecipeBook::show();
        cout << "Shelf Location: " << shelfLocation << endl << endl;
    }
};

// Subclass for digital recipe books
class DigitalRecipeBook : public RecipeBook {
    string licenseEndDate;
public:
    DigitalRecipeBook(string t, string a, string i, bool av, string date, string endDate)
        : RecipeBook(t, a, i, av, date), licenseEndDate(endDate) {
    }

    void show() const override {
        RecipeBook::show();
        cout << "License End Date: " << licenseEndDate << endl << endl;
    }
};

// Manager class for all books
class RecipeLibraryManager {
    vector<RecipeBook*> books;
public:
    ~RecipeLibraryManager() {
        for (auto b : books) delete b;
    }

    void addBook(RecipeBook* b) {
        books.push_back(b);
    }

    RecipeBook* findBook(const string& isbn) {
        for (auto b : books)
            if (b->getISBN() == isbn)
                return b;
        return nullptr;
    }

    void showAvailableBooks() {
        cout << "\nAvailable Books:\n";
        for (auto b : books)
            if (b->isAvailable())
                b->show();
    }
};

int main() {
    RecipeLibraryManager manager;

    // Add seven recipes books—mix of physical and digital
    manager.addBook(new PhysicalRecipeBook("From Crook to Cook: Platinum Recipes", "Snoop Dogg", "9781452180329", true, "2025-11-01", "R1"));
    manager.addBook(new PhysicalRecipeBook("Salt, Fat, Acid, Heat", "Samin Nosrat", "9781476753836", true, "2025-11-01", "A2"));
    manager.addBook(new PhysicalRecipeBook("The Joy of Cooking", "Irma S. Rombauer", "9781501169717", true, "2025-11-01", "B3"));
    manager.addBook(new DigitalRecipeBook("Essentials of Classic Italian Cooking", "Marcella Hazan", "9780394584041", true, "2025-11-01", "2026-12-31"));
    manager.addBook(new DigitalRecipeBook("The Food Lab", "J. Kenji López-Alt", "9780393081084", true, "2025-11-01", "2027-01-01"));
    manager.addBook(new PhysicalRecipeBook("Baking: From My Home to Yours", "Dorie Greenspan", "9780618443369", true, "2025-11-01", "A5"));
    manager.addBook(new DigitalRecipeBook("Mastering the Art of French Cooking Vol. 1", "Julia Child", "9780307292072", true, "2025-11-01", "2028-05-05"));

    cout << "Welcome to My Recipes Library\n";

    string menu;
    while (true) {
        cout << "Choose:\n1 - Show available books\n2 - Borrow a book\n3 - Return a book\n0 - Quit\nOption: ";
        getline(cin, menu);

        if (menu == "0") {
            cout << "Bye! Library session ended." << endl;
            break;
        }
        else if (menu == "1") {
            manager.showAvailableBooks();
        }
        else if (menu == "2") {
            cout << "Type ISBN to borrow a book: ";
            string isbn;
            getline(cin, isbn);
            RecipeBook* found = manager.findBook(isbn);
            if (found)
                found->borrow();
            else
                cout << "The book you are looking for was not found." << endl;
        }
        else if (menu == "3") {
            cout << "Type ISBN to return a book: ";
            string isbn;
            getline(cin, isbn);
            RecipeBook* found = manager.findBook(isbn);
            if (found)
                found->returnCopy();
            else
                cout << "The book you are looking for was not found." << endl;
        }
        else {
            cout << "Not a valid option." << endl;
        }
    }

    return 0;
}
