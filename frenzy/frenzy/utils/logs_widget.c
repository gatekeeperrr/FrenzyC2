#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "logs_widget.h"

#define WIDGET_W  260
#define WIDGET_H  280
#define MAX_LINES 256


char log_lines[200][MAX_LINES];
int log_count = 0;


HWND hwnd_global;


static void draw_widget(HDC hdc, int w, int h)
{
    HBRUSH bg = CreateSolidBrush(RGB(16, 17, 20));
    RECT rc = { 0, 0, w, h };
    FillRect(hdc, &rc, bg);
    DeleteObject(bg);

    HPEN border_pen = CreatePen(PS_SOLID, 1, RGB(44, 47, 53));
    HPEN saved_pen = SelectObject(hdc, border_pen);
    HBRUSH saved_br = SelectObject(hdc, GetStockObject(NULL_BRUSH));
    Rectangle(hdc, 0, 0, w, h);

    SelectObject(hdc, saved_pen);
    SelectObject(hdc, saved_br);
    DeleteObject(border_pen);

    SetBkMode(hdc, TRANSPARENT);
    HFONT font = CreateFont(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        ANSI_CHARSET, 0, 0, CLEARTYPE_QUALITY, DEFAULT_PITCH, "Cascadia Mono");
    HFONT saved_font = SelectObject(hdc, font);
    SetTextColor(hdc, RGB(210, 212, 216));
    RECT title = { 12, 10, w - 12, 26 };
    DrawText(hdc, "Logs", -1, &title, DT_LEFT | DT_SINGLELINE);
    SelectObject(hdc, saved_font);
    DeleteObject(font);
}

static LRESULT CALLBACK WidgetProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg) {
    case WM_NCHITTEST:
        return HTCAPTION;
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        RECT cr;
        GetClientRect(hwnd, &cr);
        draw_widget(hdc, cr.right, cr.bottom);
        HFONT font = CreateFont(14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            ANSI_CHARSET, 0, 0, CLEARTYPE_QUALITY, DEFAULT_PITCH, "Cascadia Mono");
        HFONT saved = SelectObject(hdc, font);
        SetTextColor(hdc, RGB(180, 180, 180));

        for (int i = 0; i < log_count; i++) {
            TextOut(hdc, 10, 36 + i * 16, log_lines[i], strlen(log_lines[i]));
        }

        SelectObject(hdc, saved);
        DeleteObject(font);
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

void log_this(char* msg) {
    if (log_count >= MAX_LINES) {
        for (int i = 0; i < MAX_LINES - 1; i++) {
            strcpy_s(log_lines[i], sizeof(log_lines[i + 1]), log_lines[i + 1]);
        }
        log_count--;
    }


    if (log_count < 200) {
        strncpy(log_lines[log_count], msg, 255);
        log_count++;
    }
    InvalidateRect(hwnd_global, NULL, TRUE);
}

unsigned __stdcall start_log_widget(void* arg)
{
    (void)arg;
    HINSTANCE hInst = GetModuleHandle(NULL);

    WNDCLASS wc = { 0 };
    wc.lpfnWndProc = WidgetProc;
    wc.lpszClassName = "LogWidget";
    wc.hInstance = hInst;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = CreateSolidBrush(RGB(16, 17, 20));
    RegisterClass(&wc);

    int screen_w = GetSystemMetrics(SM_CXSCREEN);
    

    HWND hwnd = CreateWindowEx(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
        "LogWidget", NULL,
        WS_POPUP,
        screen_w - WIDGET_W - 10, 10, WIDGET_W, WIDGET_H,
        NULL, NULL, hInst, NULL);


    hwnd_global = hwnd;

    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}


