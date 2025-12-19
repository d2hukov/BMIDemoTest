#pragma once

class BmiCore
{
public:
    double calculate(double weightKg, double heightCm) const;
    const wchar_t* getStatus(double bmi) const;
};
