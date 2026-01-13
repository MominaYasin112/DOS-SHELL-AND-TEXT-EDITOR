#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <windows.h>
#include <conio.h>
#include "Document.h"

using namespace std;
void gotoRowCol(int row_pos, int col_pos)
{
    COORD position;
    position.X = col_pos;
    position.Y = row_pos;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), position);
}

class TextEditor
{
private:
    Document* my_doc;
    int current_mode;
    bool is_running;
    bool show_line_nums;
    string copied_text;
    bool needs_refresh;

    void show_document()
    {
        system("cls");
        for (int i = 0; i < my_doc->lines.size(); i++)
        {
            if (show_line_nums)
            {
                printf("%4d ", i + 1);
            }

            string current_line = my_doc->lines[i]->toString();
            cout << current_line << endl;
        }
        cout << endl;
        if (current_mode == 0)
            cout << "Normal Mode  ";
        else if (current_mode == 1)
            cout << "Insert Mode  ";
        else
            cout << "Command Mode  ";

        cout << " | Line " << (my_doc->cursor_row + 1) << ", Col " << (my_doc->cursor_col + 1);
        cout << " | Press i for insert , : for command, ESC for normal" << endl;

        needs_refresh = false;
    }

    void normal_mode_handler()
    {
        if (_kbhit())
        {
            int key = _getch();
            needs_refresh = true;
            if (key == 'h' && my_doc->cursor_col > 0)
            {
                my_doc->cursor_col--;
            }
            else if (key == 'l' && my_doc->cursor_col < my_doc->lines[my_doc->cursor_row]->size)
            {
                my_doc->cursor_col++;
            }
            else if (key == 'j' && my_doc->cursor_row < (int)my_doc->lines.size() - 1)
            {
                my_doc->cursor_row++;
                if (my_doc->cursor_col > my_doc->lines[my_doc->cursor_row]->size)
                    my_doc->cursor_col = my_doc->lines[my_doc->cursor_row]->size;
            }
            else if (key == 'k' && my_doc->cursor_row > 0)
            {
                my_doc->cursor_row--;
                if (my_doc->cursor_col > my_doc->lines[my_doc->cursor_row]->size)
                    my_doc->cursor_col = my_doc->lines[my_doc->cursor_row]->size;
            }
            else if (key == 'd')
            {
                key = _getch();
                if (key == 'd')
                {
                    my_doc->saveState();
                    copied_text = my_doc->lines[my_doc->cursor_row]->toString();

                    if (my_doc->lines.size() > 1)
                    {
                        delete my_doc->lines[my_doc->cursor_row];
                        my_doc->lines.erase(my_doc->lines.begin() + my_doc->cursor_row);

                        if (my_doc->cursor_row >= my_doc->lines.size())
                        {
                            my_doc->cursor_row = my_doc->lines.size() - 1;
                        }
                    }
                    my_doc->cursor_col = 0;
                }
            }
            else if (key == 'x')
            {
                my_doc->saveState();
                if (my_doc->cursor_col < my_doc->lines[my_doc->cursor_row]->size)
                {
                    my_doc->lines[my_doc->cursor_row]->deleteChar(my_doc->cursor_col);
                }
            }
            else if (key == 'y')
            {
                key = _getch();
                if (key == 'y')
                {
                    copied_text = my_doc->lines[my_doc->cursor_row]->toString();
                }
            }
            else if (key == 'p')
            {
                my_doc->saveState();
                Line* new_line = new Line();

                for (int i = 0; i < copied_text.length(); i++)
                {
                    new_line->insertChar(copied_text[i], new_line->size);
                }

                my_doc->lines.insert(my_doc->lines.begin() + my_doc->cursor_row + 1, new_line);
                my_doc->cursor_row++;
            }
            else if (key == 'u')
            {
                my_doc->undo();
            }
            else if (key == 18)
            {
                my_doc->redo();
            }
            else if (key == 'i')
            {
                current_mode = 1;
                my_doc->saveState();
            }
            else if (key == ':')
            {
                current_mode = 2;
                command_mode_handler();
            }
            else
            {
                needs_refresh = false;
            }
        }
    }

    void insert_mode_handler()
    {
        if (_kbhit())
        {
            int key = _getch();
            needs_refresh = true;
            if (key == 27)
            {
                current_mode = 0;
            }
            else if (key == 9)
            {
                my_doc->saveState();
                for (int i = 0; i < 4; i++) {
                    my_doc->lines[my_doc->cursor_row]->insertChar(' ', my_doc->cursor_col);
                    my_doc->cursor_col++;
                }
            }
            else if (key == 3)
            {
                copied_text = my_doc->lines[my_doc->cursor_row]->toString();
            }
            else if (key == 24)
            {
                my_doc->saveState();
                copied_text = my_doc->lines[my_doc->cursor_row]->toString();
                if (my_doc->lines.size() > 1) {
                    delete my_doc->lines[my_doc->cursor_row];
                    my_doc->lines.erase(my_doc->lines.begin() + my_doc->cursor_row);
                    if (my_doc->cursor_row >= my_doc->lines.size())
                        my_doc->cursor_row = (int)my_doc->lines.size() - 1;
                }
            }
            else if (key == 224)
            {
                key = _getch();
                if (key == 72 && my_doc->cursor_row > 0)
                {
                    my_doc->cursor_row--;
                    if (my_doc->cursor_col > my_doc->lines[my_doc->cursor_row]->size)
                        my_doc->cursor_col = my_doc->lines[my_doc->cursor_row]->size;
                }
                else if (key == 80 && my_doc->cursor_row < (int)my_doc->lines.size() - 1)
                {
                    my_doc->cursor_row++;
                    if (my_doc->cursor_col > my_doc->lines[my_doc->cursor_row]->size)
                        my_doc->cursor_col = my_doc->lines[my_doc->cursor_row]->size;
                }
                else if (key == 75 && my_doc->cursor_col > 0)
                {
                    my_doc->cursor_col--;
                }
                else if (key == 77 && my_doc->cursor_col < my_doc->lines[my_doc->cursor_row]->size)
                {
                    my_doc->cursor_col++;
                }
            }
            else if (key == 13)
            {
                Line* current_line = my_doc->lines[my_doc->cursor_row];
                Line* new_line = new Line();
                for (int i = current_line->size - 1; i >= my_doc->cursor_col; i--)
                {
                    new_line->insertChar(current_line->getChar(i), 0);
                    current_line->deleteChar(i);
                }

                my_doc->lines.insert(my_doc->lines.begin() + my_doc->cursor_row + 1, new_line);
                my_doc->cursor_row++;
                my_doc->cursor_col = 0;
            }
            else if (key == 8)
            {
                if (my_doc->cursor_col > 0)
                {
                    my_doc->lines[my_doc->cursor_row]->deleteChar(my_doc->cursor_col - 1);
                    my_doc->cursor_col--;
                }
                else if (my_doc->cursor_row > 0)
                {
                    Line* current_line = my_doc->lines[my_doc->cursor_row];
                    Line* previous_line = my_doc->lines[my_doc->cursor_row - 1];
                    my_doc->cursor_col = previous_line->size;
                    for (int i = 0; i < current_line->size; i++)
                    {
                        previous_line->insertChar(current_line->getChar(i), previous_line->size);
                    }

                    my_doc->lines.erase(my_doc->lines.begin() + my_doc->cursor_row);
                    delete current_line;
                    my_doc->cursor_row--;
                }
            }
            else if (key == 19)
            {
                save_to_file();
            }
            else if (key >= 32 && key <= 126)
            {
                my_doc->lines[my_doc->cursor_row]->insertChar(key, my_doc->cursor_col);
                my_doc->cursor_col++;
            }
            else
            {
                needs_refresh = false;
            }
        }
    }

    void command_mode_handler()
    {
        gotoRowCol(23, 0);
        cout << ":";
        string user_command;
        getline(cin, user_command);
        if (user_command.empty())
        {
            current_mode = 0;
            needs_refresh = true;
            return;
        }
        if (user_command == "w")
        {
            save_to_file();
        }
        else if (user_command == "q")
        {
            is_running = false;
        }
        else if (user_command == "wq")
        {
            save_to_file();
            is_running = false;
        }
        else if (user_command == "q!")
        {
            is_running = false;
        }
        else if (user_command == "set number")
        {
            show_line_nums = true;
        }
        else if (user_command == "set nonumber")
        {
            show_line_nums = false;
        }
        else if (user_command == "upper")
        {
            my_doc->lines[my_doc->cursor_row]->toUpper();
        }
        else if (user_command == "lower")
        {
            my_doc->lines[my_doc->cursor_row]->toLower();
        }
        else if (user_command == "wordcount")
        {
            cout << "Total words: " << my_doc->wordCount() << endl;
            Sleep(1500);
        }
        else if (user_command == "avglen")
        {
            cout << "Average word length: " << my_doc->average_word_length() << endl;
            Sleep(1500);
        }
        else if (user_command.substr(0, 5) == "find ")
        {
            string search_word = user_command.substr(5);
            vector<pair<int, int>> results = my_doc->findWord(search_word, true);
            cout << "Found '" << search_word << "' at " << results.size() << " places:" << endl;
            for (int i = 0; i < results.size(); i++)
            {
                cout << "  Line " << (results[i].first + 1) << ", Col " << (results[i].second + 1) << endl;
            }
            Sleep(2000);
        }
        else if (user_command.substr(0, 8) == "replace ")
        {
            size_t space_pos = user_command.find(' ', 8);
            if (space_pos != string::npos)
            {
                string old_word = user_command.substr(8, space_pos - 8);
                string new_word = user_command.substr(space_pos + 1);
                my_doc->replaceAll(old_word, new_word);
                cout << "Replaced all occurrences of the word " << endl;
                Sleep(1000);
            }
        }
        else if (user_command.substr(0, 3) == "%s/")
        {
            size_t first_slash = user_command.find('/');
            size_t second_slash = user_command.find('/', first_slash + 1);
            size_t third_slash = user_command.find('/', second_slash + 1);
            if (first_slash != string::npos && second_slash != string::npos && third_slash != string::npos)
            {
                string old_word = user_command.substr(first_slash + 1, second_slash - first_slash - 1);
                string new_word = user_command.substr(second_slash + 1, third_slash - second_slash - 1);
                my_doc->replaceAll(old_word, new_word);
                cout << "Replaced all occurrences of this word" << endl;
                Sleep(1000);
            }
        }
        else
        {
            cout << "Unknown command: " << user_command << endl;
            Sleep(1000);
        }
        current_mode = 0;
        needs_refresh = true;
    }

    void save_to_file()
    {
        ofstream output_file(my_doc->filename.c_str());

        if (output_file.is_open())
        {
            for (int i = 0; i < my_doc->lines.size(); i++)
            {
                output_file << my_doc->lines[i]->toString();
                if (i < my_doc->lines.size() - 1)
                {
                    output_file << "\n";
                }
            }
            output_file.close();
            cout << "saved" << endl;
            Sleep(1000);
        }
        else
        {
            cout << "cannot save file" << endl;
            Sleep(1000);
        }
        needs_refresh = true;
    }

public:
    TextEditor(string file_name)
    {
        my_doc = new Document(file_name);
        current_mode = 0;
        is_running = true;
        show_line_nums = false;
        copied_text = "";
        needs_refresh = true;
        ifstream input_file(file_name.c_str());
        if (input_file.is_open())
        {
            string file_content = "";
            string temp_line;

            while (getline(input_file, temp_line))
            {
                file_content += temp_line + "\n";
            }
            input_file.close();

            if (!file_content.empty())
            {
                my_doc->loadFromString(file_content, 0, 0);
            }
        }
    }

    void run()
    {
        while (is_running)
        {
            if (needs_refresh)
            {
                show_document();
            }

            if (current_mode == 0)
            {
                normal_mode_handler();
            }
            else if (current_mode == 1)
            {
                insert_mode_handler();
            }

            Sleep(50);
        }
    }

    ~TextEditor()
    {
        delete my_doc;
    }
};