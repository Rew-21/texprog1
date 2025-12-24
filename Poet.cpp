#include "Poet.h"
#include "exceptions.h"
#include <iostream>
#include <cstring>
#include <cctype>

Poet::Poet() : Base() {
    fullName = new char[1];
    fullName[0] = '\0';

    lifeYears = new char[1];
    lifeYears[0] = '\0';

    works = nullptr;
    worksCount = 0;
    worksCapacity = 0;

    std::cout << "[Poet] Вызван конструктор по умолчанию" << std::endl;
}

Poet::Poet(const char* fullName, const char* lifeYears, char** works, size_t worksCount) : Base() {
    this->fullName = new char[strlen(fullName) + 1];
    strcpy(this->fullName, fullName);

    this->lifeYears = new char[strlen(lifeYears) + 1];
    strcpy(this->lifeYears, lifeYears);

    this->worksCount = worksCount;
    this->worksCapacity = worksCount > 0 ? worksCount : 1;
    this->works = new char*[worksCapacity];

    for (size_t i = 0; i < worksCount; ++i) {
        this->works[i] = new char[strlen(works[i]) + 1];
        strcpy(this->works[i], works[i]);
    }

    std::cout << "[Poet] Вызван конструктор с параметрами" << std::endl;
}

Poet::Poet(const Poet& other) : Base(other) {
    copyFrom(other);
    std::cout << "[Poet] Вызван конструктор копирования" << std::endl;
}

Poet::~Poet() {
    freeMemory();
    std::cout << "[Poet] Вызван деструктор" << std::endl;
}

void Poet::freeMemory() {
    delete[] fullName;
    delete[] lifeYears;

    for (size_t i = 0; i < worksCount; ++i) {
        delete[] works[i];
    }
    delete[] works;

    fullName = nullptr;
    lifeYears = nullptr;
    works = nullptr;
    worksCount = 0;
    worksCapacity = 0;
}

void Poet::copyFrom(const Poet& other) {
    fullName = new char[strlen(other.fullName) + 1];
    strcpy(fullName, other.fullName);

    lifeYears = new char[strlen(other.lifeYears) + 1];
    strcpy(lifeYears, other.lifeYears);

    worksCount = other.worksCount;
    worksCapacity = other.worksCapacity > 0 ? other.worksCapacity : 1;
    works = new char*[worksCapacity];

    for (size_t i = 0; i < worksCount; ++i) {
        works[i] = new char[strlen(other.works[i]) + 1];
        strcpy(works[i], other.works[i]);
    }
}

void Poet::resizeWorks() {
    if (worksCount >= worksCapacity) {
        size_t newCapacity = worksCapacity > 0 ? worksCapacity * 2 : 1;
        char** newWorks = new char*[newCapacity];

        for (size_t i = 0; i < worksCount; ++i) {
            newWorks[i] = works[i];
        }

        delete[] works;
        works = newWorks;
        worksCapacity = newCapacity;
    }
}

void Poet::input() {
    char buffer[256];

    std::cout << "Введите ФИО поэта: ";
    std::cin.getline(buffer, 256);
    setFullName(buffer);

    std::cout << "Введите годы жизни: ";
    std::cin.getline(buffer, 256);
    setLifeYears(buffer);

    std::cout << "Сколько основных произведений ввести? ";
    int count;
    std::cin >> count;
    std::cin.ignore();

    if (count <= 0) {
        throw InvalidInputException("Количество произведений должно быть больше нуля");
    }

    // Очистка текущих произведений
    for (size_t i = 0; i < worksCount; ++i) {
        delete[] works[i];
    }
    delete[] works;
    works = nullptr;
    worksCount = 0;
    worksCapacity = 0;

    // Ввод новых произведений
    for (int i = 0; i < count; ++i) {
        std::cout << "Введите название произведения #" << (i + 1) << ": ";
        std::cin.getline(buffer, 256);
        addWork(buffer);
    }
}

void Poet::output() const {
    std::cout << "Поэт:" << std::endl;
    std::cout << "ФИО: " << fullName << std::endl;
    std::cout << "Годы жизни: " << lifeYears << std::endl;
    std::cout << "Основные произведения:" << std::endl;

    for (size_t i = 0; i < worksCount; ++i) {
        std::cout << (i + 1) << ". " << works[i] << std::endl;
    }
}

void Poet::saveToFile(std::ofstream& file) const {
    if (!file.is_open()) {
        throw FileException("Файл не открыт для записи");
    }

    file << "Poet\n";
    file << fullName << "\n";
    file << lifeYears << "\n";
    file << worksCount << "\n";

    for (size_t i = 0; i < worksCount; ++i) {
        file << works[i] << "\n";
    }
}

void Poet::loadFromFile(std::ifstream& file) {
    if (!file.is_open()) {
        throw FileException("Файл не открыт для чтения");
    }

    char buffer[256];

    file.getline(buffer, 256);
    setFullName(buffer);

    file.getline(buffer, 256);
    setLifeYears(buffer);

    size_t count = 0;
    file >> count;
    file.ignore();

    // Очистка текущих произведений
    for (size_t i = 0; i < worksCount; ++i) {
        delete[] works[i];
    }
    delete[] works;
    works = nullptr;
    worksCount = 0;
    worksCapacity = 0;

    // Загрузка произведений
    for (size_t i = 0; i < count; ++i) {
        file.getline(buffer, 256);
        addWork(buffer);
    }
}

Base* Poet::clone() const {
    return new Poet(*this);
}

std::string Poet::getType() const {
    return "Poet";
}

void Poet::setFullName(const char* name) {
    delete[] fullName;
    fullName = new char[strlen(name) + 1];
    strcpy(fullName, name);
}

void Poet::setLifeYears(const char* years) {
    delete[] lifeYears;
    lifeYears = new char[strlen(years) + 1];
    strcpy(lifeYears, years);
}

void Poet::addWork(const char* work) {
    resizeWorks();

    works[worksCount] = new char[strlen(work) + 1];
    strcpy(works[worksCount], work);
    worksCount++;
}

void Poet::removeWork(size_t index) {
    if (index >= worksCount) {
        throw IndexOutOfBoundsException("Индекс выходит за границы массива произведений");
    }

    delete[] works[index];

    for (size_t i = index; i < worksCount - 1; ++i) {
        works[i] = works[i + 1];
    }

    worksCount--;
}
