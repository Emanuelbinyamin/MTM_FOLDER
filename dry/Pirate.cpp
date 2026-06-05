
#include "Pirate.h"

Pirate::Pirate() : name(""), bounty(0) {}

Pirate::Pirate(const string& name, const int& bounty):
name(name), bounty(bounty){}


void Pirate::setName(const string& name){
    this->name = name;
}

void Pirate::setBounty(const int& bounty) {
    this->bounty = bounty;
}

std::string Pirate::getName(){
    return name;
}

int Pirate::getBounty() const {
    return bounty;
}

std::ostream &operator<<(std::ostream &os, const Pirate &pirate){
    os << pirate.name;
    os << " " << pirate.bounty;
    return os;
}
