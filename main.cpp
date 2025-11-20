#include <windows.h>
#include <gdiplus.h>
#include <shellapi.h>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <map>

// 链接 GDI+ 库
#pragma comment (lib,"Gdiplus.lib")

using namespace Gdiplus;

// 全局变量
ULONG_PTR gdiplusToken;
const int WINDOW_WIDTH = 130;  // 宽度微调 (140 -> 130)
const int WINDOW_HEIGHT = 105; // 高度微调 (115 -> 105)

// 按钮配置结构
struct ButtonConfig {
    std::wstring text;
    std::wstring url;
};

// 按钮结构体
struct MyButton {
    Rect rect;
    std::wstring text;
    int id;
    bool isHovered = false;
    bool isPressed = false;
    Color baseColor;
    std::wstring url;  // 新增：按钮关联的 URL
};

std::vector<MyButton> gridButtons;
MyButton closeButton;
std::map<int, ButtonConfig> buttonConfigs;  // 存储从配置文件读取的按钮配置

// 辅助函数：绘制圆角矩形
void DrawRoundRec(Graphics& graphics, Brush& brush, Rect rect, int radius) {
    int d = radius * 2;
    GraphicsPath path;
    path.AddArc(rect.X, rect.Y, d, d, 180, 90);
    path.AddArc(rect.X + rect.Width - d, rect.Y, d, d, 270, 90);
    path.AddArc(rect.X + rect.Width - d, rect.Y + rect.Height - d, d, d, 0, 90);
    path.AddArc(rect.X, rect.Y + rect.Height - d, d, d, 90, 90);
    path.CloseFigure();
    graphics.FillPath(&brush, &path);
}

// 读取配置文件
void LoadConfig() {
    std::ifstream file("config.txt");
    if (!file.is_open()) {
        // 如果配置文件不存在，使用默认配置
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        // 跳过空行和注释行
        if (line.empty() || line[0] == '#') continue;

        // 解析格式: ID|文字|URL
        std::stringstream ss(line);
        std::string idStr, text, url;
        
        if (std::getline(ss, idStr, '|') && 
            std::getline(ss, text, '|') && 
            std::getline(ss, url)) {
            
            int id = std::stoi(idStr);
            ButtonConfig config;
            
            // 将 UTF-8 字符串转换为宽字符
            int textLen = MultiByteToWideChar(CP_UTF8, 0, text.c_str(), -1, NULL, 0);
            if (textLen > 0) {
                wchar_t* wtext = new wchar_t[textLen];
                MultiByteToWideChar(CP_UTF8, 0, text.c_str(), -1, wtext, textLen);
                config.text = wtext;
                delete[] wtext;
            }
            
            int urlLen = MultiByteToWideChar(CP_UTF8, 0, url.c_str(), -1, NULL, 0);
            if (urlLen > 0) {
                wchar_t* wurl = new wchar_t[urlLen];
                MultiByteToWideChar(CP_UTF8, 0, url.c_str(), -1, wurl, urlLen);
                config.url = wurl;
                delete[] wurl;
            }
            
            buttonConfigs[id] = config;
        }
    }
    file.close();
}

// 初始化按钮布局
void InitButtons() {
    int margin = 10;
    int spacing = 2; // 间距由 5 减小到 2
    
    // 宽度保持不变，高度减少 35%
    int btnWidth = (WINDOW_WIDTH - 2 * margin - 2 * spacing) / 3;
    int btnHeight = (int)(btnWidth * 0.65); // 变成扁长方形

    int startY = 25; 

    // 多彩配色方案 (9种颜色)
    Color colors[] = {
        Color(255, 255, 89, 94),   // 1: 红
        Color(255, 255, 202, 58),  // 2: 黄
        Color(255, 138, 201, 38),  // 3: 绿
        Color(255, 25, 130, 196),  // 4: 蓝
        Color(255, 106, 76, 147),  // 5: 紫
        Color(255, 255, 159, 28),  // 6: 橙
        Color(255, 0, 168, 232),   // 7: 青
        Color(255, 241, 91, 181),  // 8: 粉
        Color(255, 100, 100, 100)  // 9: Set (深灰)
    };

    // 1. 创建 9 个功能按钮 (3x3)
    for (int i = 0; i < 9; ++i) {
        int row = i / 3;
        int col = i % 3;
        
        MyButton btn;
        btn.rect = Rect(margin + col * (btnWidth + spacing), 
                        startY + row * (btnHeight + spacing), 
                        btnWidth, btnHeight);
        btn.id = i + 1;
        
        // 根据按钮 ID 设置文字和 URL
        if (i == 8) {
            // 按钮 9: 设置按钮
            btn.text = L"Set"; 
            btn.url = L"";
        } else if (buttonConfigs.find(i + 1) != buttonConfigs.end()) {
            // 按钮 4-8: 从配置文件读取
            btn.text = buttonConfigs[i + 1].text;
            btn.url = buttonConfigs[i + 1].url;
        } else {
            // 按钮 1-3: 默认显示数字，暂无 URL
            btn.text = std::to_wstring(i + 1);
            btn.url = L"";
        }
        
        btn.baseColor = Color(220, colors[i].GetR(), colors[i].GetG(), colors[i].GetB());

        gridButtons.push_back(btn);
    }

    // 2. 创建右上角关闭按钮
    closeButton.rect = Rect(WINDOW_WIDTH - 20, 3, 15, 15); // 上移至 y=3
    closeButton.text = L"×";
    closeButton.id = 999;
    closeButton.baseColor = Color(0, 0, 0, 0); 
}

// 窗口过程函数
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);

        HDC hMemDC = CreateCompatibleDC(hdc);
        HBITMAP hBitmap = CreateCompatibleBitmap(hdc, WINDOW_WIDTH, WINDOW_HEIGHT);
        SelectObject(hMemDC, hBitmap);

        Graphics graphics(hMemDC);
        graphics.SetSmoothingMode(SmoothingModeAntiAlias);

        // 1. 背景
        LinearGradientBrush bgBrush(Point(0, 0), Point(0, WINDOW_HEIGHT), 
            Color(255, 30, 30, 46), Color(255, 20, 20, 30));
        graphics.FillRectangle(&bgBrush, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);

        // 2. 标题 (上移)
        FontFamily fontFamily(L"Segoe UI");
        Font titleFont(&fontFamily, 12, FontStyleBold, UnitPixel);
        SolidBrush textBrush(Color(255, 255, 255, 255));
        graphics.DrawString(L"Mini Tools", -1, &titleFont, PointF(10, 4), &textBrush); // y=4

        // 3. 绘制九宫格按钮
        for (const auto& btn : gridButtons) {
            Color drawColor = btn.baseColor;
            if (btn.isPressed) drawColor = Color(255, 127, 90, 240); 
            else if (btn.isHovered) drawColor = Color(255, 80, 80, 100); 

            SolidBrush btnBrush(drawColor);
            DrawRoundRec(graphics, btnBrush, btn.rect, 6); 

            // 按钮文字
            Font btnFont(&fontFamily, 11, FontStyleRegular, UnitPixel);
            
            RectF bounds;
            graphics.MeasureString(btn.text.c_str(), -1, &btnFont, PointF(0, 0), &bounds);
            float textX = btn.rect.X + (btn.rect.Width - bounds.Width) / 2;
            float textY = btn.rect.Y + (btn.rect.Height - bounds.Height) / 2;
            
            graphics.DrawString(btn.text.c_str(), -1, &btnFont, PointF(textX, textY), &textBrush);
        }

        // 4. 绘制关闭按钮
        if (closeButton.isHovered) {
            SolidBrush closeBg(Color(255, 232, 17, 35)); 
            graphics.FillEllipse(&closeBg, closeButton.rect);
        }
        Font closeFont(&fontFamily, 14, FontStyleRegular, UnitPixel); 
        graphics.DrawString(closeButton.text.c_str(), -1, &closeFont, 
            PointF(closeButton.rect.X + 4, closeButton.rect.Y - 2), &textBrush); // 微调文字位置

        BitBlt(hdc, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, hMemDC, 0, 0, SRCCOPY);
        DeleteObject(hBitmap);
        DeleteDC(hMemDC);
        EndPaint(hWnd, &ps);
        return 0;
    }
    case WM_MOUSEMOVE: {
        int x = LOWORD(lParam);
        int y = HIWORD(lParam);
        bool needRepaint = false;

        // 检查九宫格
        for (auto& btn : gridButtons) {
            bool hit = btn.rect.Contains(x, y);
            if (btn.isHovered != hit) {
                btn.isHovered = hit;
                needRepaint = true;
            }
        }

        // 检查关闭按钮
        bool closeHit = closeButton.rect.Contains(x, y);
        if (closeButton.isHovered != closeHit) {
            closeButton.isHovered = closeHit;
            needRepaint = true;
        }

        if (needRepaint) InvalidateRect(hWnd, NULL, FALSE);
        
        // 允许拖拽窗口 (如果在顶部区域且没按到关闭按钮)
        if (y < 50 && !closeButton.isHovered && wParam == MK_LBUTTON) {
             SendMessage(hWnd, WM_NCLBUTTONDOWN, HTCAPTION, 0);
        }

        return 0;
    }
    case WM_LBUTTONDOWN: {
        int x = LOWORD(lParam);
        int y = HIWORD(lParam);
        
        for (auto& btn : gridButtons) {
            if (btn.rect.Contains(x, y)) {
                btn.isPressed = true;
                InvalidateRect(hWnd, NULL, FALSE);
            }
        }
        
        if (closeButton.rect.Contains(x, y)) {
            closeButton.isPressed = true;
        }
        return 0;
    }
    case WM_LBUTTONUP: {
        int x = LOWORD(lParam);
        int y = HIWORD(lParam);

        for (auto& btn : gridButtons) {
            if (btn.isPressed) {
                btn.isPressed = false;
                InvalidateRect(hWnd, NULL, FALSE);
                if (btn.rect.Contains(x, y)) {
                    if (btn.id == 9) {
                        // 设置按钮
                        MessageBoxW(hWnd, L"Settings Clicked!", L"Info", MB_OK);
                    } else if (!btn.url.empty()) {
                        // 如果按钮有配置 URL，则打开它
                        ShellExecuteW(NULL, L"open", btn.url.c_str(), NULL, NULL, SW_SHOWNORMAL);
                    } else {
                        // 没有配置 URL 的按钮显示提示
                        std::wstring msg = L"Button " + std::to_wstring(btn.id) + L" Clicked\n(No URL configured)";
                        MessageBoxW(hWnd, msg.c_str(), L"Info", MB_OK);
                    }
                }
            }
        }

        if (closeButton.isPressed) {
            closeButton.isPressed = false;
            if (closeButton.rect.Contains(x, y)) {
                PostQuitMessage(0); // 关闭程序
            }
        }
        return 0;
    }
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hWnd, message, wParam, lParam);
}

int APIENTRY wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPWSTR lpCmdLine, int nCmdShow) {
    GdiplusStartupInput gdiplusStartupInput;
    GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, NULL);

    LoadConfig();  // 加载配置文件
    InitButtons(); // 初始化按钮数据

    WNDCLASSEXW wcex = {0};
    wcex.cbSize = sizeof(WNDCLASSEX);
    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.hInstance = hInstance;
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.lpszClassName = L"MiniToolsUI";
    RegisterClassExW(&wcex);

    int screenW = GetSystemMetrics(SM_CXSCREEN);
    int screenH = GetSystemMetrics(SM_CYSCREEN);
    int xPos = (screenW - WINDOW_WIDTH) / 2;
    int yPos = (screenH - WINDOW_HEIGHT) / 2;

    HWND hWnd = CreateWindowW(L"MiniToolsUI", L"Mini Tools", 
        WS_POPUP | WS_VISIBLE,
        xPos, yPos, WINDOW_WIDTH, WINDOW_HEIGHT, 
        nullptr, nullptr, hInstance, nullptr);

    if (!hWnd) return FALSE;

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    GdiplusShutdown(gdiplusToken);
    return (int)msg.wParam;
}
