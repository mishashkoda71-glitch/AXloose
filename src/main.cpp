#include <windows.h>

namespace {
constexpr wchar_t kWindowClass[] = L"AXlooseOverlayWindow";
constexpr COLORREF kKeyColor = RGB(255, 0, 255);
constexpr COLORREF kCrosshairColors[] = {
    RGB(190, 110, 255),
    RGB(80, 220, 140),
    RGB(255, 210, 70),
    RGB(235, 235, 235)
};
constexpr const wchar_t* kColorNames[] = {
    L"Purple", L"Green", L"Yellow", L"White"
};

bool g_panelVisible = true;
bool g_crosshairVisible = true;
int g_colorIndex = 0;
int g_crosshairRadius = 10;

void DrawOverlay(HDC dc, const RECT& bounds) {
    const int width = bounds.right - bounds.left;
    const int height = bounds.bottom - bounds.top;
    const int cx = width / 2;
    const int cy = height / 2;

    SetBkMode(dc, TRANSPARENT);

    if (g_crosshairVisible) {
        const int gap = 4;
        const COLORREF color = kCrosshairColors[g_colorIndex];
        HPEN pen = CreatePen(PS_SOLID, 2, color);
        HGDIOBJ oldPen = SelectObject(dc, pen);

        MoveToEx(dc, cx - g_crosshairRadius, cy, nullptr);
        LineTo(dc, cx - gap, cy);
        MoveToEx(dc, cx + gap, cy, nullptr);
        LineTo(dc, cx + g_crosshairRadius, cy);
        MoveToEx(dc, cx, cy - g_crosshairRadius, nullptr);
        LineTo(dc, cx, cy - gap);
        MoveToEx(dc, cx, cy + gap, nullptr);
        LineTo(dc, cx, cy + g_crosshairRadius);

        SelectObject(dc, oldPen);
        DeleteObject(pen);
    }

    if (g_panelVisible) {
        RECT panel{ 18, 18, 330, 154 };
        HBRUSH brush = CreateSolidBrush(RGB(28, 20, 38));
        FillRect(dc, &panel, brush);
        DeleteObject(brush);

        HPEN borderPen = CreatePen(PS_SOLID, 1, RGB(150, 90, 210));
        HGDIOBJ oldPen = SelectObject(dc, borderPen);
        HGDIOBJ oldBrush = SelectObject(dc, GetStockObject(HOLLOW_BRUSH));
        Rectangle(dc, panel.left, panel.top, panel.right, panel.bottom);
        SelectObject(dc, oldBrush);
        SelectObject(dc, oldPen);
        DeleteObject(borderPen);

        SetTextColor(dc, RGB(220, 190, 255));
        const wchar_t* title = L"AXLOOSE  |  CROSSHAIR OVERLAY";
        TextOutW(dc, 30, 29, title, lstrlenW(title));

        SetTextColor(dc, RGB(235, 235, 235));
        const wchar_t* crosshairState = g_crosshairVisible
            ? L"Crosshair: ON" : L"Crosshair: OFF";
        TextOutW(dc, 30, 54, crosshairState, lstrlenW(crosshairState));

        wchar_t colorLine[64]{};
        wsprintfW(colorLine, L"Color: %s   Size: %d", kColorNames[g_colorIndex], g_crosshairRadius);
        TextOutW(dc, 30, 75, colorLine, lstrlenW(colorLine));

        SetTextColor(dc, RGB(180, 160, 195));
        const wchar_t* controls1 = L"INSERT: menu   F6: show/hide";
        const wchar_t* controls2 = L"F7: next color   F8: size   END: exit";
        TextOutW(dc, 30, 105, controls1, lstrlenW(controls1));
        TextOutW(dc, 30, 125, controls2, lstrlenW(controls2));
    }
}

void RefreshOverlay(HWND hwnd) {
    InvalidateRect(hwnd, nullptr, TRUE);
    UpdateWindow(hwnd);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_HOTKEY:
        switch (wParam) {
        case 1:
            g_panelVisible = !g_panelVisible;
            break;
        case 3:
            g_crosshairVisible = !g_crosshairVisible;
            break;
        case 4:
            g_colorIndex = (g_colorIndex + 1) %
                static_cast<int>(sizeof(kCrosshairColors) / sizeof(kCrosshairColors[0]));
            break;
        case 5:
            g_crosshairRadius = g_crosshairRadius >= 18 ? 6 : g_crosshairRadius + 3;
            break;
        default:
            return 0;
        }
        RefreshOverlay(hwnd);
        return 0;

    case WM_ERASEBKGND: {
        RECT bounds{};
        GetClientRect(hwnd, &bounds);
        HBRUSH keyBrush = CreateSolidBrush(kKeyColor);
        FillRect(reinterpret_cast<HDC>(wParam), &bounds, keyBrush);
        DeleteObject(keyBrush);
        return 1;
    }

    case WM_PAINT: {
        PAINTSTRUCT ps{};
        HDC dc = BeginPaint(hwnd, &ps);
        RECT bounds{};
        GetClientRect(hwnd, &bounds);
        DrawOverlay(dc, bounds);
        EndPaint(hwnd, &ps);
        return 0;
    }

    case WM_DISPLAYCHANGE: {
        const int screenWidth = GetSystemMetrics(SM_CXSCREEN);
        const int screenHeight = GetSystemMetrics(SM_CYSCREEN);
        SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, screenWidth, screenHeight,
            SWP_NOACTIVATE | SWP_SHOWWINDOW);
        RefreshOverlay(hwnd);
        return 0;
    }

    case WM_DESTROY:
        UnregisterHotKey(hwnd, 1);
        UnregisterHotKey(hwnd, 2);
        UnregisterHotKey(hwnd, 3);
        UnregisterHotKey(hwnd, 4);
        UnregisterHotKey(hwnd, 5);
        PostQuitMessage(0);
        return 0;

    default:
        return DefWindowProcW(hwnd, message, wParam, lParam);
    }
}
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int) {
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.hInstance = instance;
    wc.lpfnWndProc = WindowProc;
    wc.lpszClassName = kWindowClass;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);

    if (!RegisterClassExW(&wc)) {
        MessageBoxW(nullptr, L"Could not register overlay window.", L"AXloose", MB_ICONERROR);
        return 1;
    }

    const int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    const int screenHeight = GetSystemMetrics(SM_CYSCREEN);

    HWND hwnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW,
        kWindowClass,
        L"AXloose Overlay",
        WS_POPUP,
        0, 0, screenWidth, screenHeight,
        nullptr, nullptr, instance, nullptr
    );

    if (!hwnd) {
        MessageBoxW(nullptr, L"Could not create overlay window.", L"AXloose", MB_ICONERROR);
        return 1;
    }

    if (!SetLayeredWindowAttributes(hwnd, kKeyColor, 0, LWA_COLORKEY)) {
        MessageBoxW(nullptr, L"Could not configure overlay transparency.", L"AXloose", MB_ICONERROR);
        DestroyWindow(hwnd);
        return 1;
    }

    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);

    RegisterHotKey(hwnd, 1, MOD_NOREPEAT, VK_INSERT);
    RegisterHotKey(hwnd, 2, MOD_NOREPEAT, VK_END);
    RegisterHotKey(hwnd, 3, MOD_NOREPEAT, VK_F6);
    RegisterHotKey(hwnd, 4, MOD_NOREPEAT, VK_F7);
    RegisterHotKey(hwnd, 5, MOD_NOREPEAT, VK_F8);

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == WM_HOTKEY && msg.wParam == 2) {
            DestroyWindow(hwnd);
            continue;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return static_cast<int>(msg.wParam);
}
