#include "CMakeParser.h"
#include <cctype>
#include <fstream>

using namespace std;

bool CMakeParser::loadFile(const string& path) {
    repositories.clear();
    ifstream file(path);
    if (!file)
        return false;

    string line;
    string text;
    while (getline(file, line))
        text += line + '\n';

    if (file.bad())
        return false;

    parse(text);
    return true;
}

// Разделяем команды на слова. Скобки считаем отдельными словами.
static vector<string> splitText(const string& text) {
    vector<string> words;
    size_t i = 0;
    while (i < text.size()) {
        if (isspace((unsigned char)text[i])) {
            i++;
        } else if (text.compare(i, 3, "#[[") == 0) {
            size_t end = text.find("]]", i + 3);
            if (end == string::npos)
                break;
            i = end + 2;
        } else if (text[i] == '#') {
            while (i < text.size() && text[i] != '\n')
                i++;
        } else if (text[i] == '(' || text[i] == ')') {
            words.push_back(text.substr(i, 1));
            i++;
        } else if (text[i] == '"') {
            i++;
            string value;
            while (i < text.size() && text[i] != '"') {
                if (text[i] == '\\' && i + 1 < text.size())
                    i++;
                value += text[i];
                i++;
            }
            words.push_back(value);
            i++;
        } else {
            size_t start = i;
            while (i < text.size() && !isspace((unsigned char)text[i])
                   && text[i] != '(' && text[i] != ')' && text[i] != '#')
                i++;
            words.push_back(text.substr(start, i - start));
        }
    }
    return words;
}

void CMakeParser::parse(const string& text) {
    repositories.clear();
    vector<string> words = splitText(text);

    for (size_t i = 0; i + 1 < words.size(); i++) {
        if (words[i + 1] != "(")
            continue;

        string command = words[i];
        for (char& c : command)
            c = tolower((unsigned char)c);

        // Находим конец команды, учитывая вложенные скобки.
        size_t end = i + 2;
        int depth = 1;
        while (end < words.size() && depth > 0) {
            if (words[end] == "(")
                depth++;
            if (words[end] == ")")
                depth--;
            end++;
        }
        if (depth != 0)
            break;

        if (command == "fetchcontent_declare" && i + 2 < end - 1) {
            Repository repo;
            repo.name = words[i + 2];
            for (size_t j = i + 3; j + 1 < end - 1; j++) {
                if (words[j] == "GIT_REPOSITORY" && words[j + 1] != "GIT_TAG")
                    repo.url = words[++j];
                else if (words[j] == "GIT_TAG")
                    repo.tag = words[++j];
            }
            if (!repo.url.empty())
                repositories.push_back(repo);
        }
        i = end - 1;
    }
}

const vector<Repository>& CMakeParser::getRepositories() const {
    return repositories;
}
