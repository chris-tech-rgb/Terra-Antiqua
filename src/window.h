#pragma once
#include <shobjidl.h>

// One window and one windowed DXGI swap chain. The shell owns taskbar visibility.
struct WindowMode {
    static constexpr DWORD borderless = WS_POPUP | WS_MINIMIZEBOX;
    bool full = true, arranging = false, saved = false;
    WINDOWPLACEMENT placement{sizeof(WINDOWPLACEMENT)};
    HMONITOR savedMonitor = nullptr;
    RECT savedWork{};
    UINT savedDpi = 96;
    ComPtr<ITaskbarList2> taskbar;

    static MONITORINFO info(HMONITOR monitor) {
        MONITORINFO m{sizeof(MONITORINFO)};
        if (!GetMonitorInfoW(monitor, &m)) {
            m.rcMonitor = {0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN)};
            m.rcWork = m.rcMonitor;
            SystemParametersInfoW(SPI_GETWORKAREA, 0, &m.rcWork, 0);
        }
        return m;
    }
    static RECT startup() {
        POINT pointer{};
        GetCursorPos(&pointer);
        return info(MonitorFromPoint(pointer, MONITOR_DEFAULTTOPRIMARY)).rcMonitor;
    }
    static RECT centered(RECT work, UINT dpi) {
        LONG w = work.right - work.left, h = work.bottom - work.top;
        LONG x = min(max(1000L, LONG(MulDiv(1264, dpi, 96))), max(w - 40, min(w, 1000L)));
        LONG y = min(max(670L, LONG(MulDiv(784, dpi, 96))), max(h - 44, min(h, 670L)));
        LONG left = work.left + (w - x) / 2, top = work.top + (h - y) / 2;
        return {left, top, left + x, top + y};
    }
    void mark(HWND h) {
        if (!IsWindowVisible(h))
            return;
        if (!taskbar &&
            SUCCEEDED(
                CoCreateInstance(CLSID_TaskbarList, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&taskbar))) &&
            FAILED(taskbar->HrInit()))
            taskbar.Reset();
        if (taskbar)
            taskbar->MarkFullscreenWindow(h, full);
    }
    static void place(HWND h, RECT r, UINT flags = 0) {
        SetWindowPos(h, nullptr, r.left, r.top, r.right - r.left, r.bottom - r.top,
                     flags | SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_NOACTIVATE);
    }
    void fit(HWND h, const RECT* suggested = nullptr) {
        if (arranging || IsIconic(h))
            return;
        arranging = true;
        if (full) {
            auto monitor = suggested ? MonitorFromRect(suggested, MONITOR_DEFAULTTONEAREST)
                                     : MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST);
            RECT target = info(monitor).rcMonitor, current{};
            GetWindowRect(h, &current);
            if (!EqualRect(&target, &current))
                place(h, target);
        } else if (suggested)
            place(h, *suggested);
        arranging = false;
    }
    void toggle(HWND h) {
        if (arranging || IsIconic(h))
            return;
        arranging = true;
        auto monitor = MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST);
        auto m = info(monitor);
        UINT dpi = GetDpiForWindow(h);
        DWORD visible = GetWindowLongW(h, GWL_STYLE) & WS_VISIBLE;
        if (!full) {
            saved = GetWindowPlacement(h, &placement) != FALSE;
            savedWork = m.rcWork;
            savedMonitor = monitor;
            savedDpi = dpi;
            full = true;
            SetWindowLongPtrW(h, GWL_STYLE, borderless | visible);
            place(h, m.rcMonitor, SWP_FRAMECHANGED);
        } else {
            full = false;
            SetWindowLongPtrW(h, GWL_STYLE, WS_OVERLAPPEDWINDOW | visible);
            if (saved && monitor == savedMonitor && dpi == savedDpi && EqualRect(&savedWork, &m.rcWork)) {
                SetWindowPos(h, nullptr, 0, 0, 0, 0,
                             SWP_FRAMECHANGED | SWP_NOSIZE | SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
                if (!visible)
                    placement.showCmd = SW_HIDE;
                SetWindowPlacement(h, &placement);
            } else
                place(h, centered(m.rcWork, dpi), SWP_FRAMECHANGED);
        }
        arranging = false;
        mark(h);
    }
} windowMode;
