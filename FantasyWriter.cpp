#include "FantasyWriter.h"
#include "exceptions.h"
#include <iostream>
#include <cstring>

FantasyWriter::FantasyWriter() : Base(), filmsAdapted(false) {
    fullName = new char[1];
    fullName[0] = '\0';

    works = nullptr;
    worksCount = 0;
    worksCapacity = 0;

    std::cout << "[FantasyWriter] Вызван конструктор по умолчанию" << std::endl;
}

FantasyWriter::FantasyWriter(const char* fullName, char** works, size_t worksCount, bool filmsAdapted) : Base() {
    this->fullName = new char[strlen(fullName) + 1];
    strcpy(this->fullName, fullName);

    this->worksCount = worksCount;
    this->worksCapacity = worksCount > 0 ? worksCount : 1;
    this->works = new char*[worksCapacity];

    for (size_t i = 0; i < worksCount; ++i) {
        this->works[i] = new char[strlen(works[i]) + 1];
        strcpy(this->works[i], works[i]);
    }

    this->filmsAdapted = filmsAdapted;

    std::cout << "[FantasyWriter] Вызван конструктор с параметрами" << std::endl;
}

FantasyWriter::FantasyWriter(const FantasyWriter& other) : Base(other) {
    copyFrom(other);
    std::cout << "[FantasyWriter] Вызван конструктор копирования" << std::endl;
}

FantasyWriter::~FantasyWriter() {
    freeMemory();
    std::cout << "[FantasyWriter] Вызван деструктор" << std::endl;
}

void FantasyWriter::freeMemory() {
    delete[] fullName;

    for (size_t i = 0; i < worksCount; ++i) {
        delete[] works[i];
    }
    delete[] works;

    fullName = nullptr;
    works = nullptr;
    worksCount = 0;
    worksCapacity = 0;
}

void FantasyWriter::copyFrom(const FantasyWriter& other) {
    fullName = new char[strlen(other.fullName) + 1];
    strcpy(fullName, other.fullName);

    worksCount = other.worksCount;
    worksCapacity = other.worksCapacity > 0 ? other.worksCapacity : 1;
    works = new char*[worksCapacity];

    for (size_t i = 0; i < worksCount; ++i) {
        works[i] = new char[strlen(other.works[i]) + 1];
        strcpy(works[i], other.works[i]);
    }

    filmsAdapted = other.filmsAdapted;
}

void FantasyWriter::resizeWorks() {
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

void FantasyWriter::input() {
    char buffer[256];

    std::cout << "Введите ФИО фантаста: ";
    std::cin.getline(buffer, 256);
    setFullName(buffer);

    std::cout << "Сколько произведений ввести? ";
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

    std::cout << "Сняты ли фильмы по книгам (1 - да, 0 - нет): ";
    int adapted;
    std::cin >> adapted;
    std::cin.ignore();
    setFilmsAdapted(adapted != 0);
}

void FantasyWriter::output() const {
    std::cout << "Фантаст:" << std::endl;
    std::cout << "ФИО: " << fullName << std::endl;
    std::cout << "Произведения:" << std::endl;

    for (size_t i = 0; i < worksCount; ++i) {
        std::cout << (i + 1) << ". " << works[i] << std::endl;
    }

    std::cout << "Фильмы по книгам: " << (filmsAdapted ? "Да" : "Нет") << std::endl;
}

void FantasyWriter::saveToFile(std::ofstream& file) const {
    if (!file.is_open()) {
        throw FileException("Файл не открыт для записи");
    }

    file << "FantasyWriter\n";
    file << fullName << "\n";
    file << worksCount << "\n";

    for (size_t i = 0; i < worksCount; ++i) {
        file << works[i] << "\n";
    }

    file << filmsAdapted << "\n";
}

void FantasyWriter::loadFromFile(std::ifstream& file) {
    if (!file.is_open()) {
        throw FileException("Файл не открыт для чтения");
    }

    char buffer[256];

    file.getline(buffer, 256);
    setFullName(buffer);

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

    file >> filmsAdapted;
    file.ignore();
}

Base* FantasyWriter::clone() const {
    return new FantasyWriter(*this);
}

std::string FantasyWriter::getType() const {
    return "FantasyWriter";
}

void FantasyWriter::setFullName(const char* name) {
    delete[] fullName;
    fullName = new char[strlen(name) + 1];
    strcpy(fullName, name);
}

void FantasyWriter::setFilmsAdapted(bool adapted) {
    filmsAdapted = adapted;
}

void FantasyWriter::addWork(const char* work) {
    resizeWorks();

    works[worksCount] = new char[strlen(work) + 1];
    strcpy(works[worksCount], work);
    worksCount++;
}

void FantasyWriter::removeWork(size_t index) {
    if (index >= worksCount) {
        throw IndexOutOfBoundsException("Индекс выходит за границы массива произведений");
    }

    delete[] works[index];

    for (size_t i = index; i < worksCount - 1; ++i) {
        works[i] = works[i + 1];
    }

    worksCount--;
}
