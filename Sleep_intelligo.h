 #ifndef SLEEP_INTELLIGO_H
#define SLEEP_INTELLIGO_H

#include <string>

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
const double LOW_SLEEP_THRESHOLD = 3.0;
const std::string DAY_NAMES[DAYS_IN_WEEK] = {
    "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"
};

class UserProfile {
public:
    std::string username;
    int age = 0;
    std::string gender;      // "M" or "F"
    std::string ageCategory; // "Youth", "Adult", "Elder"
};

class WeeklySleepData {
public:
    double napHours[DAYS_IN_WEEK] = {0.0};
    double nightHours[DAYS_IN_WEEK] = {0.0};
    double dailyTotal[DAYS_IN_WEEK] = {0.0};
    std::string dayQuality[DAYS_IN_WEEK];

    double weeklyTotal = 0.0;
    double weeklyAverage = 0.0;
    int minDayIndex = 0;
    int maxDayIndex = 0;
    bool recorded = false;
};

class EvaluationResult {
public:
    double minRecommended = 0.0;
    double maxRecommended = 0.0;
    std::string status;
    std::string recommendation;
    bool isGoodPerformance = false;
};

// --- 11 Core Process Functions ---
// 1. User verification & age/gender classification
bool loadAndVerifyUser(UserProfile& profile, const std::string& infoFilename);
// 2. Last week's Monday-to-Monday date range
void getLastWeekDates();
// 3. 7-day nap/night input with < 3.0h typo validation
void inputDailySleepAndValidate(WeeklySleepData& data, const UserProfile& profile);
// 4. Weekly total, average, min day, max day
void calculateWeeklySummary(WeeklySleepData& data);
// 5. Query specific day quality (default Wednesday)
void querySpecificDayQuality(const WeeklySleepData& data);
// 6. Display 7-day table & weekly summary
void displayWeeklyStatistics(const WeeklySleepData& data, const UserProfile& profile);
// 7. Evaluate weekly average against age/gender target range
void evaluateSleepByCategoryAndGender(const WeeklySleepData& data,
                                      const UserProfile& profile,
                                      EvaluationResult& eval);
// 8. Display personalized recommendation
void displaySleepRecommendation(const EvaluationResult& eval);
// 9. Print formatted Good Performance Report
void generateGoodPerformanceReport(const UserProfile& profile,
                                   const WeeklySleepData& data,
                                   const EvaluationResult& eval);
// 10. Save weekly record block to sleep_records.txt
void saveWeeklyRecordToTxt(const UserProfile& profile,
                           const WeeklySleepData& data,
                           const EvaluationResult& eval,
                           const std::string& recordFilename);
// 11. Recall saved records from sleep_records.txt
void recallLastWeekRecordsFromTxt(const UserProfile& profile,
                                  const std::string& recordFilename);

// Session control helpers
void runPatientSession(UserProfile& profile,
                       WeeklySleepData& data,
                       EvaluationResult& eval,
                       const std::string& recordFilename);
bool promptAnotherPatient();
void printClosingMessage();

#endif

