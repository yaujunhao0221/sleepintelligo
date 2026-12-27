
#include "sleep_intelligo.h"

// ==========================================
// USER PROFILE CLASS
// ==========================================

UserProfile::UserProfile()
{
    username = "";
    age = 0;
    gender = "";
    ageCategory = "";
}

void UserProfile::setIdentity(const std::string& name,
                              const std::string& g)
{
    username = name;
    gender = g;
}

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

const std::string& UserProfile::getUsername() const
{
    return username;
}

const std::string& UserProfile::getGender() const
{
    return gender;
}

const std::string& UserProfile::getAgeCategory() const
{
    return ageCategory;
}

int UserProfile::getAge() const
{
    return age;
}


// ==========================================
// WEEKLY SLEEP DATA CLASS
// ==========================================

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

void WeeklySleepData::setSummary(double total, double average,
                                 int minDay, int maxDay)
{
    weeklyTotal = total;
    weeklyAverage = average;

    minDayIndex = minDay;
    maxDayIndex = maxDay;
}

double WeeklySleepData::getHours(int day, int type) const
{
    if (day >= 0 && day < DAYS_IN_WEEK &&
        type >= 0 && type < SLEEP_TYPES)
        return hours[day][type];

    return 0.0;
}

double WeeklySleepData::getDailyTotal(int day) const
{
    if (day >= 0 && day < DAYS_IN_WEEK)
        return hours[day][NAP] + hours[day][NIGHT];

    return 0.0;
}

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

double WeeklySleepData::getTotal() const
{
    return weeklyTotal;
}

double WeeklySleepData::getAverage() const
{
    return weeklyAverage;
}

int WeeklySleepData::getMinDay() const
{
    return minDayIndex;
}

int WeeklySleepData::getMaxDay() const
{
    return maxDayIndex;
}

bool WeeklySleepData::isLowDay(int day) const
{
    return getDailyTotal(day) < LOW_SLEEP_THRESHOLD;
}

bool WeeklySleepData::isRecorded() const
{
    return recorded;
}


// ==========================================
// EVALUATION RESULT CLASS
// ==========================================

EvaluationResult::EvaluationResult()
{
    minRecommended = 0.0;
    maxRecommended = 0.0;

    status = "";
    recommendation = "";

    good = false;
}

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
