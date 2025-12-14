#ifndef CREATURE_TABLE_H
#define CREATURE_TABLE_H

#include <string>
#include <iostream>
using namespace std;

class creature_type {
private:
    // 4 PRIVATE VARIABLES
	string name;       // Race or species name
    int    idNumber;
	double powerLevel;
	string rarity;     // e.g., "common", "rare", "epic", "legendary", "unique", "divine"
    int    hostility;  // 0 = friendly, 1 = neutral, 2 = hostile

public:
    // Constructors
    creature_type();
    creature_type(string newName, int newId, double newPower,
        string newRarity, int newHostility);

    // SET FUNCTIONS
    void SetName(const string& newName);
    void SetIdNumber(int newId);
    void SetPowerLevel(double newPower);
    void SetRarity(const string& newRarity);
    void SetHostility(int level);   // requires 0–2

    // GET FUNCTIONS
    string GetName() const;
    int    GetIdNumber() const;
    double GetPowerLevel() const;
    string GetRarity() const;
    int    GetHostility() const;

    // Required class print function
    void printAll() const;

    // 3 EXTRA METHODS (customize behavior)
    void BoostPower(double amount);
    void ChangeRarity(const string& newRarity);
    bool NameMatches(const string& searchName) const;

	
    string ToSQLInsert() const;   // SQL Insert Statement for this creature
    string ToSQLDelete() const;   // builds DELETE statement for this creature

};

#endif