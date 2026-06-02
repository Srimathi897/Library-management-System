#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
using namespace std;

// ─── Book class ───────────────────────────────────────────────────────────────
class Book {
private:
    int    bookId;
    string title;
    string author;
    string genre;
    bool   isIssued;
    int    issuedToMemberId;

public:
    Book() {}

    Book(int id, string t, string a, string g) {
        bookId           = id;
        title            = t;
        author           = a;
        genre            = g;
        isIssued         = false;
        issuedToMemberId = 0;
    }

    int    getBookId()          { return bookId; }
    string getTitle()           { return title; }
    string getAuthor()          { return author; }
    string getGenre()           { return genre; }
    bool   getIsIssued()        { return isIssued; }
    int    getIssuedTo()        { return issuedToMemberId; }

    void issueBook(int memberId) {
        isIssued         = true;
        issuedToMemberId = memberId;
    }

    void returnBook() {
        isIssued         = false;
        issuedToMemberId = 0;
    }

    void displayBook() {
        cout << "  " << left << setw(6)  << bookId
                              << setw(28) << title
                              << setw(22) << author
                              << setw(15) << genre
                              << (isIssued ? "Issued" : "Available") << "\n";
    }
};

// ─── Member class ─────────────────────────────────────────────────────────────
class Member {
private:
    int    memberId;
    string name;
    string phone;
    vector<int> borrowedBookIds;

public:
    Member() {}

    Member(int id, string n, string ph) {
        memberId = id;
        name     = n;
        phone    = ph;
    }

    int    getMemberId()  { return memberId; }
    string getName()      { return name; }
    string getPhone()     { return phone; }
    int    borrowCount()  { return (int)borrowedBookIds.size(); }

    void addBorrowedBook(int bookId) {
        borrowedBookIds.push_back(bookId);
    }

    void removeBorrowedBook(int bookId) {
        for (int i = 0; i < (int)borrowedBookIds.size(); i++) {
            if (borrowedBookIds[i] == bookId) {
                borrowedBookIds.erase(borrowedBookIds.begin() + i);
                return;
            }
        }
    }

    bool hasBorrowedBook(int bookId) {
        for (int i = 0; i < (int)borrowedBookIds.size(); i++)
            if (borrowedBookIds[i] == bookId)
                return true;
        return false;
    }

    void displayMember() {
        cout << "  " << left << setw(10) << memberId
                              << setw(25) << name
                              << setw(15) << phone
                              << borrowCount() << " book(s)\n";
    }

    void showBorrowedBooks() {
        if (borrowedBookIds.empty()) {
            cout << "  No books currently borrowed.\n";
            return;
        }
        cout << "  Borrowed Book IDs: ";
        for (int i = 0; i < (int)borrowedBookIds.size(); i++)
            cout << borrowedBookIds[i] << "  ";
        cout << "\n";
    }
};

// ─── Library class ────────────────────────────────────────────────────────────
class Library {
private:
    vector<Book>   books;
    vector<Member> members;
    int nextBookId   = 101;
    int nextMemberId = 201;

    int findBook(int bookId) {
        for (int i = 0; i < (int)books.size(); i++)
            if (books[i].getBookId() == bookId)
                return i;
        return -1;
    }

    int findMember(int memberId) {
        for (int i = 0; i < (int)members.size(); i++)
            if (members[i].getMemberId() == memberId)
                return i;
        return -1;
    }

    void printBookHeader() {
        cout << "  " << left << setw(6)  << "ID"
                              << setw(28) << "Title"
                              << setw(22) << "Author"
                              << setw(15) << "Genre"
                              << "Status\n";
        cout << "  " << string(78, '-') << "\n";
    }

public:

    // ── Book operations ───────────────────────────────────────────────────────

    void addBook() {
        string title, author, genre;
        cout << "\n  === Add New Book ===\n";
        cout << "  Enter Title  : ";
        cin.ignore();
        getline(cin, title);
        cout << "  Enter Author : ";
        getline(cin, author);
        cout << "  Enter Genre  : ";
        getline(cin, genre);

        books.push_back(Book(nextBookId, title, author, genre));
        cout << "  Book added! Book ID: " << nextBookId << "\n";
        nextBookId++;
    }

    void displayAllBooks() {
        if (books.empty()) {
            cout << "\n  No books found.\n";
            return;
        }
        cout << "\n  === All Books ===\n";
        printBookHeader();
        for (int i = 0; i < (int)books.size(); i++)
            books[i].displayBook();
        cout << "\n  Total Books: " << books.size() << "\n";
    }

    void searchBook() {
        int choice;
        cout << "\n  Search by:\n";
        cout << "  1. Title\n";
        cout << "  2. Author\n";
        cout << "  Choice: ";
        cin >> choice;
        cin.ignore();

        string keyword;
        cout << "  Enter keyword: ";
        getline(cin, keyword);

        // convert keyword to lowercase for case-insensitive search
        string lowerKey = keyword;
        for (int i = 0; i < (int)lowerKey.size(); i++)
            lowerKey[i] = tolower(lowerKey[i]);

        bool found = false;
        cout << "\n  --- Search Results ---\n";
        printBookHeader();

        for (int i = 0; i < (int)books.size(); i++) {
            string field = (choice == 1) ? books[i].getTitle() : books[i].getAuthor();
            string lowerField = field;
            for (int j = 0; j < (int)lowerField.size(); j++)
                lowerField[j] = tolower(lowerField[j]);

            if (lowerField.find(lowerKey) != string::npos) {
                books[i].displayBook();
                found = true;
            }
        }

        if (!found)
            cout << "  No matching books found.\n";
    }

    // ── Member operations ─────────────────────────────────────────────────────

    void addMember() {
        string name, phone;
        cout << "\n  === Add New Member ===\n";
        cout << "  Enter Name  : ";
        cin.ignore();
        getline(cin, name);
        cout << "  Enter Phone : ";
        getline(cin, phone);

        members.push_back(Member(nextMemberId, name, phone));
        cout << "  Member added! Member ID: " << nextMemberId << "\n";
        nextMemberId++;
    }

    void displayAllMembers() {
        if (members.empty()) {
            cout << "\n  No members found.\n";
            return;
        }
        cout << "\n  === All Members ===\n";
        cout << "  " << left << setw(10) << "ID"
                              << setw(25) << "Name"
                              << setw(15) << "Phone"
                              << "Borrowed\n";
        cout << "  " << string(58, '-') << "\n";
        for (int i = 0; i < (int)members.size(); i++)
            members[i].displayMember();
        cout << "\n  Total Members: " << members.size() << "\n";
    }

    // ── Issue & Return ────────────────────────────────────────────────────────

    void issueBook() {
        int memberId, bookId;
        cout << "\n  === Issue Book ===\n";
        cout << "  Enter Member ID : ";
        cin >> memberId;
        cout << "  Enter Book ID   : ";
        cin >> bookId;

        int mIdx = findMember(memberId);
        if (mIdx == -1) {
            cout << "  Member not found!\n";
            return;
        }

        int bIdx = findBook(bookId);
        if (bIdx == -1) {
            cout << "  Book not found!\n";
            return;
        }

        if (books[bIdx].getIsIssued()) {
            cout << "  Book is already issued to Member ID: " << books[bIdx].getIssuedTo() << "\n";
            return;
        }

        if (members[mIdx].borrowCount() >= 3) {
            cout << "  Member has already borrowed 3 books (maximum limit).\n";
            return;
        }

        books[bIdx].issueBook(memberId);
        members[mIdx].addBorrowedBook(bookId);

        cout << "  Book \"" << books[bIdx].getTitle() << "\" issued to "
             << members[mIdx].getName() << " successfully!\n";
    }

    void returnBook() {
        int memberId, bookId;
        cout << "\n  === Return Book ===\n";
        cout << "  Enter Member ID : ";
        cin >> memberId;
        cout << "  Enter Book ID   : ";
        cin >> bookId;

        int mIdx = findMember(memberId);
        if (mIdx == -1) {
            cout << "  Member not found!\n";
            return;
        }

        int bIdx = findBook(bookId);
        if (bIdx == -1) {
            cout << "  Book not found!\n";
            return;
        }

        if (!members[mIdx].hasBorrowedBook(bookId)) {
            cout << "  This member has not borrowed this book.\n";
            return;
        }

        books[bIdx].returnBook();
        members[mIdx].removeBorrowedBook(bookId);

        cout << "  Book \"" << books[bIdx].getTitle() << "\" returned successfully!\n";
    }

    void memberBorrowedBooks() {
        int memberId;
        cout << "\n  Enter Member ID: ";
        cin >> memberId;

        int mIdx = findMember(memberId);
        if (mIdx == -1) {
            cout << "  Member not found!\n";
            return;
        }

        cout << "\n  Member  : " << members[mIdx].getName() << "\n";
        members[mIdx].showBorrowedBooks();
    }
};

// ─── Menus ────────────────────────────────────────────────────────────────────

void bookMenu(Library& lib) {
    int choice;
    do {
        cout << "\n  ----- Book Menu -----\n";
        cout << "  1. Add Book\n";
        cout << "  2. Display All Books\n";
        cout << "  3. Search Book\n";
        cout << "  0. Back\n";
        cout << "  Choice: ";
        cin >> choice;
        switch (choice) {
            case 1: lib.addBook();         break;
            case 2: lib.displayAllBooks(); break;
            case 3: lib.searchBook();      break;
            case 0: break;
            default: cout << "  Invalid choice!\n";
        }
    } while (choice != 0);
}

void memberMenu(Library& lib) {
    int choice;
    do {
        cout << "\n  ----- Member Menu -----\n";
        cout << "  1. Add Member\n";
        cout << "  2. Display All Members\n";
        cout << "  3. View Borrowed Books\n";
        cout << "  0. Back\n";
        cout << "  Choice: ";
        cin >> choice;
        switch (choice) {
            case 1: lib.addMember();            break;
            case 2: lib.displayAllMembers();    break;
            case 3: lib.memberBorrowedBooks();  break;
            case 0: break;
            default: cout << "  Invalid choice!\n";
        }
    } while (choice != 0);
}

void borrowMenu(Library& lib) {
    int choice;
    do {
        cout << "\n  ----- Borrow / Return Menu -----\n";
        cout << "  1. Issue Book\n";
        cout << "  2. Return Book\n";
        cout << "  0. Back\n";
        cout << "  Choice: ";
        cin >> choice;
        switch (choice) {
            case 1: lib.issueBook();   break;
            case 2: lib.returnBook();  break;
            case 0: break;
            default: cout << "  Invalid choice!\n";
        }
    } while (choice != 0);
}

// ─── Main ─────────────────────────────────────────────────────────────────────
int main() {
    Library lib;
    int choice;

    do {
        cout << "\n  =====================================\n";
        cout << "      LIBRARY MANAGEMENT SYSTEM\n";
        cout << "  =====================================\n";
        cout << "  1. Book Management\n";
        cout << "  2. Member Management\n";
        cout << "  3. Issue / Return Book\n";
        cout << "  0. Exit\n";
        cout << "  Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: bookMenu(lib);   break;
            case 2: memberMenu(lib); break;
            case 3: borrowMenu(lib); break;
            case 0: cout << "\n  Goodbye!\n\n"; break;
            default: cout << "  Invalid choice!\n";
        }
    } while (choice != 0);

    return 0;
}
