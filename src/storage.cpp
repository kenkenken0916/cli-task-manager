#include "storage.h"
#include "util.h"
#include <fstream>
#include <sstream>

// Format: id|done|priority|created_at|due_date|text

static std::vector<std::string> split(const std::string& s, char delim) {
    std::vector<std::string> out;
    std::stringstream ss(s);
    std::string item;
    while (std::getline(ss, item, delim)) out.push_back(item);
    return out;
}

std::vector<Task> storage::load(const std::string& path) {
    std::vector<Task> tasks;
    std::ifstream in(path);
    std::string line;
    while (std::getline(in, line)) {
        auto parts = split(line, '|');
        if (parts.size() < 6) continue;
        Task t;
        t.id = std::stoi(parts[0]);
        t.done = (parts[1] == "1");
        t.priority = std::stoi(parts[2]);
        t.created_at = parts[3];
        t.due_date = parts[4];
        t.text = parts[5];
        tasks.push_back(t);
    }
    return tasks;
}

void storage::save(const std::string& path, const std::vector<Task>& tasks) {
    std::ofstream out(path, std::ios::trunc);
    for (const auto& t : tasks) {
        out << t.id << '|'
            << (t.done ? '1' : '0') << '|'
            << t.priority << '|'
            << t.created_at << '|'
            << t.due_date << '|'
            << t.text << "\n";
    }
}
