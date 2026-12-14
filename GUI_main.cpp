#include <windows.h>
#include <memory>
#include <string>
#include <vector>
#include "BoardGame_Framework.h"
#include "Individual_Games_Rest.h"
#include "Misere_Game.h"
#include "Group_Games.h"

constexpr int ID_GAME_COMBO = 100;
constexpr int ID_RESET_BTN  = 101;
constexpr int ID_CELL_BASE  = 200;

std::shared_ptr<bgf::Board<char>> g_board;
std::shared_ptr<bgf::GameEngine<char>> g_engine;
std::vector<HWND> g_cell_buttons;
int g_rows = 3, g_cols = 3;
char g_human_sym = 'X';
HWND g_hwnd_main = nullptr;
HWND g_combo = nullptr;

void refresh_grid_buttons() {
    auto matrix = g_board->get_display_matrix();
    for (int r = 0; r < g_rows; ++r) {
        for (int c = 0; c < g_cols; ++c) {
            int idx = r * g_cols + c;
            std::wstring txt(1, static_cast<wchar_t>(matrix[r][c]));
            SetWindowTextW(g_cell_buttons[idx], txt.c_str());
        }
    }
}

void start_selected_game(int game_index) {
    for (HWND btn : g_cell_buttons) DestroyWindow(btn);
    g_cell_buttons.clear();

    std::vector<std::shared_ptr<bgf::Player<char>>> players(2);
    g_human_sym = 'X';

    if (game_index == 0) { // #1 SUS
        g_rows = 3; g_cols = 3; g_human_sym = 'S';
        g_board = std::make_shared<SUSBoard>();
        players[0] = std::make_shared<bgf::Player<char>>("Human", 'S', bgf::PlayerType::HUMAN);
        players[1] = std::make_shared<SUSMinimaxPlayer>("Smart AI", 'U', g_board.get());
    } else if (game_index == 1) { // #2 Four-in-a-row
        g_rows = 6; g_cols = 7;
        g_board = std::make_shared<FourInARowBoard>();
        players[0] = std::make_shared<bgf::Player<char>>("Human", 'X', bgf::PlayerType::HUMAN);
        players[1] = std::make_shared<FourInARowAIPlayer>("Smart AI", 'O', g_board.get());
    } else if (game_index == 2) { // #5 Misere
        g_rows = 3; g_cols = 3;
        g_board = std::make_shared<MisereBoard>();
        players[0] = std::make_shared<bgf::Player<char>>("Human", 'X', bgf::PlayerType::HUMAN);
        players[1] = std::make_shared<MisereMinimaxPlayer>("Smart AI", 'O', g_board.get());
    } else if (game_index == 3) { // #8 Pyramid
        g_rows = 3; g_cols = 5;
        g_board = std::make_shared<PyramidBoard>();
        players[0] = std::make_shared<bgf::Player<char>>("Human", 'X', bgf::PlayerType::HUMAN);
        players[1] = std::make_shared<PyramidMinimaxPlayer>("Smart AI", 'O', g_board.get());
    } else { // #13 Memory
        g_rows = 3; g_cols = 3;
        g_board = std::make_shared<MemoryBoard>();
        players[0] = std::make_shared<bgf::Player<char>>("Human", 'X', bgf::PlayerType::HUMAN);
        players[1] = std::make_shared<bgf::RandomPlayer<char>>("Random AI", 'O');
    }

    g_engine = std::make_shared<bgf::GameEngine<char>>(g_board, players, nullptr);

    int cell_size = (g_cols > 5) ? 55 : 75;
    for (int r = 0; r < g_rows; ++r) {
        for (int c = 0; c < g_cols; ++c) {
            HWND btn = CreateWindowW(L"BUTTON", L" ",
                WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                30 + c * (cell_size + 5), 80 + r * (cell_size + 5),
                cell_size, cell_size, g_hwnd_main,
                reinterpret_cast<HMENU>(static_cast<INT_PTR>(ID_CELL_BASE + r * g_cols + c)),
                nullptr, nullptr);
            g_cell_buttons.push_back(btn);
        }
    }
    refresh_grid_buttons();
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_CREATE) {
        g_hwnd_main = hwnd;
        g_combo = CreateWindowW(L"COMBOBOX", nullptr,
            CBS_DROPDOWNLIST | WS_CHILD | WS_VISIBLE,
            30, 25, 250, 200, hwnd, reinterpret_cast<HMENU>(ID_GAME_COMBO), nullptr, nullptr);
        SendMessageW(g_combo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"#1 SUS (vs Smart AI)"));
        SendMessageW(g_combo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"#2 Four-in-a-row (vs Smart AI)"));
        SendMessageW(g_combo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"#5 Misere XO (vs Smart AI)"));
        SendMessageW(g_combo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"#8 Pyramid XO (vs Smart AI)"));
        SendMessageW(g_combo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"#13 Memory XO (vs AI)"));
        SendMessageW(g_combo, CB_SETCURSEL, 0, 0);

        CreateWindowW(L"BUTTON", L"New Game",
            WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
            300, 25, 110, 28, hwnd, reinterpret_cast<HMENU>(ID_RESET_BTN), nullptr, nullptr);

        start_selected_game(0);
    } else if (msg == WM_COMMAND) {
        int id = LOWORD(wParam);
        if (id == ID_RESET_BTN || (id == ID_GAME_COMBO && HIWORD(wParam) == CBN_SELCHANGE)) {
            int sel = static_cast<int>(SendMessageW(g_combo, CB_GETCURSEL, 0, 0));
            start_selected_game(sel);
        } else if (id >= ID_CELL_BASE && id < ID_CELL_BASE + g_rows * g_cols) {
            int idx = id - ID_CELL_BASE;
            int r = idx / g_cols, c = idx % g_cols;
            if (g_engine->submit_move(bgf::Move<char>(r, c, g_human_sym))) {
                refresh_grid_buttons();
                g_engine->step_ai();
                refresh_grid_buttons();
            }
        }
    } else if (msg == WM_DESTROY) {
        PostQuitMessage(0);
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int nCmdShow) {
    WNDCLASSW wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = L"CS213BoardSuite";
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    RegisterClassW(&wc);

    HWND hwnd = CreateWindowW(L"CS213BoardSuite", L"CS213 Board Game Suite (GUI Bonus)",
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 520, 520, nullptr, nullptr, hInst, nullptr);
    ShowWindow(hwnd, nCmdShow);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return 0;
}
