#include "CreatureTable.h"
#include <string>

// Default constructor
creature_type::creature_type()
    : name("none"), idNumber(0), powerLevel(0.0),
    rarity("common"), hostility(0) {
}

// Full constructor
creature_type::creature_type(string newName, int newId,
    double newPower, string newRarity,
    int newHostility)
    : name(newName), idNumber(newId),
    powerLevel(newPower), rarity(newRarity)
{
    if (newHostility < 0) newHostility = 0;
    if (newHostility > 2) newHostility = 2;
    hostility = newHostility;
}

// Mutators
void creature_type::SetName(const string& newName) {
    name = newName;
}

void creature_type::SetIdNumber(int newId) {
    idNumber = newId;
}

void creature_type::SetPowerLevel(double newPower) {
    powerLevel = newPower;
}

void creature_type::SetRarity(const string& newRarity) {
    rarity = newRarity;
}

void creature_type::SetHostility(int level) {
    if (level < 0) level = 0;
    if (level > 2) level = 2;
    hostility = level;
}

// Accessors
string creature_type::GetName() const {
    return name;
}

int creature_type::GetIdNumber() const {
    return idNumber;
}

double creature_type::GetPowerLevel() const {
    return powerLevel;
}

string creature_type::GetRarity() const {
    return rarity;
}

int creature_type::GetHostility() const {
    return hostility;
}

// Print function
void creature_type::printAll() const {
    cout << "Name: " << name << endl;
    cout << "ID: " << idNumber << endl;
    cout << "Power: " << powerLevel << endl;
    cout << "Rarity: " << rarity << endl;

    cout << "Hostility: ";
    if (hostility == 0) cout << "Friendly";
    else if (hostility == 1) cout << "Neutral";
    else cout << "Hostile";
    cout << endl;
}

// Extra functions
void creature_type::BoostPower(double amount) {
    powerLevel += amount;
}

void creature_type::ChangeRarity(const string& newRarity) {
    rarity = newRarity;
}

bool creature_type::NameMatches(const string& searchName) const {
    return name == searchName;
}

// create an INSERT statement for this row
string creature_type::ToSQLInsert() const {
    // Adjust table and column names to match your DB
    string stmt = "INSERT INTO CreatureTable "
        "(Name, IdNumber, PowerLevel, Rarity, Hostility) VALUES ('";

    stmt += name + "', ";
    stmt += to_string(idNumber) + ", ";
    stmt += to_string(powerLevel) + ", '";
    stmt += rarity + "', ";
    stmt += to_string(hostility) + ");";

    return stmt;
}

string creature_type::ToSQLDelete() const {
    string stmt = "DELETE FROM CreatureTable WHERE IdNumber = ";
    stmt += to_string(idNumber);
    stmt += ";";
    return stmt;
}