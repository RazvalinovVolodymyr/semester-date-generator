#include <iostream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <iomanip>  

bool is_leap(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int days_in_month(int month, int year) {
    if (month == 2) return is_leap(year) ? 29 : 28;
    if (month == 4 || month == 6 || month == 9 || month == 11) return 30;
    return 31;
}

int get_weekday(int day, int month, int year) {
    if (month < 3) { month += 12; year -= 1; }
    int k = year % 100;
    int j = year / 100;
    int h = (day + 13 * (month + 1) / 5 + k + k / 4 + j / 4 + 5 * j) % 7;
    return ((h + 5) % 7) + 1;
}

bool read_date_safe(const std::string& prompt, int &day, int &month, int &year) {
    std::string input;
    std::cout << prompt;
    std::getline(std::cin, input);

    std::replace(input.begin(), input.end(), '.', ' ');
    std::istringstream iss(input);

    if (!(iss >> day >> month >> year)) {
        std::cout << "Nevernyy format daty!\n";
        return false;
    }
    return true;
}

std::vector<int> read_weekdays() {
    std::string line;
    std::getline(std::cin, line);
    for (char &c : line) if (c == ',') c = ' ';

    std::istringstream iss(line);
    std::vector<int> weekdays;
    int wd;
    while (iss >> wd) {
        if (wd >= 1 && wd <= 7) weekdays.push_back(wd);
    }

    std::sort(weekdays.begin(), weekdays.end());
    weekdays.erase(std::unique(weekdays.begin(), weekdays.end()), weekdays.end());
    return weekdays;
}

void fill_data() {
    int start_day, start_month, start_year;
    int end_day, end_month, end_year;

    if (!read_date_safe("Vvedite datu nachala (DD.MM.YYYY): ", start_day, start_month, start_year)) return;
    if (!read_date_safe("Vvedite datu kontsa (DD.MM.YYYY): ", end_day, end_month, end_year)) return;

    std::cout << "Vvedite dni nedeli (1=Pn ... 7=Vs): ";
    std::vector<int> target_weekdays = read_weekdays();
    if (target_weekdays.empty()) {
        std::cout << "Net korrektnykh dnej nedeli!\n";
        return;
    }

    std::cout << "\nRezul'taty:\n";

    int day = start_day, month = start_month, year = start_year;
    while (year < end_year || (year == end_year && (month < end_month || (month == end_month && day <= end_day)))) {
        int weekday = get_weekday(day, month, year);
        if (std::find(target_weekdays.begin(), target_weekdays.end(), weekday) != target_weekdays.end()) {
            std::cout << std::setfill('0') << std::setw(2) << day << "."
                      << std::setw(2) << month << "."
                      << year << "\n";
        }

        day++;
        if (day > days_in_month(month, year)) {
            day = 1;
            month++;
            if (month > 12) {
                month = 1;
                year++;
            }
        }
    }

    std::cout << "Gotovo.\n";
}