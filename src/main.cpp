#include <windows.h>

namespace {
constexpr wchar_t kWindowClass[] = L"AXlooseOverlayWindow";
constexpr COLORREF kKeyColor = RGB(255, 0, 255);

bool g_panel = true;

void DrawOverlay(HDC dc, const RECT& bounds) {
    const int width = bounds.right - bounds.left;
    const int height = bounds.bottom - bounds.top;
    const int cx = width / 2;
    const int cy = height / 2;

    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, RGB(210, 170, 255));

    HPEN pen = CreatePen(PS_SOLID, 2, RGB(190, 110, 255));
    HGDIOBJ oldPen = SelectObject(dc, pen);
    MoveToEx(dc, cx - 9, cy, nullptr);
    LineTo(dc, cx - 3, cy);
    MoveToEx(dc, cx + 3, cy, nullptr);
    LineTo(dc, cx + 9, cy);
    MoveToEx(dc, cx, cy - 9, nullptr);
    LineTo(dc, cx, cy - 3);
    MoveToEx(dc, cx, cy + 3, nullptr);
    LineTo(dc, cx, cy + 9);
    SelectObject(dc, oldPen);
    DeleteObject(pen);

    if (g_panel) {
        RECT panel{ 18, 18, 245, 82 };
        HBRUSH brush = CreateSolidBrush(RGB(28, 20, 38));
        FillRect(dc, &panel, brush);
        DeleteObject(brush);

        HBRUSH border = CreateSolidBrush(RGB(150, 90, 210));
        FrameRect(dc, &panel, border);
        DeleteObject(border);

        const wchar_t* title = L"AXLOOSE  |  OVERLAY";
        TextOutW(dc, 30, 29, title, lstrlenW(title));
        const wchar_t* hint = L"INSERT: menu   END: exit";
        TextOutW(dc, 30, 52, hint, lstrlenW(hint));
    }
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_HOTKEY:
        if (wParam == 1) {
            g_panel = !g_panel;
            InvalidateRect(hwnd, nullptr, TRUE);
        }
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
    case WM_DISPLAYCHANGE:
    case WM_SETTINGCHANGE:
        InvalidateRect(hwnd, nullptr, TRUE);
        return 0;
    case WM_DESTROY:
        UnregisterHotKey(hwnd, 1);
        UnregisterHotKey(hwnd, 2);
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
