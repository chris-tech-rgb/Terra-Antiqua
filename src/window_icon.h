#pragma once
// The class icons cover the initial window. Each monitor then gets the
// nearest native resource at the metric Windows requests for that DPI.
struct WindowMark {
    map<int, HICON> icons;
    HICON image(int metric, UINT dpi) {
        int side = GetSystemMetricsForDpi(metric, dpi);
        auto& icon = icons[side];
        if (!icon)
            icon = static_cast<HICON>(
                LoadImageW(GetModuleHandleW(nullptr), MAKEINTRESOURCEW(101), IMAGE_ICON, side, side, 0));
        return icon;
    }
    void apply(HWND window, UINT dpi) {
        SendMessageW(window, WM_SETICON, ICON_SMALL, LPARAM(image(SM_CXSMICON, dpi)));
        SendMessageW(window, WM_SETICON, ICON_BIG, LPARAM(image(SM_CXICON, dpi)));
    }
    ~WindowMark() {
        for (auto [side, icon] : icons)
            if (icon)
                DestroyIcon(icon);
    }
} applicationMark;
