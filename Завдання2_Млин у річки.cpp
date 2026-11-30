#include <windows.h>
#include <algorithm>
#include <cmath>
#include <vector>

namespace {

constexpr UINT_PTR ANIMATION_TIMER = 1;
constexpr double PI = 3.14159265358979323846;

void DrawPolygon(HDC hdc, const std::vector<POINT>& points, COLORREF fill, COLORREF outline = RGB(70, 65, 55), int penWidth = 1) {
    HBRUSH brush = CreateSolidBrush(fill);
    HPEN pen = CreatePen(PS_SOLID, penWidth, outline);
    HGDIOBJ oldBrush = SelectObject(hdc, brush);
    HGDIOBJ oldPen = SelectObject(hdc, pen);
    Polygon(hdc, points.data(), static_cast<int>(points.size()));
    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(brush);
    DeleteObject(pen);
}

void DrawLine(HDC hdc, int x1, int y1, int x2, int y2, COLORREF color, int width = 1) {
    HPEN pen = CreatePen(PS_SOLID, width, color);
    HGDIOBJ oldPen = SelectObject(hdc, pen);
    MoveToEx(hdc, x1, y1, nullptr);
    LineTo(hdc, x2, y2);
    SelectObject(hdc, oldPen);
    DeleteObject(pen);
}

void DrawEllipse(HDC hdc, int left, int top, int right, int bottom, COLORREF fill, COLORREF outline) {
    HBRUSH brush = CreateSolidBrush(fill);
    HPEN pen = CreatePen(PS_SOLID, 1, outline);
    HGDIOBJ oldBrush = SelectObject(hdc, brush);
    HGDIOBJ oldPen = SelectObject(hdc, pen);
    Ellipse(hdc, left, top, right, bottom);
    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(brush);
    DeleteObject(pen);
}

class River {
public:
    void Draw(HDC hdc, int x, int y, int width, int height) const {
        RECT area{x, y, x + width, y + height};
        HBRUSH water = CreateSolidBrush(RGB(83, 177, 219));
        FillRect(hdc, &area, water);
        DeleteObject(water);

        for (int row = 0; row < 5; ++row) {
            const int waveY = y + 20 + row * std::max(18, height / 6);
            for (int col = 0; col < 8; ++col) {
                const int waveX = x + 24 + col * std::max(45, width / 8) + (row % 2) * 20;
                DrawLine(hdc, waveX, waveY, waveX + 24, waveY, RGB(193, 231, 245), 2);
            }
        }
    }
};

class Tree {
public:
    void Draw(HDC hdc, int x, int y, int size) const {
        const int trunkWidth = std::max(8, size / 5);
        RECT trunk{x - trunkWidth / 2, y + size / 2, x + trunkWidth / 2, y + size};
        HBRUSH bark = CreateSolidBrush(RGB(119, 77, 45));
        FillRect(hdc, &trunk, bark);
        DeleteObject(bark);
        DrawEllipse(hdc, x - size / 2, y, x + size / 2, y + size * 3 / 4, RGB(54, 139, 73), RGB(40, 100, 54));
        DrawEllipse(hdc, x - size * 3 / 8, y + size / 5, x + size * 3 / 8, y + size * 4 / 5, RGB(70, 158, 82), RGB(40, 100, 54));
    }
};

class Mill {
public:
    void Draw(HDC hdc, int x, int y, int size, double rotorAngle) const {
        DrawPolygon(hdc, {
            {x + size / 5, y + size / 3},
            {x + size * 4 / 5, y + size / 3},
            {x + size * 7 / 10, y + size},
            {x + size * 3 / 10, y + size}
        }, RGB(222, 194, 143), RGB(106, 79, 49), 2);

        DrawPolygon(hdc, {
            {x + size / 8, y + size / 3},
            {x + size / 2, y},
            {x + size * 7 / 8, y + size / 3}
        }, RGB(139, 73, 48), RGB(92, 48, 35), 2);
        DrawPolygon(hdc, {
            {x + size / 2, y + size / 10},
            {x + size * 7 / 10, y + size / 3},
            {x + size / 2, y + size / 2},
            {x + size * 3 / 10, y + size / 3}
        }, RGB(238, 221, 183), RGB(106, 79, 49));

        const int windowSize = std::max(7, size / 10);
        DrawPolygon(hdc, {
            {x + size / 2 - windowSize / 2, y + size / 2},
            {x + size / 2 + windowSize / 2, y + size / 2},
            {x + size / 2 + windowSize / 2, y + size / 2 + windowSize},
            {x + size / 2 - windowSize / 2, y + size / 2 + windowSize}
        }, RGB(111, 178, 200), RGB(75, 82, 76));
        DrawPolygon(hdc, {
            {x + size / 2 - windowSize / 2, y + size * 3 / 4},
            {x + size / 2 + windowSize / 2, y + size * 3 / 4},
            {x + size / 2 + windowSize / 2, y + size},
            {x + size / 2 - windowSize / 2, y + size}
        }, RGB(105, 66, 42), RGB(75, 52, 36));

        const int cx = x + size / 2;
        const int cy = y + size / 3;
        const int radius = size * 2 / 5;
        for (int blade = 0; blade < 4; ++blade) {
            const double angle = rotorAngle + blade * PI / 2.0;
            const double dx = std::cos(angle);
            const double dy = std::sin(angle);
            const double px = -dy;
            const double py = dx;
            const int tipX = cx + static_cast<int>(dx * radius);
            const int tipY = cy + static_cast<int>(dy * radius);
            const int baseX = cx + static_cast<int>(dx * size / 12);
            const int baseY = cy + static_cast<int>(dy * size / 12);
            const int halfWidth = std::max(3, size / 24);
            DrawPolygon(hdc, {
                {cx, cy},
                {baseX + static_cast<int>(px * halfWidth), baseY + static_cast<int>(py * halfWidth)},
                {tipX + static_cast<int>(px * halfWidth / 2), tipY + static_cast<int>(py * halfWidth / 2)},
                {tipX - static_cast<int>(px * halfWidth / 2), tipY - static_cast<int>(py * halfWidth / 2)},
                {baseX - static_cast<int>(px * halfWidth), baseY - static_cast<int>(py * halfWidth)}
            }, RGB(245, 239, 218), RGB(105, 79, 53));
        }
        DrawEllipse(hdc, cx - size / 18, cy - size / 18, cx + size / 18, cy + size / 18, RGB(92, 69, 45), RGB(75, 52, 36));
    }
};

class Bridge {
public:
    void Draw(HDC hdc, int x, int y, int width, int height) const {
        const int deck = std::max(8, height / 12);
        DrawPolygon(hdc, {
            {x, y + height / 4},
            {x + width / 4, y + height / 12},
            {x + width / 2, y},
            {x + width * 3 / 4, y + height / 12},
            {x + width, y + height / 4},
            {x + width, y + height / 4 + deck},
            {x + width * 3 / 4, y + height / 12 + deck},
            {x + width / 2, y + deck},
            {x + width / 4, y + height / 12 + deck},
            {x, y + height / 4 + deck}
        }, RGB(163, 111, 68), RGB(91, 62, 42), 2);

        DrawLine(hdc, x, y + height / 4, x + width / 4, y + height / 12, RGB(92, 61, 40), 3);
        DrawLine(hdc, x + width / 4, y + height / 12, x + width / 2, y, RGB(92, 61, 40), 3);
        DrawLine(hdc, x + width / 2, y, x + width * 3 / 4, y + height / 12, RGB(92, 61, 40), 3);
        DrawLine(hdc, x + width * 3 / 4, y + height / 12, x + width, y + height / 4, RGB(92, 61, 40), 3);

        for (int i = 0; i <= 8; ++i) {
            const int postX = x + i * width / 8;
            const int postY = y + height / 4 - (i <= 4 ? i : 8 - i) * height / 16;
            DrawLine(hdc, postX, postY, postX, postY + deck, RGB(103, 70, 48), 2);
        }
        for (int i = 0; i < 2; ++i) {
            const int supportX = x + width * (i == 0 ? 1 : 7) / 8;
            RECT support{supportX - 5, y + height / 3, supportX + 5, y + height};
            HBRUSH stone = CreateSolidBrush(RGB(137, 130, 113));
            FillRect(hdc, &support, stone);
            DeleteObject(stone);
        }
    }
};

River river;
Tree tree;
Mill mill;
Bridge bridge;
bool nightMode = false;
bool animationRunning = true;
double rotorAngle = 0.0;

void DrawScene(HDC hdc, const RECT& client) {
    const int width = client.right - client.left;
    const int height = client.bottom - client.top;
    if (width <= 0 || height <= 0) return;

    HBRUSH sky = CreateSolidBrush(nightMode ? RGB(34, 49, 79) : RGB(173, 220, 244));
    FillRect(hdc, &client, sky);
    DeleteObject(sky);

    DrawEllipse(hdc, width * 3 / 4, height / 12, width * 3 / 4 + height / 9, height / 12 + height / 9,
        nightMode ? RGB(246, 239, 190) : RGB(255, 213, 91),
        nightMode ? RGB(246, 239, 190) : RGB(255, 213, 91));

    DrawPolygon(hdc, {
        {0, height * 3 / 5},
        {width / 5, height * 2 / 5},
        {width * 2 / 5, height * 3 / 5},
        {width * 3 / 5, height * 7 / 20},
        {width * 4 / 5, height * 3 / 5},
        {width, height * 9 / 20},
        {width, height * 7 / 10},
        {0, height * 7 / 10}
    }, nightMode ? RGB(76, 105, 88) : RGB(117, 174, 116), nightMode ? RGB(76, 105, 88) : RGB(117, 174, 116));

    RECT grass{0, height * 3 / 5, width, height * 7 / 10};
    HBRUSH ground = CreateSolidBrush(nightMode ? RGB(69, 105, 68) : RGB(140, 190, 112));
    FillRect(hdc, &grass, ground);
    DeleteObject(ground);

    const int riverY = height * 2 / 3;
    river.Draw(hdc, 0, riverY, width, height - riverY);
    bridge.Draw(hdc, width * 7 / 20, riverY - height / 10, width * 3 / 10, height / 3);

    const int millSize = std::max(65, std::min(width, height) / 4);
    mill.Draw(hdc, width / 12, height * 3 / 10 - millSize / 3, millSize, rotorAngle);
    mill.Draw(hdc, width * 7 / 10, height * 3 / 10 - millSize / 3, millSize * 3 / 4, rotorAngle + PI / 5);

    const int treeSize = std::max(45, std::min(width, height) / 8);
    tree.Draw(hdc, width * 9 / 20, height * 9 / 20, treeSize);
    tree.Draw(hdc, width * 9 / 10, height * 9 / 20, treeSize * 4 / 5);

    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, nightMode ? RGB(245, 245, 235) : RGB(35, 57, 48));
    HFONT font = CreateFontW(std::max(16, height / 32), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
    HGDIOBJ oldFont = SelectObject(hdc, font);
    const wchar_t* hint = L"Клік — обертання млинів | Пробіл — пауза | N — день/ніч";
    TextOutW(hdc, 14, 12, hint, lstrlenW(hint));
    SelectObject(hdc, oldFont);
    DeleteObject(font);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_CREATE:
        SetTimer(hwnd, ANIMATION_TIMER, 60, nullptr);
        return 0;
    case WM_SIZE:
        InvalidateRect(hwnd, nullptr, FALSE);
        return 0;
    case WM_LBUTTONDOWN:
        rotorAngle += PI / 8.0;
        InvalidateRect(hwnd, nullptr, FALSE);
        return 0;
    case WM_KEYDOWN:
        if (wParam == VK_SPACE) {
            animationRunning = !animationRunning;
            InvalidateRect(hwnd, nullptr, FALSE);
        } else if (wParam == 'N') {
            nightMode = !nightMode;
            InvalidateRect(hwnd, nullptr, FALSE);
        } else if (wParam == VK_ESCAPE) {
            DestroyWindow(hwnd);
        }
        return 0;
    case WM_TIMER:
        if (wParam == ANIMATION_TIMER && animationRunning) {
            rotorAngle += PI / 90.0;
            InvalidateRect(hwnd, nullptr, FALSE);
        }
        return 0;
    case WM_PAINT: {
        PAINTSTRUCT paint{};
        HDC hdc = BeginPaint(hwnd, &paint);
        RECT client{};
        GetClientRect(hwnd, &client);
        DrawScene(hdc, client);
        EndPaint(hwnd, &paint);
        return 0;
    }
    case WM_DESTROY:
        KillTimer(hwnd, ANIMATION_TIMER);
        PostQuitMessage(0);
        return 0;
    default:
        return DefWindowProcW(hwnd, message, wParam, lParam);
    }
}

} // namespace

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int showCommand) {
    const wchar_t CLASS_NAME[] = L"MillRiverCompositionWindow";
    WNDCLASSW windowClass{};
    windowClass.lpfnWndProc = WndProc;
    windowClass.hInstance = instance;
    windowClass.lpszClassName = CLASS_NAME;
    windowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    windowClass.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);

    if (!RegisterClassW(&windowClass)) {
        MessageBoxW(nullptr, L"Не вдалося зареєструвати клас вікна.", L"Помилка", MB_OK | MB_ICONERROR);
        return 1;
    }

    HWND hwnd = CreateWindowExW(
        0, CLASS_NAME, L"Млин, дерево, міст і річка",
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 1000, 700,
        nullptr, nullptr, instance, nullptr);
    if (!hwnd) {
        MessageBoxW(nullptr, L"Не вдалося створити вікно.", L"Помилка", MB_OK | MB_ICONERROR);
        return 1;
    }

    ShowWindow(hwnd, showCommand);
    UpdateWindow(hwnd);

    MSG message{};
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return static_cast<int>(message.wParam);
}
