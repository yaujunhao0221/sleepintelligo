
#include "sleep_intelligo.h"

// ==========================================
// USER PROFILE CLASS
// ==========================================
/*
- Method: UserProfile::UserProfile
- Purpose   : Initializes profile fields to empty/zero default values.
- Programmer(s): Member 1 (000001)
 */
UserProfile::UserProfile()
{
    username = "";
    age = 0;
    gender = "";
    ageCategory = "";
}
/*
- Method: UserProfile::setIdentity
- Purpose   : Sets the user's display name and gender code.
- Programmer(s): Member 1 (000001)
 */
void UserProfile::setIdentity(const std::string& name,
                              const std::string& g)
{
    username = name;
    gender = g;
}
/*
- Method: UserProfile::setAge
- Purpose   : Stores the user's age and assigns Youth, Adult, or Elder.
- Programmer(s): Member 1 (000001)
 */
void UserProfile::setAge(int newAge)
{
    age = newAge;

    if (age < 25)
        ageCategory = "Youth";
    else if (age <= 59)
        ageCategory = "Adult";
    else
        ageCategory = "Elder";
}
/*
- Method: UserProfile::getUsername
- Purpose   : Returns the stored username.
- Programmer(s): Member 1 (000001)
 */
const std::string& UserProfile::getUsername() const
{
    return username;
}
/*
- Method: UserProfile::getGender
- Purpose   : Returns the stored gender string.
- Programmer(s): Member 1 (000001)
 */
const std::string& UserProfile::getGender() const
{
    return gender;
}
/*
- Method: UserProfile::getAgeCategory
- Purpose   : Returns the derived age category label.
- Programmer(s): Member 1 (000001)
 */
const std::string& UserProfile::getAgeCategory() const
{
    return ageCategory;
}
/*
- Method: UserProfile::getAge
- Purpose   : Returns the stored age in years.
- Programmer(s): Member 1 (000001)
 */
int UserProfile::getAge() const
{
    return age;
}


// ==========================================
// WEEKLY SLEEP DATA CLASS
// ==========================================
/*
- Method: WeeklySleepData::WeeklySleepData
- Purpose   : Initializes weekly totals, indices, flags, and sleep hours grid.
- Programmer(s): Member 2 (000002)
 */
WeeklySleepData::WeeklySleepData()
{
    weeklyTotal = 0.0;
    weeklyAverage = 0.0;

    minDayIndex = 0;
    maxDayIndex = 0;

    lowDays = 0;
    recorded = false;

    for (int i = 0; i < DAYS_IN_WEEK; i++)
    {
        for (int j = 0; j < SLEEP_TYPES; j++)
        {
            hours[i][j] = 0.0;
        }
    }
}
/*
- Method: WeeklySleepData::setDay
- Purpose   : Stores nap/night hours for a day, marks recorded on day 6,
-             and recounts low-sleep days.
- Programmer(s): Member 2 (000002)
 */
void WeeklySleepData::setDay(int day, double nap, double night)
{
    if (day >= 0 && day < DAYS_IN_WEEK)
    {
        hours[day][NAP] = nap;
        hours[day][NIGHT] = night;

        if (day == DAYS_IN_WEEK - 1)
            recorded = true;
    }

    lowDays = 0;

    for (int i = 0; i < DAYS_IN_WEEK; i++)
    {
        if (getDailyTotal(i) < LOW_SLEEP_THRESHOLD)
            lowDays++;
    }
}
/*
- Method: WeeklySleepData::setSummary
- Purpose   : Stores precomputed weekly total, average, min day, and max day.
- Programmer(s): Member 2 (000002)
 */
void WeeklySleepData::setSummary(double total, double average,
                                 int minDay, int maxDay)
{
    weeklyTotal = total;
    weeklyAverage = average;

    minDayIndex = minDay;
    maxDayIndex = maxDay;
}
/*
- Method: WeeklySleepData::getHours
- Purpose   : Returns nap or night hours for a valid day and sleep type.
- Programmer(s): Member 2 (000002)
 */
double WeeklySleepData::getHours(int day, int type) const
{
    if (day >= 0 && day < DAYS_IN_WEEK &&
        type >= 0 && type < SLEEP_TYPES)
        return hours[day][type];

    return 0.0;
}
/*
- Method: WeeklySleepData::getDailyTotal
- Purpose   : Returns combined nap and night sleep hours for a given day.
- Programmer(s): Member 2 (000002)
 */
double WeeklySleepData::getDailyTotal(int day) const
{
    if (day >= 0 && day < DAYS_IN_WEEK)
        return hours[day][NAP] + hours[day][NIGHT];

    return 0.0;
}
/*
- Method: WeeklySleepData::getQuality
- Purpose   : Maps a day's total sleep hours to a quality rating label.
- Programmer(s): Member 2 (000002)
 */
std::string WeeklySleepData::getQuality(int day) const
{
    double total = getDailyTotal(day);

    if (total < 6.0)
        return "Poor";
    else if (total < 7.0)
        return "Fair";
    else if (total <= 9.0)
        return "Good";
    else
        return "Excessive";
}
/*
- Method: WeeklySleepData::getTotal
- Purpose   : Returns the stored weekly total sleep hours.
- Programmer(s): Member 3 (000003)
 */
double WeeklySleepData::getTotal() const
{
    return weeklyTotal;
}
/*
- Method: WeeklySleepData::getAverage
- Purpose   : Returns the stored weekly average sleep hours per day.
- Programmer(s): Member 3 (000003)
 */
double WeeklySleepData::getAverage() const
{
    return weeklyAverage;
}
/*
- Method: WeeklySleepData::getMinDay
- Purpose   : Returns the index of the lowest-sleep day in the week.
- Programmer(s): Member 3 (000003)
 */
int WeeklySleepData::getMinDay() const
{
    return minDayIndex;
}
/*
- Method: WeeklySleepData::getMaxDay
- Purpose   : Returns the index of the highest-sleep day in the week.
- Programmer(s): Member 3 (000003)
 */
int WeeklySleepData::getMaxDay() const
{
    return maxDayIndex;
}
/*
- Method: WeeklySleepData::isLowDay
- Purpose   : Checks whether a day's total sleep falls below the low threshold.
- Programmer(s): Member 2 (000002)
 */
bool WeeklySleepData::isLowDay(int day) const
{
    return getDailyTotal(day) < LOW_SLEEP_THRESHOLD;
}
/*
- Method: WeeklySleepData::isRecorded
- Purpose   : Returns whether a full 7-day sleep record has been entered.
- Programmer(s): Member 2 (000002)
 */
bool WeeklySleepData::isRecorded() const
{
    return recorded;
}


// ==========================================
// EVALUATION RESULT CLASS
// ==========================================
/*
- Method: EvaluationResult::EvaluationResult
- Purpose   : Initializes evaluation bounds, text fields, and pass status.
- Programmer(s): Member 3 (000003)
 */
EvaluationResult::EvaluationResult()
{
    minRecommended = 0.0;
    maxRecommended = 0.0;

    status = "";
    recommendation = "";

    good = false;
}
/*
- Method: EvaluationResult::setRange
- Purpose   : Sets the recommended minimum and maximum daily sleep range.
- Programmer(s): Member 3 (000003)
 */
void EvaluationResult::setRange(double low, double high)
{
    minRecommended = low;
    maxRecommended = high;
}

void EvaluationResult::setResult(const std::string& s,
                                 const std::string& r,
                                 bool isGood)
{
    status = s;
    recommendation = r;
    good = isGood;
}

void EvaluationResult::reset()
{
    minRecommended = 0.0;
    maxRecommended = 0.0;

    status = "";
    recommendation = "";

    good = false;
}

double EvaluationResult::getMin() const
{
    return minRecommended;
}

double EvaluationResult::getMax() const
{
    return maxRecommended;
}

const std::string& EvaluationResult::getStatus() const
{
    return status;
}

const std::string& EvaluationResult::getRecommendation() const
{
    return recommendation;
}

bool EvaluationResult::isGood() const
{
    return good;
}
