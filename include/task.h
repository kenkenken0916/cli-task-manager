#pragma once
#include <string>

struct Task {
    int id = 0;
    bool done = false;
    int priority = 3; // 1 (high) - 5 (low)
    std::string created_at; // YYYY-MM-DD HH:MM:SS
    std::string due_date;   // YYYY-MM-DD (optional)
    std::string text;
};
