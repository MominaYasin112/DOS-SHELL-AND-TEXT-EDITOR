#pragma once
#include<string>
#include<iostream>
#include<vector>
#include<ctime>
using namespace std;
class Node
{
public:
    string name;
    bool is_directory;
    string content;
    int num_of_char;
    int num_of_lines;
    time_t creation_time;
    bool read_only;
    int priority;
    int print_time;
    Node* parent;
    vector<Node*> children;
    Node(string n, bool isDir, Node* p = nullptr)
    {
        name = n;
        is_directory = isDir;
        parent = p;
        num_of_char = 0;
        num_of_lines = 0;
        creation_time = time(0);
        read_only = false;
        priority = 0;
        print_time = 0;
    }
    ~Node() 
    {
        for (auto child : children) 
        {
            delete child;
        }
    }
};
