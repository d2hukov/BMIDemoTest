#include "BmiCore.h"

double BmiCore::calculate(double weightKg, double heightCm) const
{
    double h = heightCm / 100.0;
    return weightKg / (h * h);
}

const wchar_t* BmiCore::getStatus(double bmi) const
{
    if (bmi < 18.5) return L"Underweight";
    if (bmi < 25.0) return L"Normal";
    if (bmi < 30.0) return L"Overweight";
    return L"Obese";
}
