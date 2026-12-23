#pragma once
#include "Repository.h"
#include <vector>

class RepositoryChecker {
private:
    std::vector<std::string> allowed;

public:
    bool loadAllowed(const std::string& path);
    bool isAllowed(const std::string& url) const;
    std::string checkRepositories(const std::vector<Repository>& repos) const;
    bool saveReport(const std::string& path, const std::string& report) const;
};
