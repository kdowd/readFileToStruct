#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>

using namespace std;

struct Person {
    string name{};
    int age{};
    string occupation{};

    void details()
    {
        cout << endl << string(10, '|') << endl;
        cout << name << endl;
        cout << age << endl;
        cout << occupation << endl;
        cout << string(10, '|') << endl << endl;
    }
}; // end Person struct


void debug(const vector<Person>& data)
{
    for (Person item : data)
    {
        item.details();
    }
}

int main() {
    ifstream file("../data.csv");
    string line;
    vector<Person> data;

    if (!file.is_open())
    {
        // red text, a warning,
        cerr << "Unable to open file" << endl;
        // what now! quit the app ?
    }

    // skip the first line, read and go to next row
    getline(file, line);

    // read in file, line by line
    while (getline(file, line)) {
        //cout << line << endl;
        Person p;
        string value;

        // create stringstream obj and set tits value to current line
        stringstream currentLine;
        currentLine.str(line);
        // cout << "#### " << currentLine.view() << endl;



        // get everything up until the first comma
        getline(currentLine, p.name, ',');

        // and then up to the next comma
        getline(currentLine, value, ',');
        p.age = stoi(value); // Convert string to int that's what our struct must have

        // and then the next, or the end of line, the return
        getline(currentLine, p.occupation, ',');


        // now quickly store the struct before a new one is created on the next iteration of the loop.
        data.push_back(p);
    }

    // check what we have got...
    debug(data);


    file.close();
    return 0;
}