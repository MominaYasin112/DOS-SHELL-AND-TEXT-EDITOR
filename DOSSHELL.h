#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <queue>
#include <sstream>
#include <algorithm>
#include <ctime>
#include <windows.h>
#include <conio.h>
#include "Line.h"
#include "TreeNode.h"
#include "Document.h"
using namespace std;
struct PrintJob
{
    string filename;
    int timeLeft;
    int priority;

    PrintJob(string f, int t, int p = 0) : filename(f), timeLeft(t), priority(p) {}
};

bool comparePriority(PrintJob* a, PrintJob* b)
{
    return a->priority > b->priority;
}

class DOSShell {
private:
    Node* root;
    Node* current_dir;
    string prompt;
    queue<PrintJob*> printQueue;
    vector<PrintJob*> priorityQueue;
    string getCurrentPath() 
    {
        if (current_dir == root)
        {
            return "V:\\";
        } 
        string path;
        Node* temp = current_dir;
        while (temp != root) 
        {
            path = "\\" + temp->name + path;
            temp = temp->parent;
        }
        return "V:" + path;
    }

    void update_prompt() 
    {
        prompt = getCurrentPath() + ">";
    }

    Node* findChild(Node* node, const string& name)
    {
        for (auto child : node->children) 
        {
            if (child->name == name) 
            {
                return child;
            } 
        }
        return nullptr;
    }
    Node* searchFile(Node* node, const string& name) 
    {
        if (node->name == name)
        {
            return node;
        }
        for (auto child : node->children) 
        {
            Node* result = searchFile(child, name);
            if (result)
            {
                return result;
            }
        }
        return nullptr;
    }
    void print_tree(Node* node, int depth = 0)
    {
        for (int i = 0; i < depth; i++)
        {
            cout << "  ";
        }
        cout << node->name << (node->is_directory ? "/" : "") << endl;
        for (auto child : node->children)
        {
            print_tree(child, depth + 1);
        }
    }

public:
    DOSShell() 
    {
        root = new Node("V:", true);
        current_dir = root;
        prompt = "V:\\>";
        system("cls");
        cout << "DOS SHELL By Momina Yasin-Bscs24130"<<endl;
    }

    void attrib(const string& filename) 
    {
        Node* file = findChild(current_dir, filename);
        if (!file || file->is_directory)
        {
            cout <<"No such file exist"<<endl;
            return;
        }
        cout << "File: " << file->name << endl;
        cout << "Size: " << file->num_of_char << " character"<<endl;
        cout << "Lines: " << file->num_of_lines << endl;
        cout << "Priority: " << file->priority << endl;
        cout << "Print Time: " << file->print_time << " seconds"<<endl;
    }

    void cd(const string& path) 
    {
        if (path == "." || path.empty()) 
        {
            cout << getCurrentPath() << endl;
        }
        else if (path == "..") 
        {
            if (current_dir->parent) 
            {
                current_dir = current_dir->parent;
                update_prompt();
            }
        }
        else if (path == "\\" || path == "/") 
        {
            current_dir = root;
            update_prompt();
        }
        else 
        {
            Node* target = findChild(current_dir, path);
            if (target && target->is_directory) 
            {
                current_dir = target;
                update_prompt();
            }
            else 
            {
                cout << "Wrong Directory"<<endl;
            }
        }
    }

    void convert(const string& oldie, const string& new_one)
    {
        int count = 0;
        for (auto child : current_dir->children) 
        {
            if (!child->is_directory) 
            {
                size_t pos = child->name.rfind(oldie);
                if (pos != string::npos && pos == child->name.length() - oldie.length())
                {
                    child->name.replace(pos, oldie.length(), new_one);
                    count++;
                }
            }
        }
        cout << "Converted " << count << " files"<<endl;
    }

    void copy(const string& filename, const string& destination) 
    {
        Node* file = findChild(current_dir, filename);
        if (!file || file->is_directory)
        {
            cout << "File not found!\n";
            return;
        }
        Node* destination_dir = (destination == ".") ? current_dir : findChild(current_dir, destination);
        if (!destination_dir || !destination_dir->is_directory)
        {
            cout << "wrong destination"<<endl;
            return;
        }
        Node* newFile = new Node(file->name, false, destination_dir);
        newFile->content = file->content;
        newFile->num_of_char = file->num_of_char;
        newFile->num_of_lines = file->num_of_lines;
        newFile->priority = file->priority;
        newFile->print_time = file->print_time;
        destination_dir->children.push_back(newFile);
        cout << "Successss copied"<<endl;
    }
    void create(const string& filename) 
    {
        if (findChild(current_dir, filename)) 
        {
            cout << "File already exists"<<endl;
            return;
        }
        Node* file = new Node(filename, false, current_dir);
        cout << "Enter content (Ctrl+Z to finish):"<<endl;
        string content, line;
        while (getline(cin, line))
        {
            content += line + "\n";
        }
        cin.clear();
        file->content = content;
        file->num_of_char = content.length();
        file->num_of_lines = count(content.begin(), content.end(), '\n');
        cout << "Enter the Priority of file between 1 to 10: ";
        cin >> file->priority;
        cout << "Enter Print time in seconds: ";
        cin >> file->print_time;
        cin.ignore();
        current_dir->children.push_back(file);
        cout << "File created successfully"<<endl;
    }
    void del(const string& filename) 
    {
        for (auto it = current_dir->children.begin(); it != current_dir->children.end(); ++it) 
        {
            if ((*it)->name == filename && !(*it)->is_directory) 
            {
                delete* it;
                current_dir->children.erase(it);
                cout << "File deleted successfully"<<endl;
                return;
            }
        }
        cout << "File not found please try again"<<endl;
    }

    void dir() 
    {
        cout << "Directory of " << getCurrentPath() <<endl<<endl;
        int files = 0, directory = 0;
        for (auto child : current_dir->children)
        {
            cout << (child->is_directory ? "<DIR>  " : "<FILE> ") << child->name << endl;
            child->is_directory ? directory++ : files++;
        }
        cout <<endl<< files << " total Files , " << directory << "total Dirs"<<endl;
    }

    void edit(const string& filename) 
    {
        Node* file = findChild(current_dir, filename);
        if (!file || file->is_directory) 
        {
            cout << "File not found please try again"<<endl;
            return;
        }

        Document doc(filename);
        doc.loadFromString(file->content, 0, 0);

        bool editing = true;
        while (editing) 
        {
            system("cls");
            cout << "EDITING: " << filename << " | Ctrl+S:Save | Ctrl+Q:Quit"<<endl<<endl;

            for (size_t i = 0; i < doc.lines.size(); i++) 
            {
                cout << (i == doc.cursor_row ? "> " : "  ") << doc.lines[i]->toString() << endl;
            }
            cout <<endl<<"Line " << doc.cursor_row + 1 << ", Col " << doc.cursor_col + 1;

            if (_kbhit())
            {
                int ch = _getch();
                if (ch == 19) 
                {
                    file->content = doc.getAllText();
                    file->num_of_char = file->content.length();
                    file->num_of_lines = doc.lines.size();
                    cout << endl;
                    cout << "Saved!";
                    Sleep(500);
                }
                else if (ch == 17) 
                {
                    editing = false;
                }
                else if (ch == 224) 
                {
                    ch = _getch();
                    if (ch == 72 && doc.cursor_row > 0) 
                    {
                        doc.cursor_row--;
                        doc.cursor_col = min(doc.cursor_col, doc.lines[doc.cursor_row]->size);
                    }
                    else if (ch == 80 && doc.cursor_row < (int)doc.lines.size() - 1)
                    {
                        doc.cursor_row++;
                        doc.cursor_col = min(doc.cursor_col, doc.lines[doc.cursor_row]->size);
                    }
                    else if (ch == 75 && doc.cursor_col > 0) 
                    {
                        doc.cursor_col--;
                    }
                    else if (ch == 77 && doc.cursor_col < doc.lines[doc.cursor_row]->size) 
                    {
                        doc.cursor_col++;
                    }
                }
                else if (ch == 13) 
                {
                    Line* curr = doc.lines[doc.cursor_row];
                    Line* newLine = new Line();
                    for (int i = curr->size - 1; i >= doc.cursor_col; i--) 
                    {
                        newLine->insertChar(curr->getChar(i), 0);
                        curr->deleteChar(i);
                    }
                    doc.lines.insert(doc.lines.begin() + doc.cursor_row + 1, newLine);
                    doc.cursor_row++;
                    doc.cursor_col = 0;
                }
                else if (ch == 8)
                {
                    if (doc.cursor_col > 0)
                    {
                        doc.lines[doc.cursor_row]->deleteChar(doc.cursor_col - 1);
                        doc.cursor_col--;
                    }
                    else if (doc.cursor_row > 0) 
                    {
                        Line* curr = doc.lines[doc.cursor_row];
                        Line* prev = doc.lines[doc.cursor_row - 1];
                        doc.cursor_col = prev->size;
                        for (int i = 0; i < curr->size; i++)
                        {
                            prev->insertChar(curr->getChar(i), prev->size);
                        }
                        doc.lines.erase(doc.lines.begin() + doc.cursor_row);
                        delete curr;
                        doc.cursor_row--;
                    }
                }
                else if (ch >= 32 && ch <= 126) 
                {
                    doc.lines[doc.cursor_row]->insertChar(ch, doc.cursor_col);
                    doc.cursor_col++;
                }
            }
            Sleep(50);
        }
        system("cls");
    }

    void find(const string& name) 
    {
        Node* found = searchFile(current_dir, name);
        if (found) 
        {
            cout << "Found: " << name << " [" << (found->is_directory ? "Directory" : "File") << "]"<<endl;
        }
        else 
        {
            cout << "Not found"<<endl;
        }
    }

    void findf(const string& filename, const string& text) 
    {
        Node* file = findChild(current_dir, filename);
        if (!file || file->is_directory)
        {
            cout << "File not found"<<endl;
            return;
        }
        if (file->content.find(text) != string::npos)
        {
            cout << "Found '" << text << "' in " << filename << endl;
        }
        else
        {
            cout << "Not found"<<endl;
        }
    }
    void findstr(const string& text)
    {
        cout << "Files containing '" << text << "':"<<endl;
        bool found = false;
        for (auto child : current_dir->children) 
        {
            if (!child->is_directory && child->content.find(text) != string::npos) 
            {
                cout << "  " << child->name << endl;
                found = true;
            }
        }
        if (!found) 
            cout << "  None"<<endl;
    }

    void format() 
    {
        cout << "Delete all files in current directory? (y/n): ";
        char c;
        cin >> c;
        cin.ignore();
        if (c == 'y' || c == 'Y')
        {
            for (auto child : current_dir->children) 
                delete child;
            current_dir->children.clear();
            cout << "Directory formatted!"<<endl;
        }
    }
    void help() {
        cout << endl << "COMMANDS:" << endl;
        cout << "ATTRIB <file>     - File attributes" << endl;
        cout << "CD <dir>          - Change directory" << endl;
        cout << "CONVERT <t1> <t2> - Convert extensions" << endl;
        cout << "COPY <f> <dest>   - Copy file" << endl;
        cout << "CREATE <file>     - Create file" << endl;
        cout << "DEL <file>        - Delete file" << endl;
        cout << "DIR               - List directory" << endl;
        cout << "EDIT <file>       - Edit file" << endl;
        cout << "FIND <name>       - Find file/dir" << endl;
        cout << "FINDF <f> <text>  - Find text in file" << endl;
        cout << "FINDSTR <text>    - Find text in all" << endl;
        cout << "FORMAT            - Format directory" << endl;
        cout << "HELP              - Show commands" << endl;
        cout << "MKDIR <dir>       - Create directory" << endl;
        cout << "MOVE <f> <dest>   - Move file" << endl;
        cout << "PRINT <file>      - Add to queue" << endl;
        cout << "PPRINT <file>     - Add to priority" << endl;
        cout << "QUEUE             - Show queue" << endl;
        cout << "PQUEUE            - Show priority" << endl;
        cout << "PWD               - Current path" << endl;
        cout << "RENAME <old> <new>- Rename" << endl;
        cout << "RMDIR <dir>       - Remove directory" << endl;
        cout << "TREE              - Show tree" << endl;
        cout << "VER               - Version" << endl;
        cout << "EXIT              - Exit" << endl;
    }
    void mkdir(const string& name)
    {
        if (findChild(current_dir, name)) 
        {
            cout << "Already exists"<<endl;
            return;
        }
        current_dir->children.push_back(new Node(name, true, current_dir));
        cout << "Directory created"<<endl;
    }
    void move(const string& filename, const string& dest) 
    {
        Node* file = findChild(current_dir, filename);
        Node* destDir = findChild(current_dir, dest);
        if (!file || file->is_directory) 
        {
            cout << "File not found"<<endl;
            return;
        }
        if (!destDir || !destDir->is_directory) 
        {
            cout << "Invalid destination"<<endl;
            return;
        }
        current_dir->children.erase(remove(current_dir->children.begin(), current_dir->children.end(), file), current_dir->children.end());
        file->parent = destDir;
        destDir->children.push_back(file);
        cout << "File moved"<<endl;
    }

    void print(const string& filename) 
    {
        Node* file = findChild(current_dir, filename);
        if (!file || file->is_directory)
        {
            cout << "File not found"<<endl;
            return;
        }
        printQueue.push(new PrintJob(filename, file->print_time > 0 ? file->print_time : 10));
        cout << "Added to queue"<<endl;
    }
    void pprint(const string& filename) 
    {
        Node* file = findChild(current_dir, filename);
        if (!file || file->is_directory)
        {
            cout << "File not found"<<endl;
            return;
        }
        priorityQueue.push_back(new PrintJob(filename, file->print_time > 0 ? file->print_time : 10, file->priority));
        sort(priorityQueue.begin(), priorityQueue.end(), comparePriority);
        cout << "Added to priority queue"<<endl;
    }
    void showQueue()
    {
        if (printQueue.empty())
        {
            cout << "Queue empty"<<endl;
            return;
        }
        cout <<endl<<"Print Queue:"<<endl;
        queue<PrintJob*> temp = printQueue;
        int i = 1;
        while (!temp.empty())
        {
            cout << i++ << ". " << temp.front()->filename << " [" << temp.front()->timeLeft << "s]"<<endl;
            temp.pop();
        }
    }

    void showPQueue() 
    {
        if (priorityQueue.empty())
        {
            cout << "Priority queue empty"<<endl;
            return;
        }
        cout <<endl<<"Priority Queue:"<<endl;
        for (size_t i = 0; i < priorityQueue.size(); i++)
        {
            cout << i + 1 << ". " << priorityQueue[i]->filename << " [P:" << priorityQueue[i]->priority << ", T:" << priorityQueue[i]->timeLeft << "s]"<<endl;
        }
    }

    void rename(const string& oldName, const string& newName) 
    {
        Node* node = findChild(current_dir, oldName);
        if (!node) 
        {
            cout << "Not found please try again"<<endl;
            return;
        }
        node->name = newName;
        cout << "File Renamed"<<endl;
    }

    void rmdir(const string& name)
    {
        for (auto it = current_dir->children.begin(); it != current_dir->children.end(); ++it) 
        {
            if ((*it)->name == name && (*it)->is_directory) 
            {
                if (!(*it)->children.empty())
                {
                    cout << "Directory not empty"<<endl;
                    return;
                }
                delete* it;
                current_dir->children.erase(it);
                cout << "Directory removed"<<endl;
                return;
            }
        }
        cout << "Directory not found"<<endl;
    }

    void run() 
    {
        string command;
        while (true) 
        {
            cout << prompt << " ";
            getline(cin, command);

            stringstream ss(command);
            string cmd, arg1, arg2;
            ss >> cmd >> arg1 >> arg2;
            transform(cmd.begin(), cmd.end(), cmd.begin(), ::toupper);
            if (cmd == "EXIT") {
                break;
            }
            else if (cmd == "VER")
            {
                cout << "DOS Shell v1.0" << endl;
            }
            else if (cmd == "HELP")
            {
                help();
            }
            else if (cmd == "ATTRIB")
            {
                attrib(arg1);
            }
            else if (cmd == "CD")
            {
                cd(arg1);
            }
            else if (cmd == "CONVERT")
            {
                convert(arg1, arg2);
            }
            else if (cmd == "COPY")
            {
                copy(arg1, arg2);
            }
            else if (cmd == "CREATE")
            {
                create(arg1);
            }
            else if (cmd == "DEL") 
            {
                del(arg1);
            }
            else if (cmd == "DIR") 
            {
                dir();
            }
            else if (cmd == "EDIT") 
            {
                edit(arg1);
            }
            else if (cmd == "FIND")
            {
                find(arg1);
            }
            else if (cmd == "FINDF") 
            {
                findf(arg1, arg2);
            }
            else if (cmd == "FINDSTR")
            {
                findstr(arg1);
            }
            else if (cmd == "FORMAT")
            {
                format();
            }
            else if (cmd == "MKDIR")
            {
                mkdir(arg1);
            }
            else if (cmd == "MOVE") 
            {
                move(arg1, arg2);
            }
            else if (cmd == "PRINT")
            {
                print(arg1);
            }
            else if (cmd == "PPRINT")
            {
                pprint(arg1);
            }
            else if (cmd == "QUEUE") 
            {
                showQueue();
            }
            else if (cmd == "PQUEUE")
            {
                showPQueue();
            }
            else if (cmd == "PWD") 
            {
                cout << getCurrentPath() << endl;
            }
            else if (cmd == "RENAME")
            {
                rename(arg1, arg2);
            }
            else if (cmd == "RMDIR") 
            {
                rmdir(arg1);
            }
            else if (cmd == "TREE") 
            {
                print_tree(root);
            }
            else {
                cout << "Unknown command. Type HELP." << endl;
            }
        }
    }
    ~DOSShell() 
    {
        delete root;
        while (!printQueue.empty())
        {
            delete printQueue.front();
            printQueue.pop();
        }
        for (auto job : priorityQueue)
        {
            delete job;
        }
    }
};