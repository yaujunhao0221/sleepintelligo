#ifndef SLEEP_INTELLIGO_H
#define SLEEP_INTELLIGO_H

#include <string>
#include <cstdlib>
#include <iostream>
#include <sstream>


/*
 * ============================================================================
 * Project Title : Sleep Intelligo (Weekly Sleep Tracker & Analyzer)
 * Course        : EEE123 - Computer Programming for Engineers (Sem I 2026/2027)
 * Programmers   : Member 1 (000001), Member 2 (000002),
 *                 Member 3 (000003), Member 4 (000004)
 *
 * ASSUMPTIONS:
 * 1. Tracking follows a fixed 7-day cycle (Monday to Sunday).
 * 2. Daily nap and night sleep hours are each bounded within [0.0, 24.0].
 * 3. Age categories: Youth (<25), Adult (25-59), Elder (>=60).
 * 4. A daily total < 3.0 hours triggers a typo check (Key in wrongly? Y/N).
 * 5. userinfo.txt stores records in "Username,Gender" format (one per line).
 * ============================================================================
 */

const int DAYS_IN_WEEK = 7;
const int SLEEP_TYPES = 2;
const int NAP = 0;
const int NIGHT = 1;
const double LOW_SLEEP_THRESHOLD = 3.0;
const std::string DAY_NAMES[DAYS_IN_WEEK] = {
    "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"
};

class UserProfile {
private:
    std::string username;
    int age = 0;
    std::string gender;      // "M" or "F"
    std::string ageCategory; // "Youth", "Adult", "Elder"
public:
    UserProfile();

    void setIdentity(const std::string& name, const std::string& g);
    void setAge(int newAge);

    const std::string& getUsername() const;
    const std::string& getGender() const;
    const std::string& getAgeCategory() const;
    int getAge() const;
};

class WeeklySleepData {
private:
    double hours[DAYS_IN_WEEK][SLEEP_TYPES];
    double weeklyTotal, weeklyAverage;
    int minDayIndex, maxDayIndex;
    unsigned int lowDays;
    bool recorded;

public:
    WeeklySleepData();

    void setDay(int day, double nap, double night);
    void setSummary(double total, double average,
                    int minDay, int maxDay);

    double getHours(int day, int type) const;
    double getDailyTotal(int day) const;
    std::string getQuality(int day) const;

    double getTotal() const;
    double getAverage() const;
    int getMinDay() const;
    int getMaxDay() const;

    bool isLowDay(int day) const;
    bool isRecorded() const;
};

class EvaluationResult {
private:
    double minRecommended, maxRecommended;
    std::string status, recommendation;
    bool good;

public:
   EvaluationResult();

    void setRange(double low, double high);
    void setResult(const std::string& s,
                   const std::string& r, bool isGood);
    void reset();

    double getMin() const;
    double getMax() const;

    const std::string& getStatus() const;
    const std::string& getRecommendation() const;

    bool isGood() const;
};

// Template function for input validation
template <typename T>
T readNumber(const std::string& prompt, T minValue, T maxValue) {
    std::string line;

    while (true) {
        std::cout << prompt;

        if (!std::getline(std::cin, line))
            std::exit(0);

        std::stringstream ss(line);
        T value;
        char extra;

        if (ss >> value && !(ss >> extra) &&
            value >= minValue && value <= maxValue)
            return value;

        std::cout << "Invalid input. Enter a value from "
                  << minValue << " to " << maxValue << ".\n";
    }
}

// Function for Y/N input validation
char readChoice(const std::string& prompt,
                const std::string& allowed);

// --- Core Process Functions ---

// 1. Welcome message
void printWelcomeMessage();

// 2. User verification & age/gender classification
bool loadAndVerifyUser(UserProfile& profile,
                       const std::string& infoFilename);

// 3. Last week's Monday-to-Monday date range
void getLastWeekDates();

// 4. 7-day nap/night input with < 3.0h typo validation
void inputDailySleepAndValidate(WeeklySleepData& data,
                                const UserProfile& profile);

// 5. Weekly total, average, min day, max day
void calculateWeeklySummary(WeeklySleepData& data);

// 6. Find minimum and maximum values
void findMinMax(const double* values, int size,
                int* minIndex, int* maxIndex);

// 7. Query specific day quality
void querySpecificDayQuality(const WeeklySleepData& data);

// 8. Display 7-day table & weekly summary
void displayWeeklyStatistics(const WeeklySleepData& data,
                             const UserProfile& profile);

// 9. Evaluate weekly average against age/gender target range
void evaluateSleepByCategoryAndGender(
    const WeeklySleepData& data,
    const UserProfile& profile,
    EvaluationResult& eval);

// 10. Display evaluation
void displayEvaluation(const WeeklySleepData& data,
                       const EvaluationResult& eval);

// 11. Display personalized recommendation
void displaySleepRecommendation(const EvaluationResult& eval);

// 12. Print formatted Good Performance Report
void generateGoodPerformanceReport(
    const UserProfile& profile,
    const WeeklySleepData& data,
    const EvaluationResult& eval);

// 13. Save weekly record to text file
void saveWeeklyRecordToTxt(
    const UserProfile& profile,
    const WeeklySleepData& data,
    const EvaluationResult& eval,
    const std::string& recordFilename);

// 14. Save binary backup
void saveBinaryRecord(const UserProfile& profile,
                      const WeeklySleepData& data);

// 15. Display binary backup
void showBinaryBackup(const UserProfile& profile);

// 16. Write username to log file
void writeLog(const std::string& username);

// 17. Recall saved records from text file
void recallLastWeekRecordsFromTxt(
    const UserProfile& profile,
    const std::string& recordFilename);

// Session control helpers
void runPatientSession(
    UserProfile& profile,
    WeeklySleepData& data,
    EvaluationResult& eval,
    const std::string& recordFilename);

bool promptAnotherPatient();

void printClosingMessage();

#endif

