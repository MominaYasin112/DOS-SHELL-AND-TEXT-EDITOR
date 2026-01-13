#pragma once
#include <string>
#include <iostream>
#include <vector>
#include <sstream>
#include <fstream>
#include <algorithm>
#include <cctype>
#include <map>
#include <set>
#include "Line.h"
using namespace std;

const int MAX_HISTORY = 5;

class Document
{
public:
    vector<Line*> lines;
    int cursor_row, cursor_col;
    string filename;
    vector<pair<string, pair<int, int>>> undo_history;
    vector<pair<string, pair<int, int>>> redo_history;

    Document(string fname) : filename(fname), cursor_row(0), cursor_col(0)
    {
        lines.push_back(new Line());
    }

    void saveState()
    {
        string state = getAllText();
        undo_history.push_back(make_pair(state, make_pair(cursor_row, cursor_col)));
        if (undo_history.size() > MAX_HISTORY)
        {
            undo_history.erase(undo_history.begin());
        }
        redo_history.clear();
    }

    string getAllText()
    {
        string result;
        for (size_t i = 0; i < lines.size(); i++)
        {
            result += lines[i]->toString();
            if (i < lines.size() - 1)
                result += "\n";
        }
        return result;
    }

    void loadFromString(const string& text, int row, int col)
    {
        for (size_t i = 0; i < lines.size(); i++)
            delete lines[i];
        lines.clear();

        stringstream ss(text);
        string lineStr;

        while (getline(ss, lineStr))
        {
            Line* newLine = new Line();
            for (size_t i = 0; i < lineStr.length(); i++)
            {
                newLine->insertChar(lineStr[i], newLine->size);
            }
            lines.push_back(newLine);
        }
        if (lines.empty())
            lines.push_back(new Line());

        cursor_row = min(row, (int)lines.size() - 1);
        cursor_col = min(col, lines[cursor_row]->size);
    }

    void undo()
    {
        if (undo_history.empty()) return;

        redo_history.push_back(make_pair(getAllText(), make_pair(cursor_row, cursor_col)));
        if (redo_history.size() > MAX_HISTORY) {
            redo_history.erase(redo_history.begin());
        }

        pair<string, pair<int, int>> state = undo_history.back();
        undo_history.pop_back();
        loadFromString(state.first, state.second.first, state.second.second);
    }

    void redo()
    {
        if (redo_history.empty()) return;

        undo_history.push_back(make_pair(getAllText(), make_pair(cursor_row, cursor_col)));
        pair<string, pair<int, int>> state = redo_history.back();
        redo_history.pop_back();
        loadFromString(state.first, state.second.first, state.second.second);
    }

    void toUpperCurrentWord() {
        string line = lines[cursor_row]->toString();
        int start = cursor_col;
        int end = cursor_col;

        while (start > 0 && isalnum(line[start - 1]))
            start--;
        while (end < (int)line.length() && isalnum(line[end]))
            end++;

        saveState();
        for (int i = start; i < end; i++)
        {
            if (islower(line[i])) {
                lines[cursor_row]->deleteChar(start);
                lines[cursor_row]->insertChar(toupper(line[i]), start);
            }
        }
    }

    void toLowerCurrentWord() {
        string line = lines[cursor_row]->toString();
        int start = cursor_col;
        int end = cursor_col;

        while (start > 0 && isalnum(line[start - 1]))
            start--;
        while (end < (int)line.length() && isalnum(line[end]))
            end++;

        saveState();
        for (int i = start; i < end; i++) {
            if (isupper(line[i])) {
                lines[cursor_row]->deleteChar(start);
                lines[cursor_row]->insertChar(tolower(line[i]), start);
            }
        }
    }

    vector<pair<int, int>> findWord(string word, bool caseSensitive)
    {
        vector<pair<int, int>> positions;

        for (size_t i = 0; i < lines.size(); i++) {
            string line = lines[i]->toString();
            string searchLine = line;
            string searchWord = word;

            if (!caseSensitive) {
                transform(searchLine.begin(), searchLine.end(), searchLine.begin(), ::tolower);
                transform(searchWord.begin(), searchWord.end(), searchWord.begin(), ::tolower);
            }

            size_t pos = 0;
            while ((pos = searchLine.find(searchWord, pos)) != string::npos) {
                positions.push_back(make_pair((int)i, (int)pos));
                pos += searchWord.length();
            }
        }
        return positions;
    }

    vector<pair<int, int>> findSentence(string sentence) {
        vector<pair<int, int>> positions;
        string fullText = getAllText();

        size_t pos = 0;
        while ((pos = fullText.find(sentence, pos)) != string::npos)
        {
            int row = 0;
            int col = 0;
            for (size_t i = 0; i < pos; i++) {
                if (fullText[i] == '\n') {
                    row++;
                    col = 0;
                }
                else {
                    col++;
                }
            }
            positions.push_back(make_pair(row, col));
            pos += sentence.length();
        }
        return positions;
    }

    vector<pair<int, int>> findSubstring(string substr)
    {
        return findWord(substr, false);
    }

    void replaceFirst(string oldWord, string newWord)
    {
        saveState();
        for (size_t i = 0; i < lines.size(); i++)
        {
            string lineStr = lines[i]->toString();
            size_t pos = lineStr.find(oldWord);
            if (pos != string::npos)
            {
                lines[i]->replace(oldWord, newWord);
                return;
            }
        }
    }

    void replaceAll(string oldWord, string newWord)
    {
        saveState();
        for (size_t i = 0; i < lines.size(); i++)
        {
            string lineStr = lines[i]->toString();
            size_t pos = 0;
            while ((pos = lineStr.find(oldWord, pos)) != string::npos)
            {
                lines[i]->replace(oldWord, newWord);
                lineStr = lines[i]->toString();
                pos += newWord.length();
            }
        }
    }

    void addPrefixToWord(string word, string prefix)
    {
        saveState();
        replaceAll(word, prefix + word);
    }

    void addPostfixToWord(string word, string postfix)
    {
        saveState();
        replaceAll(word, word + postfix);
    }

    double average_word_length()
    {
        string text = getAllText();
        int totalLen = 0;
        int count = 0;
        string word;

        for (size_t i = 0; i < text.length(); i++)
        {
            char c = text[i];
            if (isalnum(c))
            {
                word += c;
            }
            else if (!word.empty())
            {
                totalLen += (int)word.length();
                count++;
                word.clear();
            }
        }
        if (!word.empty())
        {
            totalLen += (int)word.length();
            count++;
        }
        return count > 0 ? (double)totalLen / count : 0;
    }

    int substringCount(string substr)
    {
        string text = getAllText();
        int count = 0;
        size_t pos = 0;

        while ((pos = text.find(substr, pos)) != string::npos)
        {
            count++;
            pos += substr.length();
        }
        return count;
    }

    int specialCharCount()
    {
        string text = getAllText();
        int count = 0;

        for (size_t i = 0; i < text.length(); i++)
        {
            char c = text[i];
            if (!isalnum(c) && c != ' ' && c != '\n' && c != '\t')
            {
                count++;
            }
        }
        return count;
    }

    int sentenceCount()
    {
        string text = getAllText();
        int count = 0;

        for (size_t i = 0; i < text.length(); i++)
        {
            char c = text[i];
            if (c == '.' || c == '!' || c == '?')
            {
                count++;
            }
        }
        return count;
    }

    int paragraphCount()
    {
        string text = getAllText();
        int count = 1;
        int consecutiveNewlines = 0;

        for (size_t i = 0; i < text.length(); i++)
        {
            char c = text[i];
            if (c == '\n')
            {
                consecutiveNewlines++;
                if (consecutiveNewlines >= 2)
                {
                    count++;
                    consecutiveNewlines = 0;
                }
            }
            else
            {
                consecutiveNewlines = 0;
            }
        }
        return count;
    }

    int largestWordLength()
    {
        string text = getAllText();
        int maxLen = 0;
        string word;

        for (size_t i = 0; i < text.length(); i++)
        {
            char c = text[i];
            if (isalnum(c))
            {
                word += c;
            }
            else {
                if (!word.empty())
                {
                    maxLen = max(maxLen, (int)word.length());
                    word.clear();
                }
            }
        }
        if (!word.empty())
        {
            maxLen = max(maxLen, (int)word.length());
        }
        return maxLen;
    }

    int smallestWordLength()
    {
        string text = getAllText();
        int minLen = INT_MAX;
        string word;

        for (size_t i = 0; i < text.length(); i++)
        {
            char c = text[i];
            if (isalnum(c))
            {
                word += c;
            }
            else {
                if (!word.empty())
                {
                    minLen = min(minLen, (int)word.length());
                    word.clear();
                }
            }
        }
        if (!word.empty())
        {
            minLen = min(minLen, (int)word.length());
        }
        return minLen == INT_MAX ? 0 : minLen;
    }

    pair<string, int> wordGame()
    {
        string text = getAllText();
        map<string, set<char>> wordLetters;
        vector<string> allWords;
        string word;

        for (size_t i = 0; i < text.length(); i++)
        {
            char c = text[i];
            if (isalnum(c))
            {
                word += tolower(c);
            }
            else {
                if (!word.empty())
                {
                    allWords.push_back(word);
                    for (size_t j = 0; j < word.length(); j++)
                    {
                        wordLetters[word].insert(word[j]);
                    }
                    word.clear();
                }
            }
        }
        if (!word.empty())
        {
            allWords.push_back(word);
            for (size_t j = 0; j < word.length(); j++)
            {
                wordLetters[word].insert(word[j]);
            }
        }

        string bestWord;
        int maxWords = 0;
        for (map<string, set<char>>::iterator it1 = wordLetters.begin(); it1 != wordLetters.end(); ++it1)
        {
            string word1 = it1->first;
            set<char> letters1 = it1->second;
            int count = 0;

            for (map<string, set<char>>::iterator it2 = wordLetters.begin(); it2 != wordLetters.end(); ++it2)
            {
                string word2 = it2->first;
                set<char> letters2 = it2->second;

                if (word1 == word2)
                    continue;
                bool canMake = true;
                for (set<char>::iterator itc = letters2.begin(); itc != letters2.end(); ++itc)
                {
                    char c = *itc;
                    if (letters1.find(c) == letters1.end()) {
                        canMake = false;
                        break;
                    }
                }
                if (canMake)
                    count++;
            }

            if (count > maxWords) {
                maxWords = count;
                bestWord = word1;
            }
        }

        return make_pair(bestWord, maxWords);
    }

    void mergeFile(string otherFilename)
    {
        ifstream in(otherFilename.c_str());
        if (!in.is_open())
        {
            cout << "Cannot open file: " << otherFilename << endl;
            return;
        }

        saveState();
        string line;
        while (getline(in, line))
        {
            Line* newLine = new Line();
            for (size_t i = 0; i < line.length(); i++)
            {
                newLine->insertChar(line[i], newLine->size);
            }
            lines.push_back(newLine);
        }
        in.close();
    }

    int largestParagraphWordLength()
    {
        string text = getAllText();
        string paragraph;
        int maxLen = 0;
        int consecutiveNewlines = 0;

        for (size_t i = 0; i < text.length(); i++)
        {
            if (text[i] == '\n') {
                consecutiveNewlines++;
                if (consecutiveNewlines >= 2)
                {
                    string word;
                    for (size_t j = 0; j < paragraph.length(); j++)
                    {
                        char c = paragraph[j];
                        if (isalnum(c))
                        {
                            word += c;
                        }
                        else {
                            if (!word.empty())
                            {
                                maxLen = max(maxLen, (int)word.length());
                                word.clear();
                            }
                        }
                    }
                    if (!word.empty())
                    {
                        maxLen = max(maxLen, (int)word.length());
                    }
                    paragraph.clear();
                    consecutiveNewlines = 0;
                }
            }
            else
            {
                paragraph += text[i];
                consecutiveNewlines = 0;
            }
        }

        string word;
        for (size_t j = 0; j < paragraph.length(); j++)
        {
            char c = paragraph[j];
            if (isalnum(c))
            {
                word += c;
            }
            else
            {
                if (!word.empty())
                {
                    maxLen = max(maxLen, (int)word.length());
                    word.clear();
                }
            }
        }
        if (!word.empty())
        {
            maxLen = max(maxLen, (int)word.length());
        }

        return maxLen;
    }

    void saveWithPassword(string password)
    {
        string encFilename = filename + ".enc";
        ofstream out(encFilename.c_str());
        if (!out.is_open())
            return;

        out << password << endl;
        string text = getAllText();
        for (size_t i = 0; i < text.length(); i++)
        {
            out << (char)(text[i] ^ 42);
        }
        out.close();
    }

    bool loadWithPassword(string password)
    {
        string encFilename = filename + ".enc";
        ifstream in(encFilename.c_str());
        if (!in.is_open())
            return false;

        string storedPass;
        getline(in, storedPass);

        if (storedPass != password)
        {
            in.close();
            return false;
        }

        string decoded;
        char c;
        while (in.get(c))
        {
            decoded += (char)(c ^ 42);
        }
        in.close();
        loadFromString(decoded, 0, 0);
        return true;
    }

    int wordCount()
    {
        string text = getAllText();
        int count = 0;
        bool inWord = false;

        for (size_t i = 0; i < text.length(); i++)
        {
            char c = text[i];
            if (isalnum(c))
            {
                if (!inWord)
                {
                    count++;
                    inWord = true;
                }
            }
            else
            {
                inWord = false;
            }
        }
        return count;
    }

    ~Document()
    {
        for (size_t i = 0; i < lines.size(); i++)
            delete lines[i];
    }
};