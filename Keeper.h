#pragma once
#include "Base.h"
#include <fstream>

class Keeper {
private:
    Base** items;
    size_t size;
    size_t capacity;
    const char* autoSaveFilename; // Имя файла для автосохранения

    void resize();
    void freeMemory();
    void autoSave() const; // Метод для автоматического сохранения

public:
    explicit Keeper(size_t initialCapacity = 5, const char* autoSaveFile = nullptr);
    Keeper(const Keeper& other);
    ~Keeper();

    void addItem(Base* item);
    void removeItem(size_t index);
    void editItem(size_t index);
    void displayAll() const;
    void saveToFile(const char* filename) const;
    bool loadFromFile(const char* filename);
    size_t getSize() const { return size; }

    Base* getItem(size_t index) const;

    Keeper& operator=(const Keeper& other);

    // Метод для автоматической загрузки при запуске
    void autoLoad();
};
