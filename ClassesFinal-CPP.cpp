// ClassesFinal-CPP.cpp : This file contains the 'main' function. Program execution begins and ends there.
// James Archambault
// Date: Dec 8, 2025


/*
   Final Project
   -------------
   This program manages a collection of CollectionItem objects using a vector.
   The user can:
      * add new objects to the collection
      * print all objects
      * look up a single object by a key (name in this example)
      * update an object using one of the class's extra functions
*/


#include <iostream>
#include <vector>
#include <fstream> 
#include "..\CreatureTable.H"
#include "..\CreatureTable.cpp"
using namespace std;

void ShowMenu();
void AddCreature(vector<creature_type>& list);
void PrintAllCreatures(const vector<creature_type>& list);
int  FindCreatureIndex(const vector<creature_type>& list, const string& name);
int  GenerateNewId(const vector<creature_type>& list);
void BoostCreature(vector<creature_type>& list);
void DeleteCreature(vector<creature_type>& list);
void SaveAllToDatabaseScript(const vector<creature_type>& list);
void LoadCreaturesFromSQL(vector<creature_type>& list);
creature_type ParseInsertSQL(const string& line);

int main() {
    vector<creature_type> creatures;
    int choice = -1;

    while (choice != 0) {
        ShowMenu();
        cout << endl << "Enter choice: ";
        cin >> choice;
        cout << endl;

        if (choice == 1) {
            AddCreature(creatures);
        }
        else if (choice == 2) {
            PrintAllCreatures(creatures);
        }
        else if (choice == 3) {
            BoostCreature(creatures);
        }
        else if (choice == 4) {
            string name;
            cout << "Enter creature name: ";
            cin.ignore();
            getline(cin, name);

            int index = FindCreatureIndex(creatures, name);
            if (index != -1) {
                creatures.at(index).printAll();
            }
            else {
                cout << "Creature not found." << endl;
            }
        }
        else if (choice == 5) {
            DeleteCreature(creatures);                     // <--- NEW
        }
        else if (choice == 6) {
            SaveAllToDatabaseScript(creatures);
        }
        else if (choice == 7) {
            LoadCreaturesFromSQL(creatures);
		}
        else if (choice == 0) {
            cout << "Goodbye." << endl;
        }
        else {
            cout << "Invalid choice." << endl;
        }

        cout << endl;
    }

    return 0;
}

void ShowMenu() {
    cout << "===== Creature Menu =====" << endl;
    cout << "1. Add new creature" << endl;
    cout << "2. Print all creatures" << endl;
    cout << "3. Boost creature power" << endl;
    cout << "4. Search for creature by name" << endl;
    cout << "5. Delete creature by name" << endl;
	cout << "6. Save all creatures to database script" << endl;
    cout << "7. Load creatures from SQL file" << endl;
    cout << "0. Quit" << endl;
}

// Generates a new unique ID number
int GenerateNewId(const vector<creature_type>& list) {
    int maxId = 0;

    for (const auto& creature : list) {
        if (creature.GetIdNumber() > maxId) {
            maxId = creature.GetIdNumber();
        }
    }

    // Next unique ID is max + 1
    return maxId + 1;
} 

// Add a new creature to the list
void AddCreature(vector<creature_type>& list) {
    string name, rarity;
    int hostility;
    int id = GenerateNewId(list);
    double power;

    cout << "Enter creature name: ";
    cin.ignore();
    getline(cin, name);

     // AUTO-ASSIGN UNIQUE ID IN MAIN
    cout << "Assigned ID: " << id << endl;

    cout << "Enter power level: ";
    cin >> power;

    cout << "Enter rarity: ";
    cin.ignore();
    getline(cin, rarity);

    cout << "Enter hostility (0 = Friendly, 1 = Neutral, 2 = Hostile): ";
    cin >> hostility;

    creature_type newCreature(name, id, power, rarity, hostility);
    list.push_back(newCreature);
}

// Print all creatures in the list
void PrintAllCreatures(const vector<creature_type>& list) {
    if (list.empty()) {
        cout << "No creatures in collection." << endl;
        return;
    }

    for (size_t i = 0; i < list.size(); ++i) {
        cout << "Creature #" << i + 1 << endl;
        list.at(i).printAll();
        cout << "------------------------" << endl;
    }
}

// Find the index of a creature by name
int FindCreatureIndex(const vector<creature_type>& list, const string& name) {
    for (size_t i = 0; i < list.size(); ++i) {
        if (list.at(i).NameMatches(name)) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// Boost the power of a creature by name
void BoostCreature(vector<creature_type>& list) {
    string name;
    cout << "Enter creature name to boost: ";
    cin.ignore();
    getline(cin, name);

    int index = FindCreatureIndex(list, name);
    if (index == -1) {
        cout << "Creature not found." << endl;
        return;
    }

    double boost;
    cout << "Enter boost amount: ";
    cin >> boost;

    list.at(index).BoostPower(boost);
    cout << "Power updated!" << endl;
    list.at(index).printAll();
}

// Delete a creature by name
void DeleteCreature(vector<creature_type>& list) {
    if (list.empty()) {
        cout << "No creatures to delete." << endl;
        return;
    }

    string name;
    cout << "Enter name of creature to delete: ";
    cin.ignore();
    getline(cin, name);

    int index = FindCreatureIndex(list, name);
    if (index == -1) {
        cout << "Creature not found." << endl;
        return;
    }

    cout << "Deleting creature:" << endl;
    list.at(index).printAll();

    // Erase this element from the vector
    list.erase(list.begin() + index);

    cout << "Creature deleted." << endl;
}

// Save all creatures to a SQL insert script
void SaveAllToDatabaseScript(const vector<creature_type>& list) {
    if (list.empty()) {
        cout << "No creatures to save." << endl;
        return;
    }

    ofstream outFile("CreatureTable_Inserts.sql");
    if (!outFile) {
        cout << "Error opening output file." << endl;
        return;
    }

    for (size_t i = 0; i < list.size(); ++i) {
        outFile << list.at(i).ToSQLInsert() << '\n';
    }

    outFile.close();
    cout << "Saved " << list.size()
        << " rows to CreatureTable_Inserts.sql" << endl;
}

// Parse an INSERT SQL line to create a creature_type object
creature_type ParseInsertSQL(const string& line) {
    string name, rarity;
    int id, hostility;
    double power;

    // Extract values inside parentheses after VALUES
    size_t start = line.find("VALUES (");
    if (start == string::npos) {
        return creature_type(); // fallback
    }

    start += 8; // skip "VALUES ("
    size_t end = line.find(");", start);
    string values = line.substr(start, end - start);

    // Now split by commas while respecting quotes
    vector<string> parts;
    string current;
    bool inQuote = false;

    for (char ch : values) {
        if (ch == '\'') {
            inQuote = !inQuote;
            current += ch;
        }
        else if (ch == ',' && !inQuote) {
            parts.push_back(current);
            current.clear();
        }
        else {
            current += ch;
        }
    }
    parts.push_back(current);

    // Cleanup and assign
    auto trim = [](string s) {
        while (!s.empty() && (s[0] == ' ' || s[0] == '\'')) s.erase(0, 1);
        while (!s.empty() && (s.back() == ' ' || s.back() == '\'')) s.pop_back();
        return s;
        };

    name = trim(parts[0]);
    id = stoi(parts[1]);
    power = stod(parts[2]);
    rarity = trim(parts[3]);
    hostility = stoi(parts[4]);

    return creature_type(name, id, power, rarity, hostility);
}

// Load creatures from a SQL insert script
void LoadCreaturesFromSQL(vector<creature_type>& list) {
    ifstream inFile("CreatureTable_Inserts.sql");
    if (!inFile) {
        cout << "Error: Could not open SQL file." << endl;
        return;
    }

    string line;
    int count = 0;

    while (getline(inFile, line)) {
        if (line.find("INSERT INTO") != string::npos) {
            creature_type c = ParseInsertSQL(line);
            list.push_back(c);
            count++;
        }
    }

    inFile.close();
    cout << "Loaded " << count << " creatures from SQL file.\n";
}