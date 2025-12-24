#pragma once
#include "Base.h"
#include <string>

class Novelist : public Base {
private:
    char* fullName;
    char* lifeYears;
    char** works;
    size_t worksCount;
    size_t worksCapacity;
    char* biography;

    void resizeWorks();
    void freeMemory();
    void copyFrom(const Novelist& other);

public:
    Novelist();
    Novelist(const char* fullName, const char* lifeYears, char** works, size_t worksCount, const char* biography);
    Novelist(const Novelist& other);
    ~Novelist() override;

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
    char* getBiography() const { return biography; }

    void setFullName(const char* name);
    void setLifeYears(const char* years);
    void setBiography(const char* bio);
    void addWork(const char* work);
    void removeWork(size_t index);
};
