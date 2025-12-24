#pragma once
#include "Base.h"
#include <string>

class Poet : public Base {
private:
    char* fullName;
    char* lifeYears;
    char** works;
    size_t worksCount;
    size_t worksCapacity;

    void resizeWorks();
    void freeMemory();
    void copyFrom(const Poet& other);

public:
    Poet();
    Poet(const char* fullName, const char* lifeYears, char** works, size_t worksCount);
    Poet(const Poet& other);
    ~Poet() override;

    void input() override;
    void output() const override;
    void saveToFile(std::ofstream& file) const override;
    void loadFromFile(std::ifstream& file) override;
    Base* clone() const override;
    std::string getType() const override;

    // Геттеры и сеттеры
    char* getFullName() const { return fullName; }
    char* getLifeYears() const { return lifeYears; }
    char** getWorks() const { return works; }
    size_t getWorksCount() const { return worksCount; }

    void setFullName(const char* name);
    void setLifeYears(const char* years);
    void addWork(const char* work);
    void removeWork(size_t index);
};
