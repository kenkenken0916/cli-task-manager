#include "storage.h"
#include "util.h"
#include <algorithm>
#include <iostream>
#include <sstream>

static const char* kFile = "tasks.db";

static void print_help() {
    std::cout
        << "Task Manager\n\n"
        << "Commands:\n"
        << "  add <text> [-p 1-5] [--due YYYY-MM-DD]\n"
        << "  list [--all|--done|--todo]\n"
        << "  done <id>\n"
        << "  remove <id>\n"
        << "  edit <id> <new text>\n"
        << "  search <keyword>\n"
        << "  stats\n";
}

static int next_id(const std::vector<Task>& tasks) {
    int m = 0;
    for (auto& t : tasks) m = std::max(m, t.id);
    return m + 1;
}

static void list_tasks(const std::vector<Task>& tasks, const std::string& mode) {
    for (const auto& t : tasks) {
        if (mode == "done" && !t.done) continue;
        if (mode == "todo" && t.done) continue;
        std::cout << t.id << ". [" << (t.done ? 'x' : ' ') << "] "
                  << "(P" << t.priority << ") " << t.text;
        if (!t.due_date.empty()) std::cout << "  due:" << t.due_date;
        std::cout << "\n";
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        print_help();
        return 0;
    }

    std::string cmd = argv[1];
    auto tasks = storage::load(kFile);

    if (cmd == "add") {
        if (argc < 3) {
            std::cerr << "Provide a task description.\n";
            return 1;
        }
        int priority = 3;
        std::string due;
        std::ostringstream oss;
        for (int i = 2; i < argc; ++i) {
            std::string arg = argv[i];
            if (arg == "-p" && i + 1 < argc) {
                priority = std::stoi(argv[++i]);
            } else if (arg == "--due" && i + 1 < argc) {
                due = argv[++i];
            } else {
                if (oss.tellp() > 0) oss << ' ';
                oss << arg;
            }
        }
        Task t;
        t.id = next_id(tasks);
        t.done = false;
        t.priority = std::max(1, std::min(5, priority));
        t.created_at = now_timestamp();
        t.due_date = due;
        t.text = trim(oss.str());
        tasks.push_back(t);
        storage::save(kFile, tasks);
        std::cout << "Added task #" << t.id << "\n";
    } else if (cmd == "list") {
        std::string mode = "all";
        if (argc >= 3) mode = argv[2] + 2; // skip "--"
        list_tasks(tasks, mode);
    } else if (cmd == "done") {
        if (argc < 3) return 1;
        int id = std::stoi(argv[2]);
        for (auto& t : tasks) if (t.id == id) t.done = true;
        storage::save(kFile, tasks);
        std::cout << "Marked done.\n";
    } else if (cmd == "remove") {
        if (argc < 3) return 1;
        int id = std::stoi(argv[2]);
        tasks.erase(std::remove_if(tasks.begin(), tasks.end(),
                                  [&](const Task& t){ return t.id == id; }),
                    tasks.end());
        storage::save(kFile, tasks);
        std::cout << "Removed.\n";
    } else if (cmd == "edit") {
        if (argc < 4) return 1;
        int id = std::stoi(argv[2]);
        std::ostringstream oss;
        for (int i = 3; i < argc; ++i) {
            if (i > 3) oss << ' ';
            oss << argv[i];
        }
        for (auto& t : tasks) if (t.id == id) t.text = trim(oss.str());
        storage::save(kFile, tasks);
        std::cout << "Edited.\n";
    } else if (cmd == "search") {
        if (argc < 3) return 1;
        std::string key = argv[2];
        for (auto& t : tasks) {
            if (t.text.find(key) != std::string::npos) {
                std::cout << t.id << ". [" << (t.done ? 'x' : ' ') << "] "
                          << t.text << "\n";
            }
        }
    } else if (cmd == "stats") {
        int done = 0;
        for (auto& t : tasks) if (t.done) done++;
        std::cout << "Total: " << tasks.size() << " | Done: " << done
                  << " | Todo: " << (tasks.size() - done) << "\n";
    } else {
        print_help();
    }

    return 0;
}
