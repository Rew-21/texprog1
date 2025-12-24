#include "Keeper.h"
#include "Poet.h"
#include "Novelist.h"
#include "FantasyWriter.h"
#include "exceptions.h"
#include <iostream>
#include <fstream>
#include <cstring>
#include "utils.h"

Keeper::Keeper(size_t initialCapacity, const char* autoSaveFile) : size(0), capacity(initialCapacity) {
    items = new Base*[capacity];
    autoSaveFilename = autoSaveFile ? autoSaveFile : getAutoSaveFilename();
    std::cout << "[Keeper] Вызван конструктор по умолчанию" << std::endl;

    // Автоматическая загрузка данных при создании объекта
    autoLoad();
}

Keeper::Keeper(const Keeper& other) : size(other.size), capacity(other.capacity) {
    autoSaveFilename = getAutoSaveFilename();
    items = new Base*[capacity];
    for (size_t i = 0; i < size; ++i) {
        items[i] = other.items[i]->clone();
    }
    std::cout << "[Keeper] Вызван конструктор копирования" << std::endl;

    // Сохраняем копию
    autoSave();
}

Keeper::~Keeper() {
    freeMemory();
    std::cout << "[Keeper] Вызван деструктор" << std::endl;
}

void Keeper::freeMemory() {
    for (size_t i = 0; i < size; ++i) {
        delete items[i];
    }
    delete[] items;
    items = nullptr;
    size = 0;
    capacity = 0;
}

void Keeper::resize() {
    if (size >= capacity) {
        size_t newCapacity = capacity * 2;
        Base** newItems = new Base*[newCapacity];

        for (size_t i = 0; i < size; ++i) {
            newItems[i] = items[i];
        }

        delete[] items;
        items = newItems;
        capacity = newCapacity;
    }
}

void Keeper::autoSave() const {
    try {
        std::ofstream file(autoSaveFilename);
        if (!file.is_open()) {
            // Не выводим ошибку, чтобы не мешать пользователю
            return;
        }

        file << size << "\n";

        for (size_t i = 0; i < size; ++i) {
            items[i]->saveToFile(file);
        }

        file.close();
        // Можно добавить отладочное сообщение, но без вывода в консоль для пользователя
        // std::cout << "Автосохранение выполнено в " << autoSaveFilename << std::endl;
    } catch (...) {
        // Игнорируем ошибки при автосохранении
    }
}

void Keeper::addItem(Base* item) {
    if (!item) {
        throw std::invalid_argument("Нельзя добавить nullptr");
    }

    resize();
    items[size++] = item;
    std::cout << "Объект добавлен" << std::endl;

    // Автоматическое сохранение после добавления
    autoSave();
}

void Keeper::removeItem(size_t index) {
    if (index >= size) {
        throw IndexOutOfBoundsException("Индекс выходит за границы массива");
    }

    delete items[index];

    for (size_t i = index; i < size - 1; ++i) {
        items[i] = items[i + 1];
    }

    size--;
    std::cout << "Объект удален" << std::endl;

    // Автоматическое сохранение после удаления
    autoSave();
}

void Keeper::editItem(size_t index) {
    if (index >= size) {
        throw IndexOutOfBoundsException("Индекс выходит за границы массива");
    }

    std::string type = items[index]->getType();
    delete items[index];

    if (type == "Poet") {
        items[index] = new Poet();
    } else if (type == "Novelist") {
        items[index] = new Novelist();
    } else if (type == "FantasyWriter") {
        items[index] = new FantasyWriter();
    } else {
        throw std::runtime_error("Неизвестный тип объекта");
    }

    try {
        items[index]->input();
        std::cout << "Объект успешно изменен" << std::endl;

        // Автоматическое сохранение после редактирования
        autoSave();
    } catch (const std::exception& e) {
        std::cerr << "Ошибка при редактировании: " << e.what() << std::endl;
        delete items[index];
        // Восстанавливаем размер
        for (size_t i = index; i < size - 1; ++i) {
            items[i] = items[i + 1];
        }
        size--;
        throw;
    }
}

void Keeper::displayAll() const {
    if (size == 0) {
        std::cout << "Коллекция пуста" << std::endl;
        return;
    }

    for (size_t i = 0; i < size; ++i) {
        std::cout << "\nЭлемент #" << (i + 1) << ":" << std::endl;
        items[i]->output();
        std::cout << "-----------------------" << std::endl;
    }
}

Base* Keeper::getItem(size_t index) const {
    if (index >= size) {
        throw IndexOutOfBoundsException("Индекс выходит за границы массива");
    }
    return items[index];
}

void Keeper::saveToFile(const char* filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        throw FileException("Не удалось открыть файл для записи");
    }

    file << size << "\n";

    for (size_t i = 0; i < size; ++i) {
        items[i]->saveToFile(file);
    }

    file.close();
    std::cout << "Данные успешно сохранены в файл " << filename << std::endl;
}

bool Keeper::loadFromFile(const char* filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        // Не выводим ошибку, так как файл может отсутствовать при первом запуске
        return false;
    }

    try {
        // Очищаем текущие данные
        for (size_t i = 0; i < size; ++i) {
            delete items[i];
        }
        size = 0;

        size_t newSize = 0;
        file >> newSize;
        file.ignore();

        if (newSize > capacity) {
            delete[] items;
            capacity = newSize > 5 ? newSize : 5;
            items = new Base*[capacity];
        }

        char type[50];
        for (size_t i = 0; i < newSize; ++i) {
            file.getline(type, 50);

            if (strcmp(type, "Poet") == 0) {
                items[size] = new Poet();
            } else if (strcmp(type, "Novelist") == 0) {
                items[size] = new Novelist();
            } else if (strcmp(type, "FantasyWriter") == 0) {
                items[size] = new FantasyWriter();
            } else {
                throw std::runtime_error("Неизвестный тип объекта в файле");
            }

            items[size]->loadFromFile(file);
            size++;
        }

        file.close();
        std::cout << "Данные успешно загружены из файла " << filename << std::endl;
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Ошибка при загрузке данных: " << e.what() << std::endl;
        // Очищаем частично загруженные данные
        for (size_t i = 0; i < size; ++i) {
            delete items[i];
        }
        size = 0;
        return false;
    }
}

void Keeper::autoLoad() {
    std::cout << "Попытка автоматической загрузки данных из файла \"" << autoSaveFilename << "\"..." << std::endl;

    if (loadFromFile(autoSaveFilename)) {
        std::cout << "Автоматическая загрузка данных выполнена успешно!" << std::endl;
    } else {
        std::cout << "Файл автосохранения отсутствует или пуст. Создана новая коллекция." << std::endl;
    }

    std::cout << "----------------------------------------" << std::endl;
}

Keeper& Keeper::operator=(const Keeper& other) {
    if (this == &other) {
        return *this;
    }

    // Освобождаем текущую память
    freeMemory();

    // Копируем данные
    size = other.size;
    capacity = other.capacity;
    items = new Base*[capacity];

    for (size_t i = 0; i < size; ++i) {
        items[i] = other.items[i]->clone();
    }

    // Сохраняем копию
    autoSave();

    return *this;
}
