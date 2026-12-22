#include "sleep_intelligo.h"
#include <iostream>
#include <iomanip>
#include <cctype>
#include <limits>

/*
 * Function 3: inputDailySleepAndValidate
 * Purpose   : Prompts user for 7 days of nap and night sleep hours (0.0-24.0),
 *             validates totals < 3.0 hours with a Y/N re-entry prompt, and
 *             triggers weekly summary calculation.
 * Programmer(s): Member 2 (000002)
 */
void inputDailySleepAndValidate(WeeklySleepData& data, const UserProfile& profile) {
    std::cout << "\n--- Enter 7-Day Sleep Data for " << profile.username << " ---\n";
    for (int i = 0; i < DAYS_IN_WEEK; ++i) {
        while (true) {
            double nap = 0.0, night = 0.0;

            while (true) {
                std::cout << DAY_NAMES[i] << " - Nap hours (0.0-24.0): ";
                if (std::cin >> nap && nap >= 0.0 && nap <= 24.0) break;
                std::cout << "  Invalid input. Enter a number from 0.0 to 24.0.\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }

            while (true) {
                std::cout << DAY_NAMES[i] << " - Night sleep hours (0.0-24.0): ";
                if (std::cin >> night && night >= 0.0 && night <= 24.0) break;
                std::cout << "  Invalid input. Enter a number from 0.0 to 24.0.\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }

            double total = nap + night;
            if (total > 24.0) {
                std::cout << "  Total sleep (" << total << " hrs) exceeds 24 hours. Please re-enter "
                          << DAY_NAMES[i] << ".\n";
                continue;
            }

            if (total < LOW_SLEEP_THRESHOLD) {
                char wrong = 'N';
                while (true) {
                    std::cout << "  Warning: Total sleep is " << total
                              << " hrs (< 3.0 hrs). Key in wrongly? (Y/N): ";
                    if (std::cin >> wrong) {
                        wrong = static_cast<char>(std::toupper(static_cast<unsigned char>(wrong)));
                        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                        if (wrong == 'Y' || wrong == 'N') break;
                    }
                    std::cout << "  Please enter Y or N.\n";
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                }
                if (wrong == 'Y') continue;
                std::cout << "  Note: Please take a nap and examine next week.\n";
            }

            data.napHours[i] = nap;
            data.nightHours[i] = night;
            data.dailyTotal[i] = total;

            if (total < 6.0) data.dayQuality[i] = "Insufficient";
            else if (total <= 9.0) data.dayQuality[i] = "Good";
            else data.dayQuality[i] = "Oversleep";
            break;
        }
    }
    data.recorded = true;
    calculateWeeklySummary(data);
    std::cout << "\n7-day sleep data recorded successfully.\n";
}

/*
 * Function 4: calculateWeeklySummary
 * Purpose   : Computes weekly total, average, and indices of minimum and
 *             maximum daily sleep durations.
 * Programmer(s): Member 2 (000002)
 */
void calculateWeeklySummary(WeeklySleepData& data) {
    double sum = 0.0;
    int minIdx = 0, maxIdx = 0;

    for (int i = 0; i < DAYS_IN_WEEK; ++i) {
        sum += data.dailyTotal[i];
        if (data.dailyTotal[i] < data.dailyTotal[minIdx]) minIdx = i;
        if (data.dailyTotal[i] > data.dailyTotal[maxIdx]) maxIdx = i;
    }

    data.weeklyTotal = sum;
    data.weeklyAverage = sum / DAYS_IN_WEEK;
    data.minDayIndex = minIdx;
    data.maxDayIndex = maxIdx;
}

/*
 * Function 5: querySpecificDayQuality
 * Purpose   : Displays nap, night, total sleep, and quality rating for a
 *             user-selected day (defaults to Wednesday on empty input).
 * Programmer(s): Member 2 (000002)
 */
void querySpecificDayQuality(const WeeklySleepData& data) {
    if (!data.recorded) {
        std::cout << "No sleep data recorded yet. Choose Option 1 first.\n";
        return;
    }

    std::string input;
    std::cout << "Enter day name (e.g. Wednesday, or press Enter for Wednesday): ";
    std::getline(std::cin, input);

    int idx = 2; // Default Wednesday
    if (!input.empty()) {
        std::string lowerInput = input;
        for (char& c : lowerInput) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        bool matched = false;
        for (int i = 0; i < DAYS_IN_WEEK; ++i) {
            std::string lowerDay = DAY_NAMES[i];
            for (char& c : lowerDay) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
            if (lowerInput == lowerDay) {
                idx = i;
                matched = true;
                break;
            }
        }
        if (!matched) {
            std::cout << "Day not recognized. Defaulting to Wednesday.\n";
        }
    }

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\n--- " << DAY_NAMES[idx] << " Sleep Quality ---\n";
    std::cout << "Nap Hours   : " << data.napHours[idx] << " hrs\n";
    std::cout << "Night Hours : " << data.nightHours[idx] << " hrs\n";
    std::cout << "Total Hours : " << data.dailyTotal[idx] << " hrs\n";
    std::cout << "Quality     : " << data.dayQuality[idx] << "\n";
}

/*
 * Function 6: displayWeeklyStatistics
 * Purpose   : Prints the 7-day breakdown table along with weekly total,
 *             average, lowest day, and highest day.
 * Programmer(s): Member 3 (000003)
 */
void displayWeeklyStatistics(const WeeklySleepData& data, const UserProfile& profile) {
    if (!data.recorded) {
        std::cout << "No sleep data recorded yet. Choose Option 1 first.\n";
        return;
    }

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\n=== WEEKLY SLEEP STATISTICS (" << profile.username << ") ===\n";
    std::cout << std::left << std::setw(12) << "Day"
              << std::setw(8) << "Nap"
              << std::setw(10) << "Night"
              << std::setw(10) << "Total"
              << "Quality\n";
    std::cout << "-----------------------------------------------------\n";
    for (int i = 0; i < DAYS_IN_WEEK; ++i) {
        std::cout << std::left << std::setw(12) << DAY_NAMES[i]
                  << std::setw(8) << data.napHours[i]
                  << std::setw(10) << data.nightHours[i]
                  << std::setw(10) << data.dailyTotal[i]
                  << data.dayQuality[i] << "\n";
    }
    std::cout << "-----------------------------------------------------\n";
    std::cout << "Weekly Total   : " << data.weeklyTotal << " hrs\n";
    std::cout << "Weekly Average : " << data.weeklyAverage << " hrs/day\n";
    std::cout << "Lowest Day     : " << DAY_NAMES[data.minDayIndex]
              << " (" << data.dailyTotal[data.minDayIndex] << " hrs)\n";
    std::cout << "Highest Day    : " << DAY_NAMES[data.maxDayIndex]
              << " (" << data.dailyTotal[data.maxDayIndex] << " hrs)\n";
}

/*
 * Function 7: evaluateSleepByCategoryAndGender
 * Purpose   : Compares the user's weekly average against recommended sleep
 *             ranges based on age category and gender.
 * Programmer(s): Member 3 (000003)
 */
void evaluateSleepByCategoryAndGender(const WeeklySleepData& data,
                                      const UserProfile& profile,
                                      EvaluationResult& eval) {
    if (!data.recorded) {
        std::cout << "No sleep data recorded yet. Choose Option 1 first.\n";
        return;
    }

    if (profile.ageCategory == "Youth") {
        eval.minRecommended = (profile.gender == "F") ? 8.0 : 7.5;
        eval.maxRecommended = 10.0;
    } else if (profile.ageCategory == "Adult") {
        eval.minRecommended = (profile.gender == "F") ? 7.5 : 7.0;
        eval.maxRecommended = 9.0;
    } else { // Elder
        eval.minRecommended = 7.0;
        eval.maxRecommended = 8.5;
    }

    if (data.weeklyAverage < eval.minRecommended) {
        eval.status = "Below Recommended Range";
        eval.recommendation = "Please sleep more and keep a consistent bedtime.";
        eval.isGoodPerformance = false;
    } else if (data.weeklyAverage > eval.maxRecommended) {
        eval.status = "Above Recommended Range";
        eval.recommendation = "Reduce excessive sleep and maintain active daytime routines.";
        eval.isGoodPerformance = false;
    } else {
        eval.status = "Within Recommended Range";
        eval.recommendation = "Just maintain it! Your weekly sleep habit is healthy.";
        eval.isGoodPerformance = true;
    }

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\n--- EVALUATION ---\n";
    std::cout << "Target Range   : " << eval.minRecommended << " - " << eval.maxRecommended << " hrs/day\n";
    std::cout << "Weekly Average : " << data.weeklyAverage << " hrs/day\n";
    std::cout << "Status         : " << eval.status << "\n";
}

/*
 * Function 8: displaySleepRecommendation
 * Purpose   : Displays the personalized sleep recommendation generated
 *             by evaluateSleepByCategoryAndGender.
 * Programmer(s): Member 3 (000003)
 */
void displaySleepRecommendation(const EvaluationResult& eval) {
    if (eval.status.empty()) {
        std::cout << "No evaluation available yet. Choose Option 4 first.\n";
        return;
    }
    std::cout << "\n--- RECOMMENDATION ---\n";
    std::cout << "Status : " << eval.status << "\n";
    std::cout << "Advice : " << eval.recommendation << "\n";
}

/*
 * Function 9: generateGoodPerformanceReport
 * Purpose   : Prints a formatted performance certificate/summary report
 *             when the user meets their recommended sleep range.
 * Programmer(s): Member 3 (000003)
 */
void generateGoodPerformanceReport(const UserProfile& profile,
                                   const WeeklySleepData& data,
                                   const EvaluationResult& eval) {
    if (!data.recorded || eval.status.empty()) {
        std::cout << "Please record sleep data (Option 1) and run evaluation (Option 4) first.\n";
        return;
    }

    if(!eval.isGoodPerformance){
        std::cout<<"\nNo good performance report: your weekly average is outside the target range.\n";
        return;
    }

    std::cout << "\n============================================\n";
    std::cout << "       GOOD PERFORMANCE SLEEP REPORT        \n";
    std::cout << "============================================\n";
    std::cout << "Name           : " << profile.username << "\n";
    std::cout << "Gender / Age   : " << profile.gender << " / " << profile.age
              << " (" << profile.ageCategory << ")\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Weekly Average : " << data.weeklyAverage << " hrs/day\n";
    std::cout << "Result         : PASS - Good Performance!\n";
    std::cout << "Advice         : " << eval.recommendation << "\n";
    std::cout << "============================================\n";
}

/*
 * Helper: runPatientSession
 * Purpose   : Displays the 1-8 menu loop, validates input, and dispatches
 *             the patient's sleep tracking and reporting actions.
 * Programmer(s): Member 1-4 (000001-000004)
 */
void runPatientSession(UserProfile& profile,
                       WeeklySleepData& data,
                       EvaluationResult& eval,
                       const std::string& recordFilename) {
    int choice = 0;
    do {
        std::cout << "\n========== SLEEP INTELLIGO MENU ==========\n";
        std::cout << "1. Input 7-Day Sleep Data\n";
        std::cout << "2. Query Specific Day Quality\n";
        std::cout << "3. View Weekly Statistics\n";
        std::cout << "4. Evaluate Sleep Range\n";
        std::cout << "5. View Recommendation & Performance Report\n";
        std::cout << "6. Save Weekly Record to File\n";
        std::cout << "7. Recall Saved Records from File\n";
        std::cout << "8. Finish Patient Session\n";
        std::cout << "Select option (1-8): ";

        if (!(std::cin >> choice)) {
            std::cout << "Invalid input. Please enter a number from 1 to 8.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice) {
            case 1: inputDailySleepAndValidate(data, profile); break;
            case 2: querySpecificDayQuality(data); break;
            case 3: displayWeeklyStatistics(data, profile); break;
            case 4: evaluateSleepByCategoryAndGender(data, profile, eval); break;
            case 5:
                displaySleepRecommendation(eval);
                generateGoodPerformanceReport(profile, data, eval);
                break;
            case 6: saveWeeklyRecordToTxt(profile, data, eval, recordFilename); break;
            case 7: recallLastWeekRecordsFromTxt(profile, recordFilename); break;
            case 8: std::cout << "Ending session for " << profile.username << ".\n"; break;
            default: std::cout << "Invalid option. Choose 1-8.\n"; break;
        }
    } while (choice != 8);
}