#include <iostream>
#include <string>
using namespace std;

class RecipeBook {
private:
    string title;
    string author;
    string isbn;
    bool available;
    string addedDate;

public:
    RecipeBook(string t, string a, string i, bool av, string date)
        : title(t), author(a), isbn(i), available(av), addedDate(date) {
    }

    string getISBN() const { return isbn; }

    bool isAvailable() const { return available; }

    void borrow() {
        if (available) {
            available = false;
            cout << "You have borrowed \"" << title << "\"" << endl;
        }
        else {
            cout << "Sorry, \"" << title << "\" is not available, someone got it first." << endl;
        }
    }

    void show() const {
        cout << "Title: " << title << endl;
        cout << "Author: " << author << endl;
        cout << "ISBN: " << isbn << endl;
        cout << "Available: " << (available ? "Yes" : "No") << endl;
        cout << "Date Added: " << addedDate << endl << endl;
    }
};

int findBook(RecipeBook books[], int count, const string& isbnCode) {
    for (int i = 0; i < count; i++)
        if (books[i].getISBN() == isbnCode) return i;
    return -1;
}

int main() {
    const int BOOK_COUNT = 7;

    RecipeBook library[BOOK_COUNT] = {
        RecipeBook("From Crook to Cook: Platinum Recipes", "Snoop Dogg", "9781452180329", true, "2025-11-01"),
        RecipeBook("Salt, Fat, Acid, Heat", "Samin Nosrat", "9781476753836", true, "2025-11-01"),
        RecipeBook("The Joy of Cooking", "Irma S. Rombauer", "9781501169717", true, "2025-11-01"),
        RecipeBook("Essentials of Classic Italian Cooking", "Marcella Hazan", "9780394584041", true, "2025-11-01"),
        RecipeBook("The Food Lab", "J. Kenji López-Alt", "9780393081084", true, "2025-11-01"),
        RecipeBook("Baking: From My Home to Yours", "Dorie Greenspan", "9780618443369", true, "2025-11-01"),
        RecipeBook("Mastering the Art of French Cooking Vol. 1", "Julia Child", "9780307292072", true, "2025-11-01")
    };

    cout << "Welcome to My Recipes Library" << endl;

    string userISBN;
    while (true) {
        cout << "Type ISBN to borrow a book, or type 0 to quit: ";
        getline(cin, userISBN);

        if (userISBN == "0") {
            cout << "Bye! Library session ended." << endl;
            break;
        }

        int idx = findBook(library, BOOK_COUNT, userISBN);
        if (idx == -1) {
            cout << "The book you are looking for was not found." << endl;
        }
        else {
            library[idx].borrow();
        }
    }

    return 0;
}
