#include "sleep_intelligo.h"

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