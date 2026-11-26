#include <windows.h>
#include <string>

// Подключаем IV-SDK (скачивается автоматически при сборке в GitHub Actions)
#include "IVSDK.cpp"

// Состояние меню и читов
bool g_MenuOpen = false;
bool g_GodMode = false;
bool g_NeverWanted = false;
bool g_BikeJump = false;

HWND g_Win10Window = NULL;
HWND g_BtnAll = NULL;
HWND g_ChkGod = NULL;
HWND g_ChkWanted = NULL;
HWND g_ChkJump = NULL;

// ID элементов управления Windows 10 окна
#define ID_BTN_ALL      101
#define ID_CHK_GOD      102
#define ID_CHK_WANTED   103
#define ID_CHK_JUMP     104
#define ID_BTN_SANCHEZ  105
#define ID_BTN_FIX      106

// Флаги действий, выполняемых в основном игровом потоке GTA IV
bool g_DoSpawnSanchez = false;
bool g_DoFixVehicle = false;

// Стилизация под строгий плоский стиль Windows 10 (тёмная тема + синий акцент #0078D7)
HBRUSH hBgBrush = CreateSolidBrush(RGB(30, 30, 30));
HBRUSH hAccentBrush = CreateSolidBrush(RGB(0, 120, 215));
HFONT hWin10Font = CreateFontA(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
    DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
    DEFAULT_PITCH | FF_SWISS, "Segoe UI");
HFONT hWin10Bold = CreateFontA(16, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
    DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
    DEFAULT_PITCH | FF_SWISS, "Segoe UI");

void UpdateCheckboxes() {
    if (!g_Win10Window) return;
    SendMessage(g_ChkGod, BM_SETCHECK, g_GodMode ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessage(g_ChkWanted, BM_SETCHECK, g_NeverWanted ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessage(g_ChkJump, BM_SETCHECK, g_BikeJump ? BST_CHECKED : BST_UNCHECKED, 0);
}

LRESULT CALLBACK TrainerWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CTLCOLORSTATIC:
        case WM_CTLCOLORBTN: {
            HDC hdc = (HDC)wParam;
            SetTextColor(hdc, RGB(240, 240, 240));
            SetBkColor(hdc, RGB(30, 30, 30));
            return (LRESULT)hBgBrush;
        }
        case WM_COMMAND: {
            int id = LOWORD(wParam);
            if (id == ID_BTN_ALL) {
                bool newState = !(g_GodMode && g_NeverWanted && g_BikeJump);
                g_GodMode = newState;
                g_NeverWanted = newState;
                g_BikeJump = newState;
                if (newState) g_DoFixVehicle = true;
                UpdateCheckboxes();
            } else if (id == ID_CHK_GOD) {
                g_GodMode = (SendMessage(g_ChkGod, BM_GETCHECK, 0, 0) == BST_CHECKED);
            } else if (id == ID_CHK_WANTED) {
                g_NeverWanted = (SendMessage(g_ChkWanted, BM_GETCHECK, 0, 0) == BST_CHECKED);
            } else if (id == ID_CHK_JUMP) {
                g_BikeJump = (SendMessage(g_ChkJump, BM_GETCHECK, 0, 0) == BST_CHECKED);
            } else if (id == ID_BTN_SANCHEZ) {
                g_DoSpawnSanchez = true;
            } else if (id == ID_BTN_FIX) {
                g_DoFixVehicle = true;
            }
            break;
        }
        case WM_CLOSE:
            ShowWindow(hwnd, SW_HIDE);
            g_MenuOpen = false;
            return 0;
    }
    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

void CreateWin10OverlayWindow() {
    WNDCLASSA wc = { 0 };
    wc.lpfnWndProc = TrainerWndProc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.hbrBackground = hBgBrush;
    wc.lpszClassName = "m1shIVTrainerWin10";
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    RegisterClassA(&wc);

    // Квадратное окно без скруглений в строгом стиле Windows 10 (WS_POPUP | WS_BORDER)
    g_Win10Window = CreateWindowExA(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
        "m1shIVTrainerWin10",
        "m1shIVTrainer v1.0",
        WS_POPUP | WS_BORDER,
        60, 60, 320, 290,
        NULL, NULL, GetModuleHandle(NULL), NULL
    );

    // Заголовок в стиле Windows 10
    HWND hTitle = CreateWindowA("STATIC", "  m1shIVTrainer v1.0  |  Windows 10 Edition",
        WS_CHILD | WS_VISIBLE | SS_CENTERIMAGE, 0, 0, 320, 32, g_Win10Window, NULL, NULL, NULL);
    SendMessage(hTitle, WM_SETFONT, (WPARAM)hWin10Bold, TRUE);

    // Главная кнопка ALL
    g_BtnAll = CreateWindowA("BUTTON", "[ ALL ]  ВКЛЮЧИТЬ ВСЁ СРАЗУ",
        WS_CHILD | WS_VISIBLE | BS_FLAT, 15, 45, 290, 36, g_Win10Window, (HMENU)ID_BTN_ALL, NULL, NULL);
    SendMessage(g_BtnAll, WM_SETFONT, (WPARAM)hWin10Bold, TRUE);

    // Квадратные чекбоксы
    g_ChkGod = CreateWindowA("BUTTON", " God Mode (Бессмертие Нико и байка)",
        WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX | BS_FLAT, 15, 95, 290, 26, g_Win10Window, (HMENU)ID_CHK_GOD, NULL, NULL);
    SendMessage(g_ChkGod, WM_SETFONT, (WPARAM)hWin10Font, TRUE);

    g_ChkWanted = CreateWindowA("BUTTON", " Never Wanted (Полиции пофиг - 0 звёзд)",
        WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX | BS_FLAT, 15, 128, 290, 26, g_Win10Window, (HMENU)ID_CHK_WANTED, NULL, NULL);
    SendMessage(g_ChkWanted, WM_SETFONT, (WPARAM)hWin10Font, TRUE);

    g_ChkJump = CreateWindowA("BUTTON", " Bike / Car Jump (Прыжок на питбайке по H)",
        WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX | BS_FLAT, 15, 161, 290, 26, g_Win10Window, (HMENU)ID_CHK_JUMP, NULL, NULL);
    SendMessage(g_ChkJump, WM_SETFONT, (WPARAM)hWin10Font, TRUE);

    // Квадратные кнопки действий
    HWND hBtnSanchez = CreateWindowA("BUTTON", "Spawn Sanchez (Питбайк)",
        WS_CHILD | WS_VISIBLE | BS_FLAT, 15, 200, 290, 32, g_Win10Window, (HMENU)ID_BTN_SANCHEZ, NULL, NULL);
    SendMessage(hBtnSanchez, WM_SETFONT, (WPARAM)hWin10Font, TRUE);

    HWND hBtnFix = CreateWindowA("BUTTON", "Fix & Clean Vehicle (Починить)",
        WS_CHILD | WS_VISIBLE | BS_FLAT, 15, 240, 290, 32, g_Win10Window, (HMENU)ID_BTN_FIX, NULL, NULL);
    SendMessage(hBtnFix, WM_SETFONT, (WPARAM)hWin10Font, TRUE);
}

// Основной игровой цикл (вызывается каждый кадр через IV-SDK)
void OnGameProcess() {
    // Открытие/закрытие квадратного окна Windows 10 по Ctrl + T
    static bool ctrlTWasDown = false;
    bool ctrlTDown = (GetAsyncKeyState(VK_CONTROL) & 0x8000) && (GetAsyncKeyState('T') & 0x8000);
    if (ctrlTDown && !ctrlTWasDown) {
        if (!g_Win10Window) CreateWin10OverlayWindow();
        g_MenuOpen = !g_MenuOpen;
        ShowWindow(g_Win10Window, g_MenuOpen ? SW_SHOW : SW_HIDE);
        if (g_MenuOpen) SetForegroundWindow(g_Win10Window);
    }
    ctrlTWasDown = ctrlTDown;

    if (g_MenuOpen && g_Win10Window) {
        MSG msg;
        while (PeekMessageA(&msg, g_Win10Window, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }
    }

    CPed* playerPed = CPlayerInfo::FindPlayerPed();
    if (!playerPed) return;

    // 1. God Mode (бессмертие игрока и транспорта)
    if (g_GodMode) {
        playerPed->m_fHealth = 200.0f;
        playerPed->m_fArmour = 100.0f;
        if (playerPed->m_pVehicle) {
            playerPed->m_pVehicle->m_fEngineHealth = 1000.0f;
            playerPed->m_pVehicle->m_fPetrolTankHealth = 1000.0f;
        }
    }

    // 2. Never Wanted (полиции полностью пофиг)
    if (g_NeverWanted) {
        CWanted* wanted = CPlayerInfo::GetPlayerWanted();
        if (wanted) {
            wanted->m_nWantedLevel = 0;
        }
    }

    // 3. Bike / Car Jump по клавише H
    static bool hWasDown = false;
    bool hDown = (GetAsyncKeyState('H') & 0x8000) != 0;
    if (g_BikeJump && hDown && !hWasDown && playerPed->m_pVehicle) {
        playerPed->m_pVehicle->m_vVelocity.z += 0.28f;
    }
    hWasDown = hDown;

    // 4. Починка транспорта
    if (g_DoFixVehicle) {
        g_DoFixVehicle = false;
        if (playerPed->m_pVehicle) {
            playerPed->m_pVehicle->Fix();
            playerPed->m_pVehicle->m_fDirtLevel = 0.0f;
        }
    }

    // 5. Спавн кроссового питбайка Sanchez перед Нико
    if (g_DoSpawnSanchez) {
        g_DoSpawnSanchez = false;
        uint32_t hash = rage::atStringHash("SANCHEZ");
        int modelIdx = 0;
        CModelInfo::GetModelInfo(hash, &modelIdx);
        if (modelIdx > 0) {
            CStreaming::RequestModel(modelIdx, 0);
            CStreaming::LoadAllRequestedModels(false);
            CVector pos = playerPed->GetPosition();
            CMatrix* mat = playerPed->GetMatrix();
            pos.x += mat->up.x * 3.0f;
            pos.y += mat->up.y * 3.0f;
            pos.z += 0.5f;
            CVehicle* bike = CVehicleFactoryNY::CreateVehicle(modelIdx, 1, &pos, false);
            if (bike) {
                CWorld::Add(bike, false);
            }
        }
    }
}

void plugin::Init() {
    plugin::processScriptsEvent::Add(OnGameProcess);
}
