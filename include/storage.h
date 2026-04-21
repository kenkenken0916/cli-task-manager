#pragma once
#include <string>
#include <vector>
#include "task.h"

namespace storage {
    std::vector<Task> load(const std::string& path);
    void save(const std::string& path, const std::vector<Task>& tasks);
}
