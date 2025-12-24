#pragma once
#include <fstream>
#include <string>

class Base {
public:
    Base();
    Base(const Base& other);
    virtual ~Base();

    virtual void input() = 0;
    virtual void output() const = 0;
    virtual void saveToFile(std::ofstream& file) const = 0;
    virtual void loadFromFile(std::ifstream& file) = 0;
    virtual Base* clone() const = 0;
    virtual std::string getType() const = 0;
};
