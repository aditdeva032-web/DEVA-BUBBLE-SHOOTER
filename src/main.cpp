#include <cmath>
#include <iostream>
#include <array>
#include <vector>
#include <queue>
#include <random>
#include <algorithm>
#include <chrono>
#include <thread>
#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

using namespace std;

constexpr int ROWS = 10;
constexpr int COLS = 20;
constexpr int COLOR_COUNT = 5;

using Board = array<array<char, COLS>, ROWS>;

const string RESET   = "\033[0m";
const string RED     = "\033[1;31m";
const string GREEN   = "\033[1;32m";
const string YELLOW  = "\033[1;33m";
const string BLUE    = "\033[1;34m";
const string MAGENTA = "\033[1;35m";
const string CYAN    = "\033[1;36m";
const string WHITE   = "\033[1;37m";

const char bubbleTypes[COLOR_COUNT] = {'R', 'G', 'Y', 'B', 'M'};

const string colors[COLOR_COUNT] = {
    RED, GREEN, YELLOW, BLUE, MAGENTA
};

mt19937 rng(random_device{}());

vector<char> ammoBag;
int ammoIndex = 0;

void refillAmmo() {
    ammoBag.assign(bubbleTypes, bubbleTypes + COLOR_COUNT);
    shuffle(ammoBag.begin(), ammoBag.end(), rng);
    ammoIndex = 0;
}

char randomBubble() {
    if (ammoIndex >= static_cast<int>(ammoBag.size()))
        refillAmmo();

    return ammoBag[ammoIndex++];
}

string colorOf(char bubble) {
    for (int i = 0; i < COLOR_COUNT; i++)
        if (bubble == bubbleTypes[i])
            return colors[i];

    if (bubble == '#')
        return WHITE;

    return RESET;
}

char nextColor(char bubble) {
    for (int i = 0; i < COLOR_COUNT; i++)
        if (bubble == bubbleTypes[i])
            return bubbleTypes[(i + 1) % COLOR_COUNT];

    return bubbleTypes[0];
}

char readKey() {
#ifdef _WIN32
    return static_cast<char>(_getch());
#else
    termios oldSettings, newSettings;
    tcgetattr(STDIN_FILENO, &oldSettings);
    newSettings = oldSettings;
    newSettings.c_lflag &= ~(ICANON | ECHO);
    newSettings.c_cc[VMIN] = 1;
    newSettings.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &newSettings);
    char key = 0;
    read(STDIN_FILENO, &key, 1);
    tcsetattr(STDIN_FILENO, TCSANOW, &oldSettings);
    return key;
#endif
}

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    cout << "\033[2J\033[H";
#endif
}

void pauseAnimation(int milliseconds) {
    this_thread::sleep_for(chrono::milliseconds(milliseconds));
}

void showTitle() {
    cout << CYAN;
    cout << "============================================================\n";
    cout << "                 DEVA BUBBLE SHOOTER\n";
    cout << "                    MODE TANTANGAN\n";
    cout << "============================================================\n";
    cout << RESET;
}

string challengeName(int level) {
    switch ((level - 1) % 6) {
        case 0: return "GALAKSI SPIRAL";
        case 1: return "BENTENG BERLIAN";
        case 2: return "ULAR BERGELOMBANG";
        case 3: return "BENTENG TENGKORAK";
        case 4: return "INTI KEKACAUAN";
        default: return "PENJAGA TERAKHIR";
    }
}

string challengeDescription(int level) {
    switch ((level - 1) % 6) {
        case 0: return "Tembus jalur spiral menuju pusat galaksi.";
        case 1: return "Runtuhkan lapisan pertahanan berlian.";
        case 2: return "Hancurkan jalur ular yang berkelok.";
        case 3: return "Tembus pertahanan benteng tengkorak.";
        case 4: return "Buka lapisan pelindung inti kekacauan.";
        default: return "Hancurkan seluruh pertahanan penjaga terakhir.";
    }
}

void showMenu() {
    cout << "\n==================== MENU UTAMA ====================\n";
    cout << GREEN << " [1] " << WHITE << "MULAI TANTANGAN\n";
    cout << YELLOW << " [2] " << WHITE << "CARA BERMAIN\n";
    cout << BLUE << " [3] " << WHITE << "TENTANG PERMAINAN\n";
    cout << RED << " [4] " << WHITE << "KELUAR\n";
    cout << RESET;
    cout << "===================================================\n";
}

void showInstructions() {
    clearScreen();
    showTitle();

    cout << YELLOW << "\nCARA BERMAIN\n" << RESET;
    cout << "A      : Gerakkan pelontar ke kiri\n";
    cout << "D      : Gerakkan pelontar ke kanan\n";
    cout << "SPACE  : Tembakkan bola lurus ke atas\n";
    cout << "X      : Tukar bola saat ini dengan bola berikutnya\n";
    cout << "Q      : Kembali ke menu utama\n\n";

    cout << "Cocokkan minimal 3 bola yang saling terhubung dengan warna sama.\n";
    cout << "Batu (#) tidak dapat dicocokkan secara langsung.\n";
    cout << "Ledakkan kelompok bola di dekat batu untuk menghancurkannya.\n";
    cout << "Kelompok bola melayang akan jatuh ketika kehilangan penyangga di bagian atas.\n";
    cout << "Beberapa level memiliki jumlah tembakan terbatas.\n";
    cout << "Tidak ada batas waktu.\n";

    cout << "\nTekan ENTER untuk kembali...";
    cin.get();
}

void showAbout() {
    clearScreen();
    showTitle();

    cout << YELLOW << "\nTENTANG PERMAINAN\n" << RESET;
    cout << "Nama Game : DEVA BUBBLE SHOOTER\n";
    cout << "Mode      : Mode Tantangan\n";
    cout << "Bahasa    : C++17\n";
    cout << "Platform  : Terminal\n";
    cout << "Versi     : 0.7.0\n";
    cout << "Pengembang: DEVA ARDITIA SUWITKA\n";

    cout << "\nTekan ENTER untuk kembali...";
    cin.get();
}

void emptyBoard(Board &board) {
    for (auto &row : board)
        row.fill('.');
}

int countBubbles(const Board &board) {
    int total = 0;

    for (const auto &row : board)
        for (char cell : row)
            if (cell != '.' && cell != '#')
                total++;

    return total;
}

int countStones(const Board &board) {
    int total = 0;

    for (const auto &row : board)
        for (char cell : row)
            if (cell == '#')
                total++;

    return total;
}

int countColor(const Board &board, char target) {
    int total = 0;

    for (const auto &row : board)
        for (char cell : row)
            if (cell == target)
                total++;

    return total;
}

// Every level has a different formation mechanic.
void initializeBoard(Board &board, int level) {
    emptyBoard(board);

    int type = (level - 1) % 6;
    int cycle = (level - 1) / 6;

    auto bubble = [&](int r, int c, int color) {
        if (r >= 0 && r < ROWS && c >= 0 && c < COLS)
            board[r][c] = bubbleTypes[(color + cycle) % COLOR_COUNT];
    };

    auto stone = [&](int r, int c) {
        if (r >= 0 && r < ROWS && c >= 0 && c < COLS)
            board[r][c] = '#';
    };

    // 1. GALAKSI SPIRAL: cincin persegi yang terbuka.
    if (type == 0) {
        for (int c = 2; c <= 17; c++) {
            bubble(0, c, c / 4);
            bubble(1, c, c / 4);
            bubble(8, c, c / 4 + 1);
        }

        for (int r = 2; r <= 8; r++) {
            bubble(r, 17, r / 2);
            bubble(r, 2, r / 2 + 1);
        }

        for (int c = 5; c <= 17; c++) {
            bubble(2, c, c / 4 + 1);
            bubble(7, c, c / 4 + 2);
        }

        for (int r = 3; r <= 7; r++)
            bubble(r, 14, r / 2 + 2);

        for (int c = 5; c <= 14; c++)
            bubble(4, c, c / 4 + 3);

        for (int r = 4; r <= 6; r++)
            bubble(r, 5, r / 2);

        if (cycle > 0) {
            stone(2, 8);
            stone(7, 12);
        }
    }

    // 2. BENTENG BERLIAN.
    else if (type == 1) {
        for (int r = 0; r < 9; r++) {
            int width = (r <= 4) ? 2 + r * 2 : 2 + (8 - r) * 2;

            for (int c = 0; c < COLS; c++) {
                if (abs(c - 9) <= width)
                    bubble(r, c, r / 2);
            }
        }

        stone(3, 7);
        stone(3, 11);
        stone(5, 9);
    }

    // 3. ULAR BERGELOMBANG.
    else if (type == 2) {
        for (int c = 1; c <= 18; c++) {
            int r = 1 + static_cast<int>(
                2.0 + 2.0 * sin(c * 0.65)
            );

            for (int t = -1; t <= 1; t++)
                bubble(r + t, c, c / 4);
        }

        for (int c = 2; c <= 17; c += 5)
            bubble(7, c, c / 5 + 1);
    }

    // 4. BENTENG TENGKORAK.
    else if (type == 3) {
        for (int r = 0; r <= 7; r++) {
            for (int c = 2; c <= 17; c++) {
                bool head = r <= 4;
                bool skull = head && abs(c - 9) <= 7 - r;
                bool jaw = r >= 5 && c >= 5 && c <= 14;

                if (skull || jaw)
                    bubble(r, c, (r / 2 + c / 5));
            }
        }

        // Rongga mata dan hidung.
        for (int r = 2; r <= 3; r++) {
            for (int c = 5; c <= 7; c++)
                board[r][c] = '.';

            for (int c = 12; c <= 14; c++)
                board[r][c] = '.';
        }

        board[4][9] = '.';
        stone(6, 7);
        stone(6, 11);
    }

    // 5. INTI KEKACAUAN.
    else if (type == 4) {
        for (int r = 0; r <= 7; r++) {
            for (int c = 1; c < COLS - 1; c++) {
                int distance = abs(c - 9);

                if (distance <= 8 - r / 2)
                    bubble(r, c, (distance / 3 + r / 2));
            }
        }

        stone(2, 7);
        stone(2, 11);
        stone(4, 8);
        stone(4, 10);
    }

    // 6. PENJAGA TERAKHIR.
    else {
        for (int r = 0; r <= 7; r++) {
            for (int c = 1; c < COLS - 1; c++) {
                int distance = abs(c - 9);

                if (distance <= 9 - r / 2)
                    bubble(r, c, (r / 2 + c / 4));
            }
        }

        stone(2, 5);
        stone(2, 6);
        stone(2, 13);
        stone(2, 14);
        stone(4, 8);
        stone(4, 9);
        stone(4, 10);
    }
}

vector<pair<int, int>> findCluster(
    const Board &board,
    int startRow,
    int startCol
) {
    vector<pair<int, int>> cluster;

    if (startRow < 0 || startRow >= ROWS ||
        startCol < 0 || startCol >= COLS)
        return cluster;

    char target = board[startRow][startCol];

    if (target == '.' || target == '#')
        return cluster;

    bool visited[ROWS][COLS] = {};
    queue<pair<int, int>> q;

    q.push({startRow, startCol});
    visited[startRow][startCol] = true;

    const int dr[] = {-1, 1, 0, 0};
    const int dc[] = {0, 0, -1, 1};

    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();

        cluster.push_back({r, c});

        for (int i = 0; i < 4; i++) {
            int nr = r + dr[i];
            int nc = c + dc[i];

            if (nr < 0 || nr >= ROWS ||
                nc < 0 || nc >= COLS)
                continue;

            if (!visited[nr][nc] &&
                board[nr][nc] == target) {
                visited[nr][nc] = true;
                q.push({nr, nc});
            }
        }
    }

    return cluster;
}

// Remove bubbles and stones that are no longer connected to the ceiling.
int removeFloatingBubbles(Board &board) {
    bool connected[ROWS][COLS] = {};
    queue<pair<int, int>> q;

    for (int c = 0; c < COLS; c++) {
        if (board[0][c] != '.') {
            connected[0][c] = true;
            q.push({0, c});
        }
    }

    const int dr[] = {-1, 1, 0, 0};
    const int dc[] = {0, 0, -1, 1};

    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();

        for (int i = 0; i < 4; i++) {
            int nr = r + dr[i];
            int nc = c + dc[i];

            if (nr < 0 || nr >= ROWS ||
                nc < 0 || nc >= COLS)
                continue;

            if (!connected[nr][nc] &&
                board[nr][nc] != '.') {
                connected[nr][nc] = true;
                q.push({nr, nc});
            }
        }
    }

    int removed = 0;

    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (board[r][c] != '.' && !connected[r][c]) {
                board[r][c] = '.';
                removed++;
            }
        }
    }

    return removed;
}

// A stone breaks when a matching cluster is popped beside it.
int damageAdjacentStones(
    Board &board,
    const vector<pair<int, int>> &cluster
) {
    bool hit[ROWS][COLS] = {};
    const int dr[] = {-1, 1, 0, 0};
    const int dc[] = {0, 0, -1, 1};

    for (auto [r, c] : cluster) {
        for (int i = 0; i < 4; i++) {
            int nr = r + dr[i];
            int nc = c + dc[i];

            if (nr >= 0 && nr < ROWS &&
                nc >= 0 && nc < COLS &&
                board[nr][nc] == '#') {
                hit[nr][nc] = true;
            }
        }
    }

    int broken = 0;

    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (hit[r][c]) {
                board[r][c] = '.';
                broken++;
            }
        }
    }

    return broken;
}

bool boardIsEmpty(const Board &board) {
    for (const auto &row : board)
        for (char cell : row)
            if (cell != '.')
                return false;

    return true;
}

bool bottomReached(const Board &board) {
    for (int c = 0; c < COLS; c++)
        if (board[ROWS - 1][c] != '.')
            return true;

    return false;
}

// The projectile travels vertically and attaches beneath
// the lowest occupied cell in its selected column.
int findLandingRow(const Board &board, int column) {
    for (int r = ROWS - 1; r >= 0; r--) {
        if (board[r][column] != '.')
            return r + 1;
    }

    return 0;
}

char targetColorForLevel(int level) {
    return bubbleTypes[(level + (level - 1) / 6) % 5];
}

void drawBoard(
    const Board &board,
    int aimColumn,
    char current,
    char next,
    int score,
    int level,
    int shotsLeft,
    int shotLimit,
    int projectileRow = -1
) {
    clearScreen();
    showTitle();

    cout << WHITE
         << " TINGKAT: " << level
         << "   SKOR: " << score
         << "   TANTANGAN: " << challengeName(level)
         << RESET << "\n";

    if (shotLimit > 0)
        cout << YELLOW << " SISA TEMBAKAN: " << shotsLeft
             << " / " << shotLimit << RESET << "\n";
    else
        cout << GREEN << " TEMBAKAN: TANPA BATAS" << RESET << "\n";

    if ((level - 1) % 6 == 4) {
        char target = targetColorForLevel(level);
        cout << " WARNA TARGET: "
             << colorOf(target) << " O " << RESET
             << "\n";
    }

    cout << "\n";
    cout << "   +------------------------------------------------------------+\n";

    for (int r = 0; r < ROWS; r++) {
        cout << "   |";

        for (int c = 0; c < COLS; c++) {
            if (r == projectileRow && c == aimColumn) {
                cout << colorOf(current) << " O " << RESET;
            } else if (board[r][c] == '.') {
                cout << " . ";
            } else if (board[r][c] == '#') {
                cout << WHITE << " # " << RESET;
            } else {
                cout << colorOf(board[r][c]) << " O " << RESET;
            }
        }

        cout << "|\n";
    }

    cout << "   +------------------------------------------------------------+\n";
    cout << "    ";

    for (int c = 0; c < COLS; c++) {
        if (c == aimColumn)
            cout << CYAN << " ↑ " << RESET;
        else
            cout << "   ";
    }

    cout << "\n\n";
    cout << " SAAT INI: " << colorOf(current) << " O " << RESET;
    cout << "       BERIKUTNYA: " << colorOf(next) << " O " << RESET;

    cout << "\n\n";
    cout << YELLOW;
    cout << " A: KIRI   D: KANAN   SPACE: TEMBAK\n";
    cout << " X: TUKAR   Q: MENU\n";
    cout << RESET;
}

void showLevelIntro(int level) {
    clearScreen();
    showTitle();

    cout << YELLOW << "\n\n";
    cout << "               LEVEL " << level << "\n";
    cout << "          " << challengeName(level) << "\n";
    cout << RESET;

    cout << "\n" << challengeDescription(level) << "\n";

    if (level >= 5)
        cout << RED << "\nTEMBAKAN TERBATAS: RENCANAKAN SETIAP LANGKAH!\n" << RESET;
    else
        cout << GREEN << "\nTEMBAKAN TANPA BATAS. SUSUN STRATEGIMU!\n" << RESET;

    cout.flush();
    pauseAnimation(1800);
}

void showWinAnimation(int level, int score, int bonus) {
    const string frames[] = {
        "      *       .       *       .       *",
        "   .      *       .       *      .",
        "      *       .       *       .       *",
        "   *      .       *       .      *"
    };

    for (int i = 0; i < 6; i++) {
        clearScreen();
        showTitle();

        cout << YELLOW << "\n\n";
        cout << frames[i % 4] << "\n\n";
        cout << RESET;

        cout << GREEN;
        cout << "        ********************************\n";
        cout << "              TINGKAT BERHASIL DISELESAIKAN!\n";
        cout << "        ********************************\n";
        cout << RESET;

        cout << "\n        Tingkat     : " << level;
        cout << "\n        Skor        : " << score;
        cout << "\n        Bonus Tingkat : " << bonus;

        cout << YELLOW << "\n\n";
        cout << frames[(i + 1) % 4] << "\n";
        cout << RESET;

        cout.flush();
        pauseAnimation(220);
    }

    clearScreen();
    showTitle();

    cout << GREEN;
    cout << "\n\n";
    cout << "        *** TINGKAT BERHASIL DITUNTASKAN! ***\n";
    cout << RESET;

    cout << "\n        Menyiapkan tantangan berikutnya...";
    cout.flush();
    pauseAnimation(1300);
}

void showGameOver(int level, int score) {
    clearScreen();
    showTitle();

    cout << RED;
    cout << "\n\n             P E R M A I N A N   B E R A K H I R\n";
    cout << RESET;

    cout << "\n       Tingkat terakhir : " << level;
    cout << "\n       Skor akhir: " << score;
    cout << "\n\n       Tekan tombol apa saja untuk kembali ke menu...";

    readKey();
}

void playGame() {
    int level = 1;
    int score = 0;

    bool quit = false;
    bool gameOver = false;

    refillAmmo();

    while (!quit && !gameOver) {
        showLevelIntro(level);

        Board board;
        initializeBoard(board, level);

        int aimColumn = COLS / 2;

        char current = randomBubble();
        char next = randomBubble();

        // Limited shots begin at level 5.
        int shotLimit = level >= 5
            ? max(24, 42 - min(level, 18))
            : 0;

        int shotsLeft = shotLimit;
        bool wonLevel = false;

        while (!wonLevel && !gameOver && !quit) {
            drawBoard(
                board, aimColumn, current, next,
                score, level, shotsLeft, shotLimit
            );

            char key = readKey();

            if (key == 'q' || key == 'Q') {
                quit = true;
            }

            else if (key == 'a' || key == 'A') {
                aimColumn = max(0, aimColumn - 1);
            }

            else if (key == 'd' || key == 'D') {
                aimColumn = min(COLS - 1, aimColumn + 1);
            }

            else if (key == 'x' || key == 'X') {
                swap(current, next);
            }

            else if (key == ' ') {
                if (shotLimit > 0 && shotsLeft <= 0) {
                    gameOver = true;
                    continue;
                }

                int landingRow = findLandingRow(board, aimColumn);

                if (landingRow >= ROWS) {
                    gameOver = true;
                    continue;
                }

                if (shotLimit > 0)
                    shotsLeft--;

                // Straight projectile animation.
                for (int r = ROWS - 1; r >= landingRow; r--) {
                    drawBoard(
                        board, aimColumn, current, next,
                        score, level, shotsLeft, shotLimit, r
                    );

                    cout.flush();
                    pauseAnimation(40);
                }

                board[landingRow][aimColumn] = current;

                auto cluster = findCluster(
                    board, landingRow, aimColumn
                );

                if (cluster.size() >= 3) {
                    int removed = static_cast<int>(cluster.size());

                    // Damage adjacent stones before removing the cluster.
                    int brokenStones =
                        damageAdjacentStones(board, cluster);

                    for (auto [r, c] : cluster)
                        board[r][c] = '.';

                    int fallen = removeFloatingBubbles(board);

                    score += removed * 10;
                    score += brokenStones * 25;
                    score += fallen * 15;

                }

                // Victory is checked before defeat.
                if (boardIsEmpty(board)) {
                    wonLevel = true;
                } else if (bottomReached(board)) {
                    gameOver = true;
                } else if (shotLimit > 0 && shotsLeft <= 0) {
                    gameOver = true;
                }

                if (!wonLevel && !gameOver) {
                    current = next;
                    next = randomBubble();
                }
            }
        }

        if (wonLevel && !quit) {
            int bonus = 100 + level * 25;

            if (shotLimit > 0)
                bonus += shotsLeft * 10;

            score += bonus;

            showWinAnimation(level, score, bonus);

            // Only a completed level unlocks the next one.
            level++;

            clearScreen();
            showTitle();

            cout << GREEN;
            cout << "\n          TINGKAT BARU TERBUKA: " << level << "\n";
            cout << RESET;

            cout << "\n          " << challengeName(level);
            cout << "\n          " << challengeDescription(level);

            cout.flush();
            pauseAnimation(1200);
        }
    }

    if (gameOver)
        showGameOver(level, score);
}

int main() {
    while (true) {
        clearScreen();
        showTitle();
        showMenu();

        cout << YELLOW << "\nPilih menu: " << RESET;

        int choice;

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');

            cout << RED << "Masukan tidak valid!\n" << RESET;
            cout << "Tekan ENTER...";
            cin.get();

            continue;
        }

        cin.ignore(10000, '\n');

        switch (choice) {
            case 1:
                playGame();
                break;

            case 2:
                showInstructions();
                break;

            case 3:
                showAbout();
                break;

            case 4:
                clearScreen();
                cout << CYAN;
                cout << "\nTerima kasih telah bermain DEVA BUBBLE SHOOTER!\n";
                cout << RESET;
                return 0;

            default:
                cout << RED << "\nPilihan menu tidak valid!\n"
                     << RESET;

                cout << "Tekan ENTER...";
                cin.get();
        }
    }
}
