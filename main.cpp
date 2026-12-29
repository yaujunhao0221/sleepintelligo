#include "sleep_intelligo.h"
/*
- Function: main
- Purpose   : Initializes profile, weekly sleep, and evaluation objects; runs
-             verification, date range display, session loop, and closing banner.
- Programmer(s): Member 1-4 (000001-000004)
 */

int main()
{
    UserProfile profile;
    WeeklySleepData data;
    EvaluationResult eval;

    const std::string infoFilename = "userinfo.txt";
    const std::string recordFilename = "sleep_records.txt";

    // 1. Display welcome message
    printWelcomeMessage();

    // 2. User verification
    bool verified = loadAndVerifyUser(profile, infoFilename);

    if (!verified)
    {
        std::cout << "\nUser verification failed.\n";
        printClosingMessage();
        return 0;
    }

    // 3. Display last week's date range
    getLastWeekDates();

    // 4. Run sleep tracking session
    runPatientSession(profile, data, eval, recordFilename);

    // 5. Closing message
    printClosingMessage();

    return 0;
}