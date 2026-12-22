#include "sleep_intelligo.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <ctime>
#include <iomanip>
#include <cctype>
#include <limits>

namespace {

// One saved record
struct SleepRecord {
    std::string username, gender, category, lowDay, highDay, status, advice;
    int age = 0;
    double total = 0.0, average = 0.0, lowHrs = 0.0, highHrs = 0.0;
};

// Helper: Trim leading/trailing whitespace from a string.
std::string trimText(const std::string& text) {
    size_t start = text.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = text.find_last_not_of(" \t\r\n");
    return text.substr(start, end - start + 1);
}

// Read sleepData.txt and write the neat report
void exportReport(const std::string& reportFilename) {
    std::ifstream inFile("sleepData.txt");
    if (!inFile) {
        std::cout << "Unable to open data file.\n";
        return;
    }

    std::ofstream reportFile(reportFilename);
    if (!reportFile) {
        std::cout << "Unable to create report file.\n";
        return;
    }

    reportFile << std::left << std::fixed << std::setprecision(2)
               << std::setw(15) << "Username" << std::setw(8) << "Gender"
               << std::setw(5) << "Age" << std::setw(15) << "Category"
               << std::setw(8) << "Total" << std::setw(9) << "Average"
               << std::setw(11) << "Lowest" << std::setw(7) << "Hrs"
               << std::setw(11) << "Highest" << std::setw(7) << "Hrs"
               << std::setw(33) << "Status" << "Recommendation\n";

    int count = 0;
    SleepRecord r;
    while (inFile >> std::quoted(r.username) >> std::quoted(r.gender) >> r.age
                  >> std::quoted(r.category) >> r.total >> r.average
                  >> std::quoted(r.lowDay) >> r.lowHrs
                  >> std::quoted(r.highDay) >> r.highHrs
                  >> std::quoted(r.status) >> std::quoted(r.advice)) {
        ++count;
        reportFile << std::left
                   << std::setw(15) << r.username << std::setw(8) << r.gender
                   << std::setw(5) << r.age << std::setw(15) << r.category
                   << std::setw(8) << r.total << std::setw(9) << r.average
                   << std::setw(11) << r.lowDay << std::setw(7) << r.lowHrs
                   << std::setw(11) << r.highDay << std::setw(7) << r.highHrs
                   << std::setw(33) << r.status << r.advice << '\n';
    }

    if (count == 0) {
        std::cout << "Warning: sleepData.txt had 0 readable records.\n";
    } else if (!inFile.eof()) {
        std::cout << "Error reading sleep data after " << count << " record(s).\n";
    } else {
        std::cout << "Report saved to " << reportFilename << " (" << count << " record(s)).\n";
    }
}

} // namespace

bool loadAndVerifyUser(UserProfile& profile, const std::string& infoFilename) {
    std::ifstream file(infoFilename);
    if (!file.is_open()) {
        std::cout << "Error: Unable to open " << infoFilename << ".\n";
        return false;
    }

    std::string inputName;
    std::cout << "\nEnter username: ";
    std::getline(std::cin >> std::ws, inputName);
    inputName = trimText(inputName);

    std::string line;
    bool found = false;
    while (std::getline(file, line)) {
        if (trimText(line).empty()) continue;
        std::stringstream ss(line);
        std::string fileUser, fileGender;
        if (std::getline(ss, fileUser, ',') && std::getline(ss, fileGender)) {
            if (trimText(fileUser) == inputName) {
                profile.username = inputName;
                std::string g = trimText(fileGender);
                if (!g.empty() && (std::toupper(static_cast<unsigned char>(g[0])) == 'F')) {
                    profile.gender = "F";
                } else {
                    profile.gender = "M";
                }
                found = true;
                break;
            }
        }
    }
    file.close();

    if (!found) {
        std::cout << "Username \"" << inputName << "\" not found in " << infoFilename << ".\n";
        return false;
    }

    std::cout << "Username verified!\n";
    while (true) {
        std::cout << "Enter age (1-120): ";
        if (std::cin >> profile.age && profile.age >= 1 && profile.age <= 120) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            break;
        }
        std::cout << "Invalid age. Please enter an integer between 1 and 120.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    if (profile.age < 25) {
        profile.ageCategory = "Youth";
    } else if (profile.age <= 59) {
        profile.ageCategory = "Adult";
    } else {
        profile.ageCategory = "Elder";
    }

    std::cout << "\n--- USER PROFILE ---\n";
    std::cout << "Username     : " << profile.username << "\n";
    std::cout << "Gender       : " << profile.gender << "\n";
    std::cout << "Age          : " << profile.age << "\n";
    std::cout << "Age Category : " << profile.ageCategory << "\n";
    return true;
}

void getLastWeekDates() {
    std::time_t now = std::time(nullptr);
    std::tm current = *std::localtime(&now);

    int daysSinceMonday = (current.tm_wday + 6) % 7;
    std::tm lastMonday = current;
    lastMonday.tm_mday -= (daysSinceMonday + 7);
    std::mktime(&lastMonday);

    std::tm thisMonday = lastMonday;
    thisMonday.tm_mday += 7;
    std::mktime(&thisMonday);

    std::cout << "Last Week Date Range: "
              << std::put_time(&lastMonday, "%d/%m/%Y")
              << " - "
              << std::put_time(&thisMonday, "%d/%m/%Y")
              << "\n";
}

// Function 10 (updated): Append raw record to sleepData.txt, then export formatted report.
void saveWeeklyRecordToTxt(const UserProfile& profile,
                           const WeeklySleepData& data,
                           const EvaluationResult& eval,
                           const std::string& recordFilename) {
    if (!data.recorded) {
        std::cout << "No sleep data recorded yet. Choose Option 1 first.\n";
        return;
    }

    std::ofstream outFile("sleepData.txt", std::ios::app);
    if (!outFile) {
        std::cout << "Unable to create data file.\n";
        return;
    }

    outFile << std::quoted(profile.username) << ' '
            << std::quoted(profile.gender) << ' '
            << profile.age << ' '
            << std::quoted(profile.ageCategory) << ' '
            << data.weeklyTotal << ' ' << data.weeklyAverage << ' '
            << std::quoted(DAY_NAMES[data.minDayIndex]) << ' '
            << data.dailyTotal[data.minDayIndex] << ' '
            << std::quoted(DAY_NAMES[data.maxDayIndex]) << ' '
            << data.dailyTotal[data.maxDayIndex] << ' '
            << std::quoted(eval.status) << ' '
            << std::quoted(eval.recommendation) << '\n';

    if (!outFile.good()) {
        std::cout << "Error writing to sleepData.txt.\n";
        return;
    }
    outFile.close();

    exportReport(recordFilename);
}

void recallLastWeekRecordsFromTxt(const UserProfile& profile,
                                  const std::string& recordFilename) {
    (void)recordFilename;
    std::ifstream inFile("sleepData.txt");
    if (!inFile) {
        std::cout << "No saved records found (sleepData.txt does not exist yet).\n";
        return;
    }

    char choice = 'C';
    while (true) {
        std::cout << "Recall records for (C) Current user [" << profile.username
                  << "] or (A) All users? (C/A): ";
        if (std::cin >> choice) {
            choice = static_cast<char>(std::toupper(static_cast<unsigned char>(choice)));
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            if (choice == 'C' || choice == 'A') break;
        }
        std::cout << "Invalid choice. Please enter C or A.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    SleepRecord r;
    bool foundAny = false;
    std::cout << "\n--- SAVED RECORDS ---\n";
    while (inFile >> std::quoted(r.username) >> std::quoted(r.gender) >> r.age
                  >> std::quoted(r.category) >> r.total >> r.average
                  >> std::quoted(r.lowDay) >> r.lowHrs
                  >> std::quoted(r.highDay) >> r.highHrs
                  >> std::quoted(r.status) >> std::quoted(r.advice)) {
        if (choice == 'A' || r.username == profile.username) {
            foundAny = true;
            std::cout << std::fixed << std::setprecision(2)
                      << "User: " << r.username << " (" << r.gender << ", " << r.age << ", " << r.category << ")\n"
                      << "Total: " << r.total << " hrs | Avg: " << r.average << " hrs/day\n"
                      << "Lowest: " << r.lowDay << " (" << r.lowHrs << " hrs) | "
                      << "Highest: " << r.highDay << " (" << r.highHrs << " hrs)\n"
                      << "Status: " << r.status << "\n"
                      << "Recommendation: " << r.advice << "\n\n";
        }
    }

    if (!foundAny) {
        std::cout << "No matching records found.\n";
    }
}

bool promptAnotherPatient() {
    char ans;
    while (true) {
        std::cout << "\nAnother patient? (Y/N): ";
        if (std::cin >> ans) {
            ans = static_cast<char>(std::toupper(static_cast<unsigned char>(ans)));
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            if (ans == 'Y') return true;
            if (ans == 'N') return false;
        }
        std::cout << "Invalid input. Please enter Y or N.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

void printClosingMessage() {
    std::cout << "\nThank you for using Sleep Intelligo. Sleep well!\n";
}