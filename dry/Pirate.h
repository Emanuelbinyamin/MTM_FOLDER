
#pragma once

#include <iostream>

using std::string;

class Pirate {
private:
    string name;
    int bounty;

public:
    Pirate();

    Pirate(const string& name, const int& bounty);

    ~Pirate() = default;

    void setName(const string& name);

    void setBounty(const int& bounty);

    string getName();

    int getBounty() const;

    friend std::ostream &operator<<(std::ostream &os, const Pirate &pirate);
};
