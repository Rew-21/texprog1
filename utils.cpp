#include "utils.h"
#include <windows.h>
#include <locale>
#include <cstdlib>

void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void clearConsole() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
    std::cout << "Консоль успешно очищена" << std::endl;
}

void displayMenu() {
    std::cout << "\n===== МЕНЮ ПЕЧАТНОГО ИЗДАНИЯ =====" << std::endl;
    std::cout << "1. Добавить поэта" << std::endl;
    std::cout << "2. Добавить романиста" << std::endl;
    std::cout << "3. Добавить фантаста" << std::endl;
    std::cout << "4. Удалить элемент" << std::endl;
    std::cout << "5. Редактировать элемент" << std::endl;
    std::cout << "6. Показать все элементы" << std::endl;
    std::cout << "7. Сохранить в файл" << std::endl;
    std::cout << "8. Загрузить из файла" << std::endl;
    std::cout << "9. Очистить консоль" << std::endl;
    std::cout << "10. Выход" << std::endl;
    std::cout << "=================================" << std::endl;
    std::cout << "Выберите действие: ";
}

void pauseBeforeExit() {
    std::cout << "\nНажмите Enter для выхода...";
    clearInputBuffer();
    std::cin.get();
}

// Имя файла для автоматического сохранения/загрузки
const char* getAutoSaveFilename() {
    return "printing_house_data.txt";
}
