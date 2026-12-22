#include "sleep_intelligo.h"
#include <iostream>

/*
 * Main Program: main
 * Purpose     : Runs the complete session flow (verify user, display last
 *               week date range, run patient session menu, and repeat
 *               session loop) by calling functions only.
 * Programmer(s): Member 1-4 (000001-000004)
 */
int main() {
    const std::string INFO_FILE = "userinfo.txt";
    const std::string RECORD_FILE = "sleep_records.txt";

    std::cout << "=== WELCOME TO SLEEP INTELLIGO ===\n";

    do {
        UserProfile profile;
        WeeklySleepData data;
        EvaluationResult eval;

        if (!loadAndVerifyUser(profile, INFO_FILE)) {
            continue;
        }
        getLastWeekDates();
        runPatientSession(profile, data, eval, RECORD_FILE);
    } while (promptAnotherPatient());

    printClosingMessage();
    return 0;
}

