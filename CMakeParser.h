#pragma once
#include "Repository.h"
#include <vector>

class CMakeParser {
private:
    std::vector<Repository> repositories;

public:
    bool loadFile(const std::string& path);
    void parse(const std::string& text);
    const std::vector<Repository>& getRepositories() const;
};
