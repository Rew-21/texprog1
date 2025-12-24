#pragma once
#include "Base.h"
#include <string>

class FantasyWriter : public Base {
private:
    char* fullName;
    char** works;
    size_t worksCount;
    size_t worksCapacity;
    bool filmsAdapted;

    void resizeWorks();
    void freeMemory();
    void copyFrom(const FantasyWriter& other);

public:
    FantasyWriter();
    FantasyWriter(const char* fullName, char** works, size_t worksCount, bool filmsAdapted);
    FantasyWriter(const FantasyWriter& other);
    ~FantasyWriter() override;

    void input() override;
    void output() const override;
    void saveToFile(std::ofstream& file) const override;
    void loadFromFile(std::ifstream& file) override;
    Base* clone() const override;
    std::string getType() const override;

    // Геттеры и сеттеры
    char* getFullName() const { return fullName; }
    char** getWorks() const { return works; }
    size_t getWorksCount() const { return worksCount; }
    bool hasFilmsAdapted() const { return filmsAdapted; }

    void setFullName(const char* name);
    void setFilmsAdapted(bool adapted);
    void addWork(const char* work);
    void removeWork(size_t index);
};
