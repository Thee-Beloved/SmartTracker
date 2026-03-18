#include "tracker.h"

#ifdef _WIN32
#  include <windows.h>
#  include <conio.h>
#endif

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <optional>
#include <sstream>

namespace smart {

namespace {

std::string nowAsIso8601(std::chrono::system_clock::time_point tp) {
    std::time_t t = std::chrono::system_clock::to_time_t(tp);
    std::tm tm;
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%dT%H:%M:%S");
    return oss.str();
}

std::optional<std::string> trim(std::string_view s) {
    auto first = s.find_first_not_of(" \t\r\n");
    if (first == std::string_view::npos) return std::nullopt;
    auto last = s.find_last_not_of(" \t\r\n");
    return std::string(s.substr(first, last - first + 1));
}

} // namespace

Expense Expense::fromCsvRow(std::string_view row) {
    Expense e;
    std::vector<std::string_view> parts;
    size_t start = 0;
    while (start <= row.size()) {
        size_t comma = row.find(',', start);
        if (comma == std::string_view::npos) comma = row.size();
        parts.emplace_back(row.substr(start, comma - start));
        start = comma + 1;
    }

    if (parts.size() >= 5) {
        e.id = std::stoi(std::string(parts[0]));
        e.category = std::string(parts[1]);
        e.note = std::string(parts[2]);
        e.amount = std::stod(std::string(parts[3]));
        std::tm tm = {};
        std::string dateStr(parts[4]);
        std::istringstream iss{dateStr};
        iss >> std::get_time(&tm, "%Y-%m-%dT%H:%M:%S");
        if (!iss.fail()) {
            e.when = std::chrono::system_clock::from_time_t(std::mktime(&tm));
        } else {
            e.when = std::chrono::system_clock::now();
        }
    }

    return e;
}

std::string Expense::toCsvRow() const {
    std::ostringstream oss;
    oss << id << ','
        << category << ','
        << note << ','
        << std::fixed << std::setprecision(2) << amount << ','
        << nowAsIso8601(when);
    return oss.str();
}

std::string Expense::formattedDate() const {
    return nowAsIso8601(when);
}

namespace {

void enableAnsiColors() {
#ifdef _WIN32
    // Enable ANSI escape sequences on Windows console
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE) return;

    DWORD dwMode = 0;
    if (!GetConsoleMode(hOut, &dwMode)) return;

    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
#endif
}

void clearScreen() {
    // ANSI clear screen and move cursor to home
    std::cout << "\x1B[2J\x1B[H";
}

std::string bold(const std::string& s) {
    return "\x1B[1m" + s + "\x1B[0m";
}

std::string green(const std::string& s) {
    return "\x1B[32m" + s + "\x1B[0m";
}

std::string invert(const std::string& s) {
    return "\x1B[7m" + s + "\x1B[0m";
}

int getMenuSelection(int count) {
#ifdef _WIN32
    int selected = 0;
    while (true) {
        int ch = _getch();
        if (ch == 0 || ch == 0xE0) {
            int arrow = _getch();
            if (arrow == 72) { // up
                selected = (selected + count - 1) % count;
                return selected;
            }
            if (arrow == 80) { // down
                selected = (selected + 1) % count;
                return selected;
            }
        } else if (ch == 13) { // Enter
            return selected;
        } else if (ch == 'q' || ch == 'Q') {
            return count - 1; // treat q as "Exit"
        }
    }
#else
    int option{};
    std::cin >> option;
    return std::max(0, std::min(count - 1, option - 1));
#endif
}

} // namespace

Tracker::Tracker(const std::filesystem::path& dataRoot)
    : dataRoot_(dataRoot),
      storeFile_(dataRoot_ / "expenses.csv") {
    enableAnsiColors();

    if (!std::filesystem::exists(dataRoot_)) {
        std::filesystem::create_directories(dataRoot_);
    }
    load();
}

void Tracker::run() {
    int selection = 0;

    while (true) {
        showMenu(selection);
        selection = getMenuSelection(5);
        int option = selection + 1;

        switch (option) {
            case 1:
                addExpense();
                break;
            case 2:
                listExpenses();
                break;
            case 3:
                showSummary();
                break;
            case 4:
                deleteExpense();
                break;
            case 5:
                save();
                std::cout << "Goodbye!\n";
                return;
            default:
                std::cout << "Unknown option. Please try again.\n";
        }
    }
}

void Tracker::load() {
    expenses_.clear();
    if (!std::filesystem::exists(storeFile_)) {
        return;
    }

    std::ifstream in(storeFile_);
    if (!in) {
        std::cerr << "Failed to read " << storeFile_ << "\n";
        return;
    }

    std::string line;
    while (std::getline(in, line)) {
        auto t = trim(line);
        if (!t.has_value() || t->empty()) {
            continue;
        }
        expenses_.push_back(Expense::fromCsvRow(*t));
    }
}

void Tracker::save() {
    std::ofstream out(storeFile_, std::ios::trunc);
    if (!out) {
        std::cerr << "Failed to write " << storeFile_ << "\n";
        return;
    }

    for (auto const& e : expenses_) {
        out << e.toCsvRow() << '\n';
    }
}

void Tracker::showMenu(int selected) {
    clearScreen();
    const std::string title = bold(" SmartTracker ");
    std::cout << "+-------------------------------------+\n";
    std::cout << "|" << std::setw(37) << std::right << title << "|\n";
    std::cout << "+-------------------------------------+\n";

    auto row = [&](int idx, const std::string& label) {
        const std::string prefix = (selected == idx) ? invert(" ") : " ";
        const std::string suffix = (selected == idx) ? invert(" ") : " ";
        std::cout << "| " << prefix << green(std::to_string(idx + 1)) << ") " << label
                  << suffix << std::setw(21 - static_cast<int>(label.size())) << "" << "|\n";
    };

    row(0, "Add expense");
    row(1, "List expenses");
    row(2, "Show summary");
    row(3, "Delete expense");
    row(4, "Exit");

    std::cout << "+-------------------------------------+\n";
    std::cout << "(Use ↑/↓ and Enter; press Q to quit)\n";
}

void Tracker::addExpense() {
    Expense e;
    e.id = nextExpenseId();

    std::cout << "Category (e.g., food, transport): ";
    std::getline(std::cin, e.category);

    std::cout << "Note: ";
    std::getline(std::cin, e.note);

    std::cout << "Amount: ";
    std::cin >> e.amount;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    e.when = std::chrono::system_clock::now();
    expenses_.push_back(e);

    std::cout << "Added expense #" << e.id << " (" << e.category << ")\n";
}

void Tracker::listExpenses() const {
    if (expenses_.empty()) {
        std::cout << "No expenses recorded.\n";
        return;
    }

    std::cout << "\nID  | Date                | Category      | Amount   | Note\n";
    std::cout << "----+---------------------+---------------+----------+-----------------------------\n";
    for (auto const& e : expenses_) {
        std::cout << std::setw(3) << e.id << " | "
                  << std::setw(19) << e.formattedDate() << " | "
                  << std::setw(13) << e.category << " | "
                  << std::setw(8) << std::fixed << std::setprecision(2) << e.amount << " | "
                  << e.note << "\n";
    }
}

void Tracker::deleteExpense() {
    if (expenses_.empty()) {
        std::cout << "No expenses to delete.\n";
        return;
    }

    int id = 0;
    std::cout << "Enter expense ID to delete: ";
    std::cin >> id;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    auto it = std::find_if(expenses_.begin(), expenses_.end(),
                           [id](auto const& e) { return e.id == id; });
    if (it == expenses_.end()) {
        std::cout << "No expense found with ID " << id << "\n";
        return;
    }

    std::cout << "Deleting expense #" << id << " (" << it->category << ")\n";
    expenses_.erase(it);
}

void Tracker::showSummary() const {
    if (expenses_.empty()) {
        std::cout << "No expenses recorded.\n";
        return;
    }

    double total = 0.0;
    for (auto const& e : expenses_) {
        total += e.amount;
    }

    std::cout << "\n--- Summary ---\n";
    std::cout << "Total expenses: " << expenses_.size() << "\n";
    std::cout << "Total amount   : $" << std::fixed << std::setprecision(2) << total << "\n";

    // Show top category
    std::map<std::string, double> byCategory;
    for (auto const& e : expenses_) {
        byCategory[e.category] += e.amount;
    }

    auto maxIt = std::max_element(
        byCategory.begin(), byCategory.end(),
        [](auto const& a, auto const& b) { return a.second < b.second; });

    if (maxIt != byCategory.end()) {
        std::cout << "Top category : " << maxIt->first << " ($" << maxIt->second << ")\n";
    }
}

int Tracker::nextExpenseId() const {
    int maxId = 0;
    for (auto const& e : expenses_) {
        maxId = std::max(maxId, e.id);
    }
    return maxId + 1;
}

} // namespace smart
