#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>
#include <locale>
#include <limits>
#include <cstdlib>
#include "Base.h"
#include "Poet.h"
#include "Novelist.h"
#include "FantasyWriter.h"
#include "Keeper.h"
#include "exceptions.h"
#include "utils.h"

int main() {
    // Настройка локали для русского языка
    setlocale(LC_ALL, "Russian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    std::cout << "Запуск программы \"Печатное издание\"" << std::endl;
    std::cout << "====================================" << std::endl;

    // Создаем Keeper с автоматическим сохранением/загрузкой
    Keeper keeper(5, getAutoSaveFilename());

    int choice;
    bool exitProgram = false;

    while (!exitProgram) {
        displayMenu();

        try {
            std::cin >> choice;
            clearInputBuffer();

            switch (choice) {
                case 1: { // Добавить поэта
                    std::cout << "\n--- ДОБАВЛЕНИЕ ПОЭТА ---" << std::endl;
                    Poet* poet = new Poet();
                    poet->input();
                    keeper.addItem(poet);
                    std::cout << "Поэт успешно добавлен!" << std::endl;
                    break;
                }
                case 2: { // Добавить романиста
                    std::cout << "\n--- ДОБАВЛЕНИЕ РОМАНИСТА ---" << std::endl;
                    Novelist* novelist = new Novelist();
                    novelist->input();
                    keeper.addItem(novelist);
                    std::cout << "Романист успешно добавлен!" << std::endl;
                    break;
                }
                case 3: { // Добавить фантаста
                    std::cout << "\n--- ДОБАВЛЕНИЕ ФАНТАСТА ---" << std::endl;
                    FantasyWriter* fantasyWriter = new FantasyWriter();
                    fantasyWriter->input();
                    keeper.addItem(fantasyWriter);
                    std::cout << "Фантаст успешно добавлен!" << std::endl;
                    break;
                }
                case 4: { // Удалить элемент
                    if (keeper.getSize() == 0) {
                        std::cout << "\nКоллекция пуста! Нечего удалять." << std::endl;
                        break;
                    }

                    std::cout << "\n--- УДАЛЕНИЕ ЭЛЕМЕНТА ---" << std::endl;
                    keeper.displayAll();

                    size_t index;
                    std::cout << "Введите номер элемента для удаления (1-" << keeper.getSize() << "): ";
                    std::cin >> index;
                    clearInputBuffer();

                    if (index < 1 || index > keeper.getSize()) {
                        throw IndexOutOfBoundsException("Неверный номер элемента. Должно быть от 1 до " +
                                                      std::to_string(keeper.getSize()));
                    }

                    keeper.removeItem(index - 1);
                    std::cout << "Элемент успешно удален!" << std::endl;
                    break;
                }
                case 5: { // Редактировать элемент
                    if (keeper.getSize() == 0) {
                        std::cout << "\nКоллекция пуста! Нечего редактировать." << std::endl;
                        break;
                    }

                    std::cout << "\n--- РЕДАКТИРОВАНИЕ ЭЛЕМЕНТА ---" << std::endl;
                    keeper.displayAll();

                    size_t index;
                    std::cout << "Введите номер элемента для редактирования (1-" << keeper.getSize() << "): ";
                    std::cin >> index;
                    clearInputBuffer();

                    if (index < 1 || index > keeper.getSize()) {
                        throw IndexOutOfBoundsException("Неверный номер элемента. Должно быть от 1 до " +
                                                      std::to_string(keeper.getSize()));
                    }

                    keeper.editItem(index - 1);
                    std::cout << "Элемент успешно отредактирован!" << std::endl;
                    break;
                }
                case 6: { // Показать все элементы
                    std::cout << "\n--- ВСЕ ЭЛЕМЕНТЫ КОЛЛЕКЦИИ ---" << std::endl;
                    keeper.displayAll();
                    if (keeper.getSize() == 0) {
                        std::cout << "Коллекция пуста." << std::endl;
                    }
                    break;
                }
                case 7: { // Сохранить в файл
                    std::cout << "\n--- СОХРАНЕНИЕ В ФАЙЛ ---" << std::endl;
                    char filename[256];
                    std::cout << "Введите имя файла для сохранения (например, data.txt): ";
                    std::cin.getline(filename, 256);

                    if (filename[0] == '\0') {
                        throw InvalidInputException("Имя файла не может быть пустым!");
                    }

                    keeper.saveToFile(filename);
                    std::cout << "Данные успешно сохранены в файл \"" << filename << "\"" << std::endl;
                    break;
                }
                case 8: { // Загрузить из файла
                    std::cout << "\n--- ЗАГРУЗКА ИЗ ФАЙЛА ---" << std::endl;
                    char filename[256];
                    std::cout << "Введите имя файла для загрузки (например, data.txt): ";
                    std::cin.getline(filename, 256);

                    if (filename[0] == '\0') {
                        throw InvalidInputException("Имя файла не может быть пустым!");
                    }

                    if (keeper.loadFromFile(filename)) {
                        std::cout << "Данные успешно загружены из файла \"" << filename << "\"" << std::endl;
                    } else {
                        std::cout << "Ошибка при загрузке данных из файла \"" << filename << "\"" << std::endl;
                    }
                    break;
                }
                case 9: { // Очистить консоль
                    std::cout << "\n--- ОЧИСТКА КОНСОЛИ ---" << std::endl;
                    clearConsole();
                    break;
                }
                case 10: { // Выход
                    std::cout << "\n--- ЗАВЕРШЕНИЕ ПРОГРАММЫ ---" << std::endl;
                    std::cout << "Все данные автоматически сохранены в файл \"" << getAutoSaveFilename() << "\"" << std::endl;
                    std::cout << "Спасибо за использование программы \"Печатное издание\"!" << std::endl;
                    exitProgram = true;
                    break;
                }
                default: {
                    std::cout << "\n!!! Неверный выбор! Введите число от 1 до 10." << std::endl;
                    break;
                }
            }

            // Разделитель между операциями (кроме очистки консоли)
            if (!exitProgram && choice != 9) {
                std::cout << "\n";
                for (int i = 0; i < 50; i++) std::cout << "-";
                std::cout << "\n";
            }

        } catch (const InvalidInputException& e) {
            std::cerr << "\n!!! ОШИБКА ВВОДА: " << e.what() << std::endl;
            clearInputBuffer();
        } catch (const FileException& e) {
            std::cerr << "\n!!! ОШИБКА ФАЙЛА: " << e.what() << std::endl;
            clearInputBuffer();
        } catch (const IndexOutOfBoundsException& e) {
            std::cerr << "\n!!! ОШИБКА ИНДЕКСА: " << e.what() << std::endl;
            clearInputBuffer();
        } catch (const std::exception& e) {
            std::cerr << "\n!!! НЕИЗВЕСТНАЯ ОШИБКА: " << e.what() << std::endl;
            clearInputBuffer();
        } catch (...) {
            std::cerr << "\n!!! КРИТИЧЕСКАЯ ОШИБКА: Произошло непредвиденное исключение!" << std::endl;
            clearInputBuffer();
        }
    }

    // Пауза перед выходом
    pauseBeforeExit();

    return 0;
}
