#include <windows.h>
#include <iostream>
#include <string>
#include <cmath>
#include <vector>
#include <sstream>

// --- Class Definitions (from original code) ---
class Player {
public:
    long long gold;
    int keyboardAttackPower;
    int mouseAttackPower;

    Player() : gold(0), keyboardAttackPower(1), mouseAttackPower(1) {}

    long long getKeyboardUpgradeCost() const {
        return keyboardAttackPower * 10;
    }

    long long getMouseUpgradeCost() const {
        return mouseAttackPower * 10;
    }

    void upgradeKeyboard() {
        long long cost = getKeyboardUpgradeCost();
        if (gold >= cost) {
            gold -= cost;
            keyboardAttackPower++;
        }
    }

    void upgradeMouse() {
        long long cost = getMouseUpgradeCost();
        if (gold >= cost) {
            gold -= cost;
            mouseAttackPower++;
        }
    }
};

class Monster {
public:
    int level;
    long long maxHp;
    long long currentHp;

    Monster() : level(1) {
        setStatsForLevel();
    }

    void setStatsForLevel() {
        maxHp = static_cast<long long>(10 * std::pow(1.2, level - 1));
        if (maxHp < 10) maxHp = 10;
        currentHp = maxHp;
    }

    void takeDamage(int damage) {
        currentHp -= damage;
        if (currentHp < 0) currentHp = 0;
    }

    bool isDefeated() {
        return currentHp <= 0;
    }

    long long getGoldReward() {
        return level * 2;
    }

    void levelUp() {
        level++;
        setStatsForLevel();
    }
};


// --- WinAPI Globals ---
HINSTANCE hInst;
HWND hWndMain;
Player player;
Monster monster;

// --- Function Prototypes ---
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
void GameLoop();

// --- WinMain ---
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    hInst = hInstance;

    // 1. Register the window class.
    const char CLASS_NAME[] = "BongoCatSlayerWindowClass";

    WNDCLASS wc = { };
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);


    if (!RegisterClass(&wc)) {
        MessageBox(NULL, "Window Registration Failed!", "Error", MB_ICONEXCLAMATION | MB_OK);
        return 0;
    }

    // 2. Create the window.
    hWndMain = CreateWindowEx(
        0,                              // Optional window styles.
        CLASS_NAME,                     // Window class
        "Bongo Cat Slayer",             // Window text
        WS_OVERLAPPEDWINDOW,            // Window style

        // Size and position
        CW_USEDEFAULT, CW_USEDEFAULT, 800, 600,

        NULL,       // Parent window
        NULL,       // Menu
        hInstance,  // Instance handle
        NULL        // Additional application data
    );

    if (hWndMain == NULL) {
        MessageBox(NULL, "Window Creation Failed!", "Error", MB_ICONEXCLAMATION | MB_OK);
        return 0;
    }

    ShowWindow(hWndMain, nCmdShow);
    UpdateWindow(hWndMain);


    // --- Main Loop ---
    // This replaces the simple console loop.
    // It's a combination of a message loop and a game loop.
    MSG msg = { };
    while (true) {
        // Process all messages in the queue.
        if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                break;
            }
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        } else {
            // No messages waiting, so we can run our game logic.
            GameLoop();
            Sleep(16); // ~60 FPS, and prevents 100% CPU usage
        }
    }


    return (int)msg.wParam;
}

// --- Window Procedure ---
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;

        case WM_PAINT:
            {
                PAINTSTRUCT ps;
                HDC hdc = BeginPaint(hwnd, &ps);

                // --- Start Drawing ---
                // We'll use std::stringstream for easy string formatting.
                std::stringstream ss;

                // Set text color
                SetTextColor(hdc, RGB(0, 0, 0));
                SetBkMode(hdc, TRANSPARENT);

                // Display Monster Info
                ss << "--- Monster (Level " << monster.level << ") ---";
                TextOut(hdc, 10, 10, ss.str().c_str(), ss.str().length());
                ss.str(""); // Clear the stream

                ss << "HP: " << monster.currentHp << " / " << monster.maxHp;
                TextOut(hdc, 10, 30, ss.str().c_str(), ss.str().length());
                ss.str("");

                // Display Player Info
                ss << "--- Player ---";
                TextOut(hdc, 10, 70, ss.str().c_str(), ss.str().length());
                ss.str("");

                ss << "Gold: " << player.gold;
                TextOut(hdc, 10, 90, ss.str().c_str(), ss.str().length());
                ss.str("");

                ss << "Keyboard Attack: " << player.keyboardAttackPower << " (Cost: " << player.getKeyboardUpgradeCost() << "g)";
                TextOut(hdc, 10, 110, ss.str().c_str(), ss.str().length());
                ss.str("");

                ss << "Mouse Attack: " << player.mouseAttackPower << " (Cost: " << player.getMouseUpgradeCost() << "g)";
                TextOut(hdc, 10, 130, ss.str().c_str(), ss.str().length());
                ss.str("");

                // Display Actions
                TextOut(hdc, 10, 170, "--- Actions ---", 15);
                TextOut(hdc, 10, 190, "[K] Keyboard Attack", 19);
                TextOut(hdc, 10, 210, "[M] Mouse Attack", 16);
                TextOut(hdc, 10, 230, "[U] Upgrade", 11);
                TextOut(hdc, 10, 250, "[Q] Quit", 8);


                // --- End Drawing ---
                EndPaint(hwnd, &ps);
            }
            return 0;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

// --- Game Loop ---
void HandleInput();

void GameLoop() {
    HandleInput();

    // Check for monster defeat
    if (monster.isDefeated()) {
        long long goldReward = monster.getGoldReward();
        player.gold += goldReward;
        monster.levelUp();
        // Optional: Add a message to the UI later
    }

    // Trigger a redraw to keep the display updated with the latest game state.
    InvalidateRect(hWndMain, NULL, TRUE);
}

void HandleInput() {
    // Use static variables to track the previous state of keys.
    // This ensures we only process a key press once.
    static bool k_was_pressed = false;
    static bool m_was_pressed = false;
    static bool u_was_pressed = false;
    static bool q_was_pressed = false;

    // GetAsyncKeyState returns a short, with the high-order bit set if the key is down.
    bool k_is_down = (GetAsyncKeyState('K') & 0x8000);
    bool m_is_down = (GetAsyncKeyState('M') & 0x8000);
    bool u_is_down = (GetAsyncKeyState('U') & 0x8000);
    bool q_is_down = (GetAsyncKeyState('Q') & 0x8000);

    // Keyboard Attack
    if (k_is_down && !k_was_pressed) {
        monster.takeDamage(player.keyboardAttackPower);
    }

    // Mouse Attack
    if (m_is_down && !m_was_pressed) {
        monster.takeDamage(player.mouseAttackPower);
    }

    // Upgrade (for simplicity, this version upgrades both)
    // A proper menu would be a next step.
    if (u_is_down && !u_was_pressed) {
        player.upgradeKeyboard();
        player.upgradeMouse();
    }

    // Quit
    if (q_is_down && !q_was_pressed) {
        PostMessage(hWndMain, WM_QUIT, 0, 0);
    }

    // Update previous state for the next frame.
    k_was_pressed = k_is_down;
    m_was_pressed = m_is_down;
    u_was_pressed = u_is_down;
    q_was_pressed = q_is_down;
}
