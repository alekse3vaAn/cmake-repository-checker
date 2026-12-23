#include "CMakeParser.h"
#include "RepositoryChecker.h"
#include <iostream>

using namespace std;

string readPath(const string& defaultPath) {
    cout << "Введите путь или нажмите Enter для " << defaultPath << ": ";
    string path;
    getline(cin, path);
    if (path.empty())
        return defaultPath;
    return path;
}

void printRepositories(const vector<Repository>& repos) {
    if (repos.empty())
        cout << "Git-репозитории не найдены.\n";

    for (const Repository& repo : repos) {
        cout << repo.name << " — " << repo.url << "\n";
        cout << "Версия: " << (repo.tag.empty() ? "не указана" : repo.tag) << "\n";
    }
}

int main() {
    CMakeParser parser;
    RepositoryChecker checker;
    bool fileLoaded = false;
    bool listLoaded = false;
    string report;
    string choice;

    do {
        cout << "\nКонтроль Git-репозиториев\n"
             << "1. Загрузить CMakeLists.txt\n"
             << "2. Показать репозитории\n"
             << "3. Загрузить список разрешённых адресов\n"
             << "4. Проверить репозитории\n"
             << "5. Сохранить результат в report.txt\n"
             << "0. Выход\nВаш выбор: ";

        if (!getline(cin, choice))
            break;
        if (choice.size() != 1) {
            cout << "Введите одну цифру от 0 до 5.\n";
            continue;
        }

        switch (choice[0]) {
        case '1':
            report.clear();
            fileLoaded = parser.loadFile(readPath("example/CMakeLists.txt"));
            if (fileLoaded)
                cout << "Найдено объявлений: " << parser.getRepositories().size() << "\n";
            else
                cout << "Не удалось прочитать файл. Проверьте путь.\n";
            break;
        case '2':
            if (fileLoaded)
                printRepositories(parser.getRepositories());
            else
                cout << "Сначала загрузите CMakeLists.txt (пункт 1).\n";
            break;
        case '3':
            report.clear();
            listLoaded = checker.loadAllowed(readPath("allowed.txt"));
            if (listLoaded)
                cout << "Список загружен.\n";
            else
                cout << "Не удалось прочитать список. Проверьте путь.\n";
            break;
        case '4':
            if (!fileLoaded || !listLoaded) {
                cout << "Сначала загрузите оба файла (пункты 1 и 3).\n";
                break;
            }
            report = checker.checkRepositories(parser.getRepositories());
            cout << report;
            break;
        case '5':
            if (report.empty())
                cout << "Сначала выполните проверку (пункт 4).\n";
            else if (checker.saveReport("report.txt", report))
                cout << "Результат сохранён в report.txt.\n";
            else
                cout << "Ошибка записи файла.\n";
            break;
        case '0':
            break;
        default:
            cout << "Введите цифру от 0 до 5.\n";
        }
    } while (choice != "0");

    return 0;
}
