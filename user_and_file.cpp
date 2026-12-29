#include "sleep_intelligo.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <ctime>
#include <iomanip>
#include <cctype>
#include <limits>
#include <cstdlib>
#include <cstring>

namespace {

// One saved record
struct SleepRecord {
    std::string username, gender, category, lowDay, highDay, status, advice;
    int age = 0;
    double total = 0.0, average = 0.0, lowHrs = 0.0, highHrs = 0.0;
};

/*
- Helper: trimText
- Purpose   : Removes leading and trailing whitespace characters from a string.
- Programmer(s): Member 4 (000004)
 */
std::string trimText(const std::string& text) {
    size_t start = text.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = text.find_last_not_of(" \t\r\n");
    return text.substr(start, end - start + 1);
}

/*
- Helper: exportReport
- Purpose   : Reads raw records from sleepData.txt and writes a formatted
-             table report to the target report file.
- Programmer(s): Member 4 (000004)
 */
void exportReport(const std::string& reportFilename) 
{
    std::ifstream inFile("sleepData.txt");

    if (!inFile) 
    {
        std::cout << "Unable to open data file.\n";
        return;
    }

    std::ofstream reportFile(reportFilename);

    if (!reportFile) 
    {
        std::cout << "Unable to create report file.\n";
        return;
    }

    reportFile << std::left << std::fixed << std::setprecision(2)
               << std::setw(15) << "Username" << std::setw(8) << "Gender"
               << std::setw(5) << "Age" << std::setw(15) << "Category"
               << std::setw(8) << "Total" << std::setw(9) << "Average"
               << std::setw(11) << "Lowest" << std::setw(7) << "Hrs"
               << std::setw(11) << "Highest" << std::setw(7) << "Hrs"
               << std::setw(27) << "Status" << "Recommendation\n";

    SleepRecord r;

    while (inFile >> std::quoted(r.username) >> std::quoted(r.gender) >> r.age
                  >> std::quoted(r.category) >> r.total >> r.average
                  >> std::quoted(r.lowDay) >> r.lowHrs
                  >> std::quoted(r.highDay) >> r.highHrs
                  >> std::quoted(r.status) >> std::quoted(r.advice)) {

        reportFile << std::setw(15) << r.username << std::setw(8) << r.gender
                   << std::setw(5) << r.age << std::setw(15) << r.category
                   << std::setw(8) << r.total << std::setw(9) << r.average
                   << std::setw(11) << r.lowDay << std::setw(7) << r.lowHrs
                   << std::setw(11) << r.highDay << std::setw(7) << r.highHrs
                   << std::setw(27) << r.status << r.advice << '\n';
    }

    if (!inFile.eof()) 
    {
        std::cout << "Error reading sleep data.\n";
    } 
    else 
    {
        std::cout << "Report saved to " << reportFilename << ".\n";
    }
} // End of exportReport()

} // End of anonymous namespace
/*
- Function: loadAndVerifyUser
- Purpose   : Verifies the entered username against userinfo.txt, sets gender,
-             prompts for age, and prints the user profile summary.
- Programmer(s): Member 1 (000001)
 */

bool loadAndVerifyUser(UserProfile& profile, const std::string& infoFilename) 
{
    std::ifstream file(infoFilename);

    if (!file.is_open()) 
    {
        std::cout << "Error: Unable to open " << infoFilename << ".\n";
        return false;
    }

    std::string inputName;
    std::cout << "\nEnter username: ";
    std::getline(std::cin >> std::ws, inputName);
    inputName = trimText(inputName);

    std::string line;
    bool found = false;

    while (std::getline(file, line)) 
    {
        if (trimText(line).empty()) continue;

        std::stringstream ss(line);
        std::string fileUser, fileGender;

        if (std::getline(ss, fileUser, ',') && std::getline(ss, fileGender)) 
        {
            if (trimText(fileUser) == inputName) 
            {
                std::string g = trimText(fileGender);

                if (!g.empty() &&
                    (std::toupper(static_cast<unsigned char>(g[0])) == 'F')) 
                {
                    profile.setIdentity(inputName, "F");
                }
                else 
                {
                    profile.setIdentity(inputName, "M");
                }

                found = true;
                break;
            }
        }
    }

    file.close();

    if (!found) 
    {
        std::cout << "Username \"" << inputName
                  << "\" not found in " << infoFilename << ".\n";
        return false;
    }

    std::cout << "Username verified!\n";

    profile.setAge(readNumber<int>("Enter age (1-120): ", 1, 120));

    std::cout << "\n--- USER PROFILE ---\n";
    std::cout << "Username     : " << profile.getUsername() << "\n";
    std::cout << "Gender       : " << profile.getGender() << "\n";
    std::cout << "Age          : " << profile.getAge() << "\n";
    std::cout << "Age Category : " << profile.getAgeCategory() << "\n";

    return true;
}
/*
- Function: getLastWeekDates
- Purpose   : Computes and prints last week's Monday-to-Monday date range.
- Programmer(s): Member 1 (000001)
 */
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

/*
- Function: saveWeeklyRecordToTxt
- Purpose   : Appends the current weekly summary to sleepData.txt, exports the
-             formatted report, saves a binary backup, and logs activity.
- Programmer(s): Member 4 (000004)
 */
void saveWeeklyRecordToTxt(const UserProfile& profile,const WeeklySleepData& data,const EvaluationResult& eval,const std::string& recordFilename) 
{

    if (!data.isRecorded()) 
    {
        std::cout << "No sleep data recorded yet. Choose Option 1 first.\n";
        return;
    }

    if (eval.getStatus().empty()) 
    {
        std::cout << "Choose Option 4 (evaluate) before saving.\n";
        return;
    }

    std::ofstream outFile("sleepData.txt", std::ios::app);

    if (!outFile) 
    {
        std::cout << "Unable to create data file.\n";
        return;
    }

    outFile << std::quoted(profile.getUsername()) << ' '
            << std::quoted(profile.getGender()) << ' '
            << profile.getAge() << ' '
            << std::quoted(profile.getAgeCategory()) << ' '
            << data.getTotal() << ' '
            << data.getAverage() << ' '
            << std::quoted(DAY_NAMES[data.getMinDay()]) << ' '
            << data.getDailyTotal(data.getMinDay()) << ' '
            << std::quoted(DAY_NAMES[data.getMaxDay()]) << ' '
            << data.getDailyTotal(data.getMaxDay()) << ' '
            << std::quoted(eval.getStatus()) << ' '
            << std::quoted(eval.getRecommendation()) << '\n';

    outFile.close();

    exportReport(recordFilename);
    saveBinaryRecord(profile, data);
    writeLog(profile.getUsername());
}
/*
- Function: recallLastWeekRecordsFromTxt
- Purpose   : Displays binary backup records and recalls saved text records
-             for the current user or all users.
- Programmer(s): Member 4 (000004)
 */
void recallLastWeekRecordsFromTxt(const UserProfile& profile,
                                  const std::string& recordFilename) 
{
    (void)recordFilename;

    std::ifstream inFile("sleepData.txt");

    if (!inFile)
    {
        std::cout << "No saved records found (sleepData.txt does not exist yet).\n";
        return;
    }

    showBinaryBackup(profile);

    char choice = readChoice(
        "Recall (C) current user or (A) all users? (C/A): ", "CA"
    );

    SleepRecord r;
    bool foundAny = false;

    std::cout << "\n--- SAVED RECORDS ---\n";

    while (inFile >> std::quoted(r.username) >> std::quoted(r.gender) >> r.age
                  >> std::quoted(r.category) >> r.total >> r.average
                  >> std::quoted(r.lowDay) >> r.lowHrs
                  >> std::quoted(r.highDay) >> r.highHrs
                  >> std::quoted(r.status) >> std::quoted(r.advice)) 
    {

        if (choice == 'A' || r.username == profile.getUsername()) 
        {
            foundAny = true;

            std::cout << std::fixed << std::setprecision(2)
                      << "User: " << r.username << " (" << r.gender
                      << ", " << r.age << ", " << r.category << ")\n"
                      << "Total: " << r.total << " hrs | Avg: "
                      << r.average << " hrs/day\n"
                      << "Lowest: " << r.lowDay << " (" << r.lowHrs
                      << " hrs) | "
                      << "Highest: " << r.highDay << " (" << r.highHrs
                      << " hrs)\n"
                      << "Status: " << r.status << "\n"
                      << "Recommendation: " << r.advice << "\n\n";
        }
    }

    if (!foundAny) 
    {
        std::cout << "No matching records found.\n";
    }
}
/*
- Helper: promptAnotherPatient
- Purpose   : Prompts whether another patient session should be started (Y/N).
- Programmer(s): Member 1 (000001)
 */
bool promptAnotherPatient() 
{
    return readChoice("\nAnother patient? (Y/N): ", "YN") == 'Y';
}
/*
- Function: printClosingMessage
- Purpose   : Displays the exit/farewell message for the application.
- Programmer(s): Member 1 (000001)
 */
void printClosingMessage() 
{
    std::cout << "\nThank you for using Sleep Intelligo. Sleep well!\n";
}
/*
- Function: printWelcomeMessage
- Purpose   : Displays the opening banner for Sleep Intelligo.
- Programmer(s): Member 1 (000001)
 */
void printWelcomeMessage() 
{
    std::cout << "=== WELCOME TO SLEEP INTELLIGO ===\n";
}
/*
- Helper: readChoice
- Purpose   : Reads and validates a single-character choice against allowed
-             options (case-insensitive).
- Programmer(s): Member 1-4 (000001-000004)
 */
char readChoice(const std::string& prompt, const std::string& allowed) 
{
    std::string line;

    while (true) 
    {
        std::cout << prompt;

        if (!std::getline(std::cin, line)) 
        {
            std::exit(0);
        }

        line = trimText(line);

        if (line.size() == 1) 
        {
            char c = static_cast<char>(
                std::toupper(static_cast<unsigned char>(line[0]))
            );

            if (allowed.find(c) != std::string::npos) {
                return c;
            }
        }

        std::cout << "Invalid input. Please enter one of: "
                  << allowed << "\n";
    }
} 

// ==========================================
// BINARY BACKUP STRUCTURE
// ==========================================

struct BinarySleepBackup
{
    char username[100];
    char gender[10];
    char category[20];

    int age;

    double hours[DAYS_IN_WEEK][SLEEP_TYPES];

    double total;
    double average;

    int minDay;
    int maxDay;
};


/*
- Function: saveBinaryRecord
- Purpose   : Appends a fixed-layout binary backup record to sleep_backup.dat.
- Programmer(s): Member 4 (000004)
 */
void saveBinaryRecord(const UserProfile& profile,
                      const WeeklySleepData& data)
{
    std::ofstream file("sleep_backup.dat", std::ios::binary | std::ios::app);

    if (!file)
    {
        std::cout << "Unable to save binary backup.\n";
        return;
    }

    BinarySleepBackup backup = {};

    std::strncpy(backup.username,
                 profile.getUsername().c_str(),
                 sizeof(backup.username) - 1);

    std::strncpy(backup.gender,
                 profile.getGender().c_str(),
                 sizeof(backup.gender) - 1);

    std::strncpy(backup.category,
                 profile.getAgeCategory().c_str(),
                 sizeof(backup.category) - 1);

    backup.age = profile.getAge();

    for (int i = 0; i < DAYS_IN_WEEK; i++)
    {
        for (int j = 0; j < SLEEP_TYPES; j++)
        {
            backup.hours[i][j] = data.getHours(i, j);
        }
    }

    backup.total = data.getTotal();
    backup.average = data.getAverage();

    backup.minDay = data.getMinDay();
    backup.maxDay = data.getMaxDay();

    file.write(reinterpret_cast<const char*>(&backup),
               sizeof(backup));

    if (file)
        std::cout << "Binary backup saved successfully.\n";
    else
        std::cout << "Error saving binary backup.\n";
}


/*
- Function: showBinaryBackup
- Purpose   : Reads sleep_backup.dat and prints saved binary backup entries
-             matching the active user.
- Programmer(s): Member 4 (000004)
 */

void showBinaryBackup(const UserProfile& profile)
{
    std::ifstream file("sleep_backup.dat", std::ios::binary);

    if (!file)
    {
        std::cout << "No binary backup found.\n";
        return;
    }

    BinarySleepBackup backup = {};

    bool found = false;

    std::cout << "\n--- BINARY BACKUP RECORDS ---\n";

    while (file.read(reinterpret_cast<char*>(&backup),
                     sizeof(backup)))
    {
        if (profile.getUsername() == backup.username)
        {
            found = true;

            std::cout << std::fixed << std::setprecision(2);

            std::cout << "\nUsername : " << backup.username << "\n";
            std::cout << "Gender   : " << backup.gender << "\n";
            std::cout << "Age      : " << backup.age << "\n";
            std::cout << "Category : " << backup.category << "\n";

            std::cout << "Total    : "
                      << backup.total << " hrs\n";

            std::cout << "Average  : "
                      << backup.average << " hrs/day\n";

            std::cout << "Lowest Day  : "
                      << DAY_NAMES[backup.minDay] << "\n";

            std::cout << "Highest Day : "
                      << DAY_NAMES[backup.maxDay] << "\n";
        }
    }

    if (!found)
        std::cout << "No binary backup found for this user.\n";

    file.close();
}

/*
- Function: writeLog
- Purpose   : Appends a log line recording that a sleep record was saved for
-             the user in sleep_log.txt.
- Programmer(s): Member 4 (000004)
 */
void writeLog(const std::string& username)
{
    std::ofstream file("sleep_log.txt", std::ios::app);

    if (!file)
    {
        std::cout << "Unable to open log file.\n";
        return;
    }

    file << "Sleep record saved for user: "
         << username << "\n";

    file.close();

    std::cout << "User activity logged successfully.\n";
}

