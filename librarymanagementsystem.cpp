#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdio>

using namespace std;

class Book
{
    int bookID;
    char title[50];
    char author[50];
    int issued;

public:

    void addBook()
    {
        cout << "\nEnter Book ID: ";
        cin >> bookID;

        cin.ignore();

        cout << "Enter Book Title: ";
        cin.getline(title, 50);

        cout << "Enter Author Name: ";
        cin.getline(author, 50);

        issued = 0;
    }

    void showBook()
    {
        cout << "\nBook ID : " << bookID;
        cout << "\nTitle : " << title;
        cout << "\nAuthor : " << author;

        if(issued == 0)
            cout << "\nStatus : Available";
        else
            cout << "\nStatus : Issued";

        cout << endl;
    }

    int getBookID()
    {
        return bookID;
    }

    char* getTitle()
    {
        return title;
    }

    char* getAuthor()
    {
        return author;
    }

    int getIssuedStatus()
    {
        return issued;
    }

    void issueBook()
    {
        issued = 1;
    }

    void returnBook()
    {
        issued = 0;
    }
};

void addNewBook()
{
    Book b;

    ofstream file;

    file.open("library.dat", ios::binary | ios::app);

    if(!file)
    {
        cout << "\nFile Error!";
        return;
    }

    b.addBook();

    file.write((char*)&b, sizeof(b));

    file.close();

    cout << "\nBook Added Successfully!\n";
}

void displayBooks()
{
    Book b;

    ifstream file;

    file.open("library.dat", ios::binary);

    if(!file)
    {
        cout << "\nNo Records Found!";
        return;
    }

    cout << "\n--- Library Books ---\n";

    while(file.read((char*)&b, sizeof(b)))
    {
        b.showBook();
        cout << "----------------------\n";
    }

    file.close();
}

void searchByTitle()
{
    Book b;

    ifstream file;

    char searchTitle[50];
    bool found = false;

    file.open("library.dat", ios::binary);

    cout << "\nEnter Book Title: ";
    cin.ignore();
    cin.getline(searchTitle, 50);

    while(file.read((char*)&b, sizeof(b)))
    {
        if(strcmp(b.getTitle(), searchTitle) == 0)
        {
            b.showBook();
            found = true;
        }
    }

    if(!found)
    {
        cout << "\nBook Not Found!";
    }

    file.close();
}

void searchByAuthor()
{
    Book b;

    ifstream file;

    char searchAuthor[50];
    bool found = false;

    file.open("library.dat", ios::binary);

    cout << "\nEnter Author Name: ";
    cin.ignore();
    cin.getline(searchAuthor, 50);

    while(file.read((char*)&b, sizeof(b)))
    {
        if(strcmp(b.getAuthor(), searchAuthor) == 0)
        {
            b.showBook();
            found = true;
        }
    }

    if(!found)
    {
        cout << "\nAuthor Not Found!";
    }

    file.close();
}

void issueBook()
{
    Book b;

    fstream file;

    int id;
    bool found = false;

    file.open("library.dat", ios::binary | ios::in | ios::out);

    cout << "\nEnter Book ID to Issue: ";
    cin >> id;

    while(file.read((char*)&b, sizeof(b)))
    {
        if(b.getBookID() == id)
        {
            if(b.getIssuedStatus() == 0)
            {
                b.issueBook();

                int pos = -1 * sizeof(b);

                file.seekp(pos, ios::cur);

                file.write((char*)&b, sizeof(b));

                cout << "\nBook Issued Successfully!";
            }
            else
            {
                cout << "\nBook Already Issued!";
            }

            found = true;
            break;
        }
    }

    if(!found)
    {
        cout << "\nBook Not Found!";
    }

    file.close();
}

void returnBook()
{
    Book b;

    fstream file;

    int id;
    bool found = false;

    file.open("library.dat", ios::binary | ios::in | ios::out);

    cout << "\nEnter Book ID to Return: ";
    cin >> id;

    while(file.read((char*)&b, sizeof(b)))
    {
        if(b.getBookID() == id)
        {
            if(b.getIssuedStatus() == 1)
            {
                b.returnBook();

                int pos = -1 * sizeof(b);

                file.seekp(pos, ios::cur);

                file.write((char*)&b, sizeof(b));

                cout << "\nBook Returned Successfully!";
            }
            else
            {
                cout << "\nBook Was Not Issued!";
            }

            found = true;
            break;
        }
    }

    if(!found)
    {
        cout << "\nBook Not Found!";
    }

    file.close();
}

int main()
{
    int choice;

    do
    {
        cout << "\n===== Library Management System =====";
        cout << "\n1. Add Book";
        cout << "\n2. Display Books";
        cout << "\n3. Search by Title";
        cout << "\n4. Search by Author";
        cout << "\n5. Issue Book";
        cout << "\n6. Return Book";
        cout << "\n7. Exit";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                addNewBook();
                break;

            case 2:
                displayBooks();
                break;

            case 3:
                searchByTitle();
                break;

            case 4:
                searchByAuthor();
                break;

            case 5:
                issueBook();
                break;

            case 6:
                returnBook();
                break;

            case 7:
                cout << "\nExiting Program...";
                break;

            default:
                cout << "\nInvalid Choice!";
        }

    } while(choice != 7);

    return 0;
}
