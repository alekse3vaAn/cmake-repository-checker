#include "CMakeParser.h"
#include <cctype>
#include <fstream>

using namespace std;

bool CMakeParser::loadFile(const string& path) {
    ifstream file(path);
    string line, text;
    while (getline(file, line))
        text += line + '\n';

    if (!file.is_open() || file.bad()) {
        repositories.clear();
        return false;
    }

    parse(text);
    return true;
}

// Число знаков '=' в начале и конце блочного комментария должно совпадать.
static size_t skipComment(const string& text, size_t i) {
    if (text.compare(i, 2, "#[") == 0) {
        size_t j = text.find_first_not_of('=', i + 2);
        if (j != string::npos && text[j] == '[') {
            string closing = "]" + text.substr(i + 2, j - (i + 2)) + "]";
            size_t end = text.find(closing, j + 1);
            return end == string::npos ? text.size() : end + closing.size();
        }
    }
    return text.find('\n', i);
}

static vector<string> splitText(const string& text) {
    vector<string> words;
    size_t i = 0;
    while (i < text.size()) {
        i = text.find_first_not_of(" \t\r\n", i);
        if (i == string::npos)
            break;
        if (text[i] == '#') {
            i = skipComment(text, i);
        } else if (text[i] == '(' || text[i] == ')') {
            words.push_back(text.substr(i, 1));
            i++;
        } else if (text[i] == '"') {
            // Сохраняем кавычки, чтобы отличить "(" в строке от начала команды.
            string value = "\"";
            i++;
            while (i < text.size() && text[i] != '"') {
                if (text[i] == '\\' && i + 1 < text.size())
                    i++;
                value += text[i++];
            }
            if (i == text.size())
                break;
            words.push_back(value + '"');
            i++;
        } else {
            size_t start = i;
            i = text.find_first_of(" \t\r\n()#", start);
            if (i == string::npos)
                i = text.size();
            words.push_back(text.substr(start, i - start));
        }
    }
    return words;
}

static string unquote(const string& word) {
    if (word.front() == '"')
        return word.substr(1, word.size() - 2);
    return word;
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
            else if (words[end] == ")")
                depth--;
            end++;
        }
        if (depth != 0)
            break;

        size_t close = end - 1;
        if (command == "fetchcontent_declare" && i + 2 < close) {
            Repository repo;
            repo.name = unquote(words[i + 2]);
            for (size_t j = i + 3; j + 1 < close; j++) {
                if (words[j] == "GIT_REPOSITORY" && words[j + 1] != "GIT_TAG")
                    repo.url = unquote(words[++j]);
                else if (words[j] == "GIT_TAG")
                    repo.tag = unquote(words[++j]);
            }
            if (!repo.url.empty())
                repositories.push_back(repo);
        }
        i = close;
    }
}

const vector<Repository>& CMakeParser::getRepositories() const {
    return repositories;
}
