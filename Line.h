#pragma once
#include<string>
#include<iostream>
using namespace std;
struct Letter
{
    char ch;
    Letter* next;
    Letter* prev;
    Letter(char c) : ch(c), next(nullptr), prev(nullptr) {}
};

class Line
{
public:
    Letter* head;
    Letter* tail;
    int size;
    Line() : head(nullptr), tail(nullptr), size(0) {}

    void insertChar(char c, int position)
    {
        Letter* new_letter = new Letter(c);
        if (!head) 
        {
            head = tail = new_letter;
        }
        else if (position == 0)
        {
            new_letter->next = head;
            head->prev = new_letter;
            head = new_letter;
        }
        else if (position >= size)
        {
            tail->next = new_letter;
            new_letter->prev = tail;
            tail = new_letter;
        }
        else 
        {
            Letter* curr = head;
            for (int i = 0; i < position; i++)
            {
                curr = curr->next;
            }
            new_letter->next = curr;
            new_letter->prev = curr->prev;
            if (curr->prev) curr->prev->next = new_letter;
            curr->prev = new_letter;
        }
        size++;
    }

    void deleteChar(int position) 
    {
        if (!head || position < 0 || position >= size)
            return;
        Letter* to_delete;
        if (position == 0)
        {
            to_delete = head;
            head = head->next;
            if (head) head->prev = nullptr;
            else tail = nullptr;
        }
        else
        {
            Letter* curr = head;
            for (int i = 0; i < position; i++)
            {
                curr = curr->next;
            }
            to_delete = curr;
            if (curr->prev) curr->prev->next = curr->next;
            if (curr->next) curr->next->prev = curr->prev;
            if (curr == tail) tail = curr->prev;
        }
        delete to_delete;
        size--;
    }

    string toString()
    {
        string result;
        Letter* curr = head;
        while (curr)
        {
            result += curr->ch;
            curr = curr->next;
        }
        return result;
    }

    void toUpper()
    {
        Letter* curr = head;
        while (curr) 
        {
            if (curr->ch >= 'a' && curr->ch <= 'z')
            {
                curr->ch = curr->ch - 32;
            }
            curr = curr->next;
        }
    }

    void toLower() 
    {
        Letter* curr = head;
        while (curr) 
        {
            if (curr->ch >= 'A' && curr->ch <= 'Z')
            {
                curr->ch = curr->ch + 32;
            }
            curr = curr->next;
        }
    }

    bool find(string word, bool is_sensitive)
    {
        string line = toString();
        if (!is_sensitive)
        {
            string lower_line;
            for (char c : line)
            {
                lower_line += (char)::tolower(c);
            }

            string lower_word;
            for (char c : word)
            {
                lower_word += (char)::tolower(c);
            }
            return lower_line.find(lower_word) != string::npos;
        }
        return line.find(word) != string::npos;
    }

    void replace(string old_word, string new_word)
    {
        string line = toString();
        size_t pos = line.find(old_word);
        if (pos != string::npos) 
        {
            line.replace(pos, old_word.length(), new_word);
            while (head) 
            {
                deleteChar(0);
            }
            for (char character : line)
            {
                insertChar(character, size);
            }
        }
    }
    char getChar(int position) 
    {
        Letter* curr = head;
        for (int i = 0; i < position; i++) 
            curr = curr->next;
        return curr->ch;
    }
    ~Line()
    {
        Letter* current = head;
        while (current)
        {
            Letter* next = current->next;
            delete current;
            current = next;
        }
    }
};