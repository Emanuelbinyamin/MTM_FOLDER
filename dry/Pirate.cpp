#include "Pirate.h"

// Default c'tor: initializes a Pirate with empty name, zero bounty, and no Devil Fruit.
Pirate::Pirate() : name(""), bounty(0), devilFruit(DEVIL_FRUIT::NONE){
}
// c'tor: sets the pirate's name, bounty, and Devil Fruit type.
Pirate::Pirate(const string& name, int bounty,DEVIL_FRUIT devilFruit):
name(name), bounty(bounty), devilFruit(devilFruit)  {}

// Sets the pirate's name.
void Pirate::setName(const string& name){
    this->name = name;
}

// Sets the pirate's bounty
void Pirate::setBounty(int bounty) {
    this->bounty = bounty;
}

// Sets the pirate's Devil Fruit type.
void Pirate::setDevilFruit(DEVIL_FRUIT devilFruit){
    this->devilFruit = devilFruit;
}

// Returns the pirate's name as a string.
std::string Pirate::getName() const {
    return name;
}

// Returns the pirate's bounty.
int Pirate::getBounty() const {
    return bounty;
}

// Returns the pirate's Devil Fruit type.
DEVIL_FRUIT Pirate::getDevilFruit(){
    return devilFruit;
}


const char* const devilFruitNames[] = {
    "Gum Gum",
    "Smoke Smoke",
    "Flame Flame",
    "Rumble Rumble",
    "String String",
    "Ice Ice",
    "None"
};

std::ostream &operator<<(std::ostream &os, const Pirate &pirate){
    os << pirate.name << " (Devil Fruit: " << devilFruitNames[pirate.devilFruit] << ") bounty: " << pirate.bounty;
    return os;
}
