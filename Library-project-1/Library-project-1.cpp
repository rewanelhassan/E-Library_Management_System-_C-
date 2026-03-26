 

#include <iostream>
#include <string>
using namespace std;

 

const int LibrarySize = 100;
int numberOfBook = 5;
int idcount = 5;
 


 
int* Id = new int[LibrarySize] {4001,4002,4003,4004,4005 };
string* Titles = new string[LibrarySize]{ "book1","book2","book3","book4" ,"book5" };
string* Authors = new string[LibrarySize]{ "authors1","authors2", "author3", "author4", "author5" };
bool* Status = new bool[LibrarySize] { 1, 1, 0, 1, 0 };
 

//clear memory
void clear() {
    delete[] Id;
    delete[] Titles;
    delete[] Authors;
	delete[] Status;
}


//choices
int optionMenu() {
    system("cls");
    int choice;

    cout << "\nPlease choose one : \n";
    cout << "~~~~~~~\n";
    cout << " 1.Adding new book \n 2.Update existing book\n 3.Remove existing book \n 4.Borrow a book \n 5.Return a book \n 6.Display list of books \n 00.Leave \n";
    cout << "~~~~~~~\n";
    cout << "  Your choice:";
    cin >> choice;
    cout << "~~~~~~~\n";
    return choice;

}

 
//adding new book
void adding() {
    if (numberOfBook == LibrarySize) {
        // Is full
        cout << "Library is full!!" << endl;
    }
    else {
        Id[numberOfBook] = idcount + 4001;
        idcount++;

        Status[numberOfBook] = 1;

        cin.ignore();

        cout << "The ID of the new book : " << Id[numberOfBook];

        cout << "\nEnter the Title of the new book : ";
        getline(cin, Titles[numberOfBook]);

        cout << "Enter the Author of the new book : ";
        getline(cin, Authors[numberOfBook]);

        cout << "\nThe new book has been added successfully.\n\n";
        cout << "~~~~~~~\n\n\n";

        numberOfBook++;

    }

    
    
    
}
 
//display books
void displayOneBook(int i) {
    
    if (i == -1) {
        cout << "Book is Not Found!!!" << endl;
    }
    else {
        cout << "  Id: " << Id[i] << "\t ~~\t" <<
            "Titles: " << Titles[i] << "\t\t~~\t\t" << "Authors: " <<
            Authors[i] << "\t\t~~\t\t" << (Status[i] == 1 ? "Available" : "Not Available") << endl << endl;
    }
}
void displayAllBooks() {

    cout << "\t\t\t\t\t\t ~~~~ THE LIST OF BOOKS ~~~~\n" << endl<<endl;

    for (int i = 0; i < numberOfBook; i++) {
        displayOneBook(i);
    }

    cout << "\n\t\t\t\t\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\t\t\t\t\t\t\n";
    cout << "\nThe total number of books is " << numberOfBook;
    cout << "\n~~~~~~~\n";

   
}





//search by Id 
int search(int userId)  {
    for (int i = 0; i < numberOfBook; i++) {
        if (Id[i] == userId) {
            return i;
        }
    }
    return -1;

}

//update book 
void update(int id) {
 

    int temp= search(id);

    if (temp!=-1) {
        cin.ignore();

        cout << "Enter the updated Titles : ";
        getline(cin, Titles[temp]);

        cout << "Enter the updated Authors : ";
        getline(cin, Authors[temp]);

        cout << "\nThe book has been updated successfully.\n\n";
        cout << "~~~~~~~\n\n\n";

    }    
    else {
        cout << "\noops!Invalid Id" << endl;
        cout << "Try again ,Enter the ID : ";
        cin >> id;
        update(id);
    }
}

//remove
void remove(int id) {
 

    int temp = search(id);

    if (temp != -1) {
        for (int i = temp; i < numberOfBook - 1; i++) {
            Id[i] = Id[i + 1];
            Titles[i] = Titles[i + 1];
            Authors[i] = Authors[i + 1];
            Status[i] = Status[i + 1];
        }


        //idcount--;
        numberOfBook--;

        cout << "\nThe book has been removed successfully.\n\n";
        cout << "~~~~~~~\n\n\n";

    }
    else {
        cout << "\noops!Invalid Id" << endl;
        cout << "Try again ,Enter the ID : ";
        cin >> id;
        remove(id);
 
    }
}




//borrow
void borrow(int id) {

    int temp = search (id);

    if (temp != -1) {
        cin.ignore();

        for (int i = 0; i < numberOfBook; i++) {
            if (temp == i) {
                if (Status[i] == 1) {
                    cout << "\nThis book is Availble .\n";
                    cout << Titles[i]<<" is now yours.";
                    Status[i] = 0;
                }
                    
                else {
                    cout << "\nSorry,This book is not availble .\n";

                    cout << "Do you want to see the availble books ?\n";
                    cout << "1.YES \t\t\t 0.NO \n\n";

                    int num;
                    cout << "your choice : ";
                    cin >> num ;
                    cout << endl<<endl;
                    if (num == 1) {
                        for (int i = 0; i < numberOfBook; i++){
                            if (Status[i] == 1) {
                                cout << ".  Id: " << Id[i] << "\t\t" <<
                                    "Titles: " << Titles[i] << "\t\t" << "Authors: " <<
                                    Authors[i] << "\t\t" << endl << endl;
                            }
                        }
                        cout << "Enter the ID : ";
                        cin >> id;
                        borrow(id);    
                    }

                }
                    

            }
        }
        cout << "\n~~~~~~~\n\n\n";
    }
    else {
        cout << "\noops!Invalid Id" << endl;
        cout << "Try again ,Enter the ID : ";
        cin >> id;
        borrow(id);
    }
}


//Return
void Return(int id) {
    int temp = search(id);

    if (temp != -1) {
        cin.ignore();

        for (int i = 0; i < numberOfBook; i++) {
            if (temp == i) {
                if (Status[i] == 0) {
                    cout << "\nThe book has been returned successfully.\n";
                    cout << Titles[i] << " is now Available.";
                    Status[i] = 1;
                }

                else
                    cout << "\nThis book is already Available!!!";
            }
        }
        cout << "\n~~~~~~~\n\n\n";
    }
    else {
        cout << "\noops!Invalid Id" << endl;
        cout << "Try again ,Enter the ID : ";
        cin >> id;
        Return(id);
    }
}


//ask for id
int getBookId() {
    int id;
    cout << "Enter book Id: ";
    cin >> id;
    return id;
}


//start new page
void startNewPage(string pageName) {
    system("cls");
    cout << pageName << " Book" << endl << "~~~~~~~~~~~~~~~~~~~~" << endl;
}


//exit
bool exit(string name) {
    cout << "\t\t\t\t\t~~~~~~~ Thanks," << name << " for using E-LIBRARY ~~~~~~~~~~\n\n\n";
    return false;
}

//exit or back to menu
bool continueOrBack(string name) {
    cout << endl;
    cout << "1- Back TO Options Menu" << endl;
    cout << "0- Exit" << endl;
    int ch;
    cout << "Enter Your choice:";
    cin >> ch;
    if (ch == 0) {
        exit(name);
        return false;

    }
    return true;
}

//choices
bool choices( string name) {

    int choice;
    int id;
    bool check=1;

        cout << "\nPlease choose one : \n";
        cout << "~~~~~~~\n";
        cout << " 1.Adding new book \n 2.Update existing book\n 3.Remove existing book \n 4.Borrow a book \n 5.Return a book \n 6.Display list of books \n 00.Leave \n";
        cout << "~~~~~~~\n";
        cout << "  Your choice:";
        cin >> choice;
        cout << "~~~~~~~\n";
        switch (choice) {
        case 1:
            startNewPage("Adding");
            adding();
            check = continueOrBack(name);
            break;
        case 2:
            startNewPage("Updating");
            id = getBookId();
            update(id);
            check = continueOrBack(name);
            break;
        case 3:
            startNewPage("Removing");
            id = getBookId();
            remove(id);
            check = continueOrBack(name);
            break;
        case 4:
            startNewPage("Borrowing");
            id = getBookId();
            borrow(id);
            check = continueOrBack(name);
            break;
        case 5:
            startNewPage("Returning");
            id = getBookId();
            Return(id);
            check = continueOrBack(name);
            break;
        case 6:
            startNewPage("Displaying");
            displayAllBooks();
            check = continueOrBack(name);
            break;
        case 00:
            exit(name);
            return false;
            break;
        default:
            cout << "oops!,InvalId choice" << endl;
        }
        return check;
 

   

   

}


int main()
{





    string name;

    cout << "\n\t\t\t\t  \t ~~~~ WELCOME to E-library ~~~~" << endl << endl;
    cout << "Please Enter your name:";
    getline(cin, name);
    cout << "\nHello " << name << ", How can i help you!" << endl;

    bool running = true;
    do {
        running =choices(name);
        if (!running)
            break;

        system("cls");

    } while (running);

    clear();
    return 0;

}
