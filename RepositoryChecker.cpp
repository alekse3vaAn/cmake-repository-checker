#include "RepositoryChecker.h"
#include <fstream>
#include <sstream>

using namespace std;

bool RepositoryChecker::loadAllowed(const string& path) {
    allowed.clear();
    ifstream file(path);
    if (!file)
        return false;

    string line;
    while (getline(file, line)) {
        size_t first = line.find_first_not_of(" \t\r");
        if (first == string::npos || line[first] == '#')
            continue;
        size_t last = line.find_last_not_of(" \t\r");
        allowed.push_back(line.substr(first, last - first + 1));
    }
    return !file.bad();
}

bool RepositoryChecker::isAllowed(const string& url) const {
    for (const string& address : allowed) {
        if (url == address)
            return true;
    }
    return false;
}

string RepositoryChecker::checkRepositories(const vector<Repository>& repos) const {
    ostringstream result;
    int passed = 0;
    int failed = 0;
    int unknown = 0;

    result << "Проверка Git-репозиториев\n";
    for (const Repository& repo : repos) {
        result << "\n" << repo.name << "\nАдрес: " << repo.url
               << "\nВерсия: " << (repo.tag.empty() ? "не указана" : repo.tag) << "\n";

        if (repo.url.find("${") != string::npos || repo.url.find("$ENV{") != string::npos ||
            repo.url.find("$CACHE{") != string::npos || repo.url.find("$<") != string::npos) {
            result << "Не проверен: адрес содержит выражение CMake\n";
            unknown++;
        } else if (isAllowed(repo.url)) {
            result << "Разрешён\n";
            passed++;
        } else {
            result << "Отсутствует в списке разрешённых\n";
            failed++;
        }
    }
    result << "\nВсего объявлений: " << repos.size()
           << "\nРазрешено: " << passed
           << "\nНет в списке: " << failed
           << "\nНе проверено: " << unknown << "\n";
    return result.str();
}

bool RepositoryChecker::saveReport(const string& path, const string& report) const {
    ofstream file(path);
    file << report;
    file.close();
    return !file.fail();
}
