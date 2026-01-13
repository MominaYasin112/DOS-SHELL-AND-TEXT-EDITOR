#include <iostream>
#include <string>
#include "DOSShell.h"
#include "TextEditor.h"
using namespace std;

int main() 
{
    system("cls");
    cout << "---------------------------------------------" << endl;
    cout << "   DATA STRUCTURES PROJECT" << endl;
    cout << "   By: Momina Yasin - BSCS24130" << endl;
    cout << "---------------------------------------------" << endl;
    cout << endl;
    cout << "1. DOS Shell (Part 1)" << endl;
    cout << "2. Text Editor (Part 2)" << endl;
    cout << "3. Exit" << endl;
    cout << endl;
    cout << "Enter your choice: ";

    int choice;
    cin >> choice;
    cin.ignore();

    if (choice == 1) 
    {
        system("cls");
        DOSShell shell;
        shell.run();
    }
    else if (choice == 2) 
    {
        system("cls");
        cout << "Enter filename to edit: ";
        string filename;
        getline(cin, filename);

        system("cls");
        cout << "VIM EDITOR" << endl;
        cout << "Modes:" << endl;
        cout << "  Normal - Navigate with hjkl, dd to delete line, yy to copy, p to paste" << endl;
        cout << "  Insert - Press 'i' to enter, ESC to exit, type normally" << endl;
        cout << "  Command - Press ':' then type command (w=save, q=quit, wq=save and quit)" << endl;
        cout << endl;
        TextEditor editor(filename);
        editor.run();
    }
    else if (choice == 3)
    {
        cout << "Goodbye have a good day" << endl;
    }
    else
    {
        cout << "Invalid choice" << endl;
    }

    return 0;
}