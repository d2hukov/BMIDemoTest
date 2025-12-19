#include "Window.h"
#include "BmiCore.h"

#include <cwchar>
#include <cstdlib>
#include <cstdio>

HWND hWeight;
HWND hHeight;
HWND hResult;

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    static BmiCore core;

    switch (msg)
    {
    case WM_CREATE:
        CreateWindowW(L"STATIC", L"Weight (kg):",
            WS_CHILD | WS_VISIBLE,
            20, 20, 100, 20,
            hwnd, nullptr, nullptr, nullptr);

        hWeight = CreateWindowW(L"EDIT", L"",
            WS_CHILD | WS_VISIBLE | WS_BORDER,
            130, 20, 120, 22,
            hwnd, (HMENU)ID_WEIGHT_EDIT, nullptr, nullptr);

        CreateWindowW(L"STATIC", L"Height (cm):",
            WS_CHILD | WS_VISIBLE,
            20, 60, 100, 20,
            hwnd, nullptr, nullptr, nullptr);

        hHeight = CreateWindowW(L"EDIT", L"",
            WS_CHILD | WS_VISIBLE | WS_BORDER,
            130, 60, 120, 22,
            hwnd, (HMENU)ID_HEIGHT_EDIT, nullptr, nullptr);

        CreateWindowW(L"BUTTON", L"Calculate",
            WS_CHILD | WS_VISIBLE,
            20, 100, 230, 32,
            hwnd, (HMENU)ID_CALC_BUTTON, nullptr, nullptr);

        hResult = CreateWindowW(L"STATIC", L"BMI: -",
            WS_CHILD | WS_VISIBLE,
            20, 150, 230, 30,
            hwnd, (HMENU)ID_RESULT_TEXT, nullptr, nullptr);
        break;

    case WM_COMMAND:
        if (LOWORD(wParam) == ID_CALC_BUTTON)
        {
            wchar_t wBuf[32]{};
            wchar_t hBuf[32]{};

            GetWindowTextW(hWeight, wBuf, 32);
            GetWindowTextW(hHeight, hBuf, 32);

            double weight = _wtof(wBuf);
            double height = _wtof(hBuf);

            if (weight > 0 && height > 0)
            {
                double bmi = core.calculate(weight, height);

                wchar_t output[64];
                swprintf_s(output, L"BMI: %.1f (%s)", bmi, core.getStatus(bmi));
                SetWindowTextW(hResult, output);
            }
            else
            {
                SetWindowTextW(hResult, L"Invalid input");
            }
        }
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(hwnd, msg, wParam, lParam);
}
