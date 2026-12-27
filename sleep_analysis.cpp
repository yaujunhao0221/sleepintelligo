#include "sleep_intelligo.h"
#include <iostream>
#include <iomanip>
#include <cctype>


/*
 * Function 3: inputDailySleepAndValidate
 * Purpose   : Prompts user for 7 days of nap and night sleep hours (0.0-24.0),
 *             validates totals < 3.0 hours with a Y/N re-entry prompt, and
 *             triggers weekly summary calculation.
 * Programmer(s): Member 2 (000002)
 */
void inputDailySleepAndValidate(WeeklySleepData& data, const UserProfile& profile) 
{
    std::cout << "\n--- Enter 7-Day Sleep Data for "
              << profile.getUsername() << " ---\n";

    for (int i = 0; i < DAYS_IN_WEEK; ++i) 
    {
        while (true) 
        {
            double nap = 0.0, night = 0.0;

            nap = readNumber<double>(
                DAY_NAMES[i] + " - Nap hours (0.0-24.0): ",
                0.0, 24.0);

            night = readNumber<double>(
                DAY_NAMES[i] + " - Night sleep hours (0.0-24.0): ",
                0.0, 24.0);

            double total = nap + night;

            if (total > 24.0) 
            {
                std::cout << "  Total sleep (" << total
                          << " hrs) exceeds 24 hours. Please re-enter "
                          << DAY_NAMES[i] << ".\n";
                continue;
            }

            if (total < LOW_SLEEP_THRESHOLD) 
            {
                std::cout << "  Warning: Total sleep is "
                          << total << " hrs (< 3.0 hrs).\n";

                if (readChoice("  Key in wrongly? (Y/N): ", "YN") == 'Y')
                    continue;

                std::cout << "  Note: Please take a nap and examine next week.\n";
            }

            data.setDay(i, nap, night);
            break;
        }
    }

    calculateWeeklySummary(data);

    std::cout << "\n7-day sleep data recorded successfully.\n";
}

/*
 * Function 4: calculateWeeklySummary
 * Purpose   : Computes weekly total, average, and indices of minimum and
 *             maximum daily sleep durations.
 * Programmer(s): Member 2 (000002)
 */
void calculateWeeklySummary(WeeklySleepData& data) 
{
    double totals[DAYS_IN_WEEK];
    double sum = 0.0;

    WeeklySleepData* p = &data;

    for (int i = 0; i < DAYS_IN_WEEK; ++i) 
    {
        totals[i] = p->getDailyTotal(i);
        sum += totals[i];
    }

    int minIdx = 0, maxIdx = 0;

    findMinMax(totals, DAYS_IN_WEEK, &minIdx, &maxIdx);

    p->setSummary(sum, sum / DAYS_IN_WEEK, minIdx, maxIdx);
}

void findMinMax(const double* values, int size,
                int* minIndex, int* maxIndex) {

    *minIndex = 0;
    *maxIndex = 0;

    for (int i = 1; i < size; ++i) {

        if (*(values + i) < *(values + *minIndex))
            *minIndex = i;

        if (*(values + i) > *(values + *maxIndex))
            *maxIndex = i;
    }
}

/*
 * Function 5: querySpecificDayQuality
 * Purpose   : Displays nap, night, total sleep, and quality rating for a
 *             user-selected day (defaults to Wednesday on empty input).
 * Programmer(s): Member 2 (000002)
 */
void querySpecificDayQuality(const WeeklySleepData& data) 
{

    if (!data.isRecorded()) 
    {
        std::cout << "No sleep data recorded yet. Choose Option 1 first.\n";
        return;
    }

    std::string input;

    std::cout << "Enter day name (e.g. Wednesday, or press Enter for Wednesday): ";
    std::getline(std::cin, input);

    int idx = 2;

    if (!input.empty()) 
    {
        std::string lowerInput = input;

        for (char& c : lowerInput)
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));

        bool matched = false;

        for (int i = 0; i < DAYS_IN_WEEK; ++i) 
        {
            std::string lowerDay = DAY_NAMES[i];

            for (char& c : lowerDay)
                c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));

            if (lowerInput == lowerDay) {
                idx = i;
                matched = true;
                break;
            }
        }

        if (!matched) 
        {
            std::cout << "Day not recognized. Defaulting to Wednesday.\n";
        }
    }

    std::cout << std::fixed << std::setprecision(2);

    std::cout << "\n--- " << DAY_NAMES[idx] << " Sleep Quality ---\n";

    std::cout << "Nap Hours   : " << data.getHours(idx, NAP) << " hrs\n";
    std::cout << "Night Hours : " << data.getHours(idx, NIGHT) << " hrs\n";
    std::cout << "Total Hours : " << data.getDailyTotal(idx) << " hrs\n";
    std::cout << "Quality     : " << data.getQuality(idx) << "\n";
}

/*
 * Function 6: displayWeeklyStatistics
 * Purpose   : Prints the 7-day breakdown table along with weekly total,
 *             average, lowest day, and highest day.
 * Programmer(s): Member 3 (000003)
 */
void displayWeeklyStatistics(const WeeklySleepData& data,
                             const UserProfile& profile)                              
{

    if (!data.isRecorded()) 
    {
        std::cout << "No sleep data recorded yet. Choose Option 1 first.\n";
        return;
    }

    std::cout << std::fixed << std::setprecision(2);

    std::cout << "\n=== WEEKLY SLEEP STATISTICS ("
              << profile.getUsername() << ") ===\n";

    std::cout << std::left << std::setw(12) << "Day"
              << std::setw(8) << "Nap"
              << std::setw(10) << "Night"
              << std::setw(10) << "Total"
              << "Quality\n";

    std::cout << "-----------------------------------------------------\n";

    for (int i = 0; i < DAYS_IN_WEEK; ++i) 
    {

        std::cout << std::left << std::setw(12) << DAY_NAMES[i]
                  << std::setw(8) << data.getHours(i, NAP)
                  << std::setw(10) << data.getHours(i, NIGHT)
                  << std::setw(10) << data.getDailyTotal(i)
                  << data.getQuality(i)
                  << (data.isLowDay(i) ? " (very low)" : "") << "\n";
    }

    std::cout << "-----------------------------------------------------\n";

    std::cout << "Weekly Total   : " << data.getTotal() << " hrs\n";
    std::cout << "Weekly Average : " << data.getAverage() << " hrs/day\n";

    std::cout << "Lowest Day     : " << DAY_NAMES[data.getMinDay()]
              << " (" << data.getDailyTotal(data.getMinDay()) << " hrs)\n";

    std::cout << "Highest Day    : " << DAY_NAMES[data.getMaxDay()]
              << " (" << data.getDailyTotal(data.getMaxDay()) << " hrs)\n";
}

/*
 * Function 7: evaluateSleepByCategoryAndGender
 * Purpose   : Compares the user's weekly average against recommended sleep
 *             ranges based on age category and gender.
 * Programmer(s): Member 3 (000003)
 */
void evaluateSleepByCategoryAndGender(
    const WeeklySleepData& data,
    const UserProfile& profile,
    EvaluationResult& eval) 
{

    if (!data.isRecorded())
    {
        std::cout << "No sleep data recorded yet. Choose Option 1 first.\n";
        return;
    }

    bool female = (profile.getGender() == "F");

    if (profile.getAgeCategory() == "Youth")
        eval.setRange(female ? 8.0 : 7.5, 10.0);

    else if (profile.getAgeCategory() == "Adult")
        eval.setRange(female ? 7.5 : 7.0, 9.0);

    else
        eval.setRange(7.0, 8.5);

    if (data.getAverage() < eval.getMin()) 
    {

        eval.setResult(
            "Below Recommended Range",
            "Please sleep more and keep a consistent bedtime.",
            false);

    }
    else if (data.getAverage() > eval.getMax()) 
    {

        eval.setResult(
            "Above Recommended Range",
            "Reduce excessive sleep and maintain active daytime routines.",
            false);

    }
    else 
    {

        eval.setResult(
            "Within Recommended Range",
            "Just maintain it! Your weekly sleep habit is healthy.",
            true);
    }
}

void displayEvaluation(const WeeklySleepData& data,
                       const EvaluationResult& eval) {

    if (eval.getStatus().empty())
        return;

    std::cout << std::fixed << std::setprecision(2);

    std::cout << "\n--- EVALUATION ---\n";

    std::cout << "Target Range   : "
              << eval.getMin() << " - "
              << eval.getMax() << " hrs/day\n";

    std::cout << "Weekly Average : "
              << data.getAverage() << " hrs/day\n";

    std::cout << "Status         : "
              << eval.getStatus() << "\n";
}

/*
 * Function 8: displaySleepRecommendation
 * Purpose   : Displays the personalized sleep recommendation generated
 *             by evaluateSleepByCategoryAndGender.
 * Programmer(s): Member 3 (000003)
 */
void displaySleepRecommendation(const EvaluationResult& eval) 
{

    if (eval.getStatus().empty()) 
    {
        std::cout << "No evaluation available yet. Choose Option 4 first.\n";
        return;
    }

    std::cout << "\n--- RECOMMENDATION ---\n";

    std::cout << "Status : " << eval.getStatus() << "\n";
    std::cout << "Advice : " << eval.getRecommendation() << "\n";
}

/*
 * Function 9: generateGoodPerformanceReport
 * Purpose   : Prints a formatted performance certificate/summary report
 *             when the user meets their recommended sleep range.
 * Programmer(s): Member 3 (000003)
 */
void generateGoodPerformanceReport(
    const UserProfile& profile,
    const WeeklySleepData& data,
    const EvaluationResult& eval) 
{

    if (!data.isRecorded() || eval.getStatus().empty()) 
    {
        std::cout << "Please record sleep data (Option 1) "
                  << "and run evaluation (Option 4) first.\n";
        return;
    }

    if (!eval.isGood()) 
    {
        std::cout << "\nNo good performance report: "
                  << "your weekly average is outside the target range.\n";
        return;
    }

    std::cout << "\n============================================\n";
    std::cout << "       GOOD PERFORMANCE SLEEP REPORT        \n";
    std::cout << "============================================\n";

    std::cout << "Name           : " << profile.getUsername() << "\n";

    std::cout << "Gender / Age   : "
              << profile.getGender() << " / "
              << profile.getAge()
              << " (" << profile.getAgeCategory() << ")\n";

    std::cout << std::fixed << std::setprecision(2);

    std::cout << "Weekly Average : "
              << data.getAverage() << " hrs/day\n";

    std::cout << "Result         : PASS - Good Performance!\n";

    std::cout << "Advice         : "
              << eval.getRecommendation() << "\n";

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
                       const std::string& recordFilename) 
{

    int choice = 0;

    do 
    {
        std::cout << "\n========== SLEEP INTELLIGO MENU ==========\n";
        std::cout << "1. Input 7-Day Sleep Data\n";
        std::cout << "2. Query Specific Day Quality\n";
        std::cout << "3. View Weekly Statistics\n";
        std::cout << "4. Evaluate Sleep Range\n";
        std::cout << "5. View Recommendation & Performance Report\n";
        std::cout << "6. Save Weekly Record to File\n";
        std::cout << "7. Recall Saved Records from File\n";
        std::cout << "8. Finish Patient Session\n";

        choice = readNumber<int>("Select option (1-8): ", 1, 8);

        switch (choice) 
        {

            case 1:
                inputDailySleepAndValidate(data, profile);
                eval.reset();
                break;

            case 2:
                querySpecificDayQuality(data);
                break;

            case 3:
                displayWeeklyStatistics(data, profile);
                break;

            case 4:
                evaluateSleepByCategoryAndGender(data, profile, eval);
                displayEvaluation(data, eval);
                break;

            case 5:
                displaySleepRecommendation(eval);
                generateGoodPerformanceReport(profile, data, eval);
                break;

            case 6:
                saveWeeklyRecordToTxt(profile, data, eval, recordFilename);
                break;

            case 7:
                recallLastWeekRecordsFromTxt(profile, recordFilename);
                break;

            case 8:
                std::cout << "Ending session for "
                          << profile.getUsername() << ".\n";
                break;
        }

    } while (choice != 8);
}