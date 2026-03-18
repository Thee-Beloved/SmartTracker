#pragma once

#include <chrono>
#include <filesystem>
#include <string>
#include <vector>

namespace smart {

struct Expense {
    int id = 0;
    std::string category;
    std::string note;
    double amount = 0.0;
    std::chrono::system_clock::time_point when;

    static Expense fromCsvRow(std::string_view row);
    std::string toCsvRow() const;
    std::string formattedDate() const;
};

class Tracker {
public:
    explicit Tracker(const std::filesystem::path& dataRoot);

    void run();

private:
    std::filesystem::path dataRoot_;
    std::filesystem::path storeFile_;
    std::vector<Expense> expenses_;

    void load();
    void save();

    void showMenu(int selected);
    void addExpense();
    void listExpenses() const;
    void showSummary() const;
    void deleteExpense();

    int nextExpenseId() const;
};

} // namespace smart
