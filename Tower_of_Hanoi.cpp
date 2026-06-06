#include <iostream>
#include <vector>
#include <stack>
#include <string>
#include <limits>
#include <algorithm>

const int MAX_DISCS   = 8;
const int MIN_DISCS   = 1;
const char PEG_NAMES[] = {'A', 'B', 'C'};

int numDiscs;
std::stack<int> pegs[3];
int moveCount = 0;

int pegIndex(char c) {
    c = std::toupper(c);
    for (int i = 0; i < 3; ++i)
        if (PEG_NAMES[i] == c) return i;
    return -1;
}
 
int minMoves() {
    // 2^n - 1
    return (1 << numDiscs) - 1;
}

void drawBoard() {
    std::vector<int> cols[3];
    for (int p = 0; p < 3; ++p) {
        std::stack<int> tmp = pegs[p];
        while (!tmp.empty()) { cols[p].push_back(tmp.top()); tmp.pop(); }
        std::reverse(cols[p].begin(), cols[p].end()); // now index 0 = bottom
    }
 
    int width = numDiscs * 2 + 3;
 
    std::cout << "\n";

    for (int row = numDiscs - 1; row >= 0; --row) {
        for (int p = 0; p < 3; ++p) {
            bool hasDisk = (row < (int)cols[p].size());
            int diskSize = hasDisk ? cols[p][row] : 0;
 
            std::string cell(width, ' ');
            int center = width / 2;
 
            if (hasDisk) {
                for (int i = center - diskSize; i <= center + diskSize; ++i)
                    cell[i] = (diskSize % 2 == 0) ? '=' : '#';
                cell[center - diskSize] = '[';
                cell[center + diskSize] = ']';
            } else {
                cell[center] = '|';
            }
 
            std::cout << cell;
            if (p < 2) std::cout << "  ";
        }
        std::cout << "\n";
    }
 
    // Base
    for (int p = 0; p < 3; ++p) {
        std::cout << std::string(width, '-');
        if (p < 2) std::cout << "  ";
    }
    std::cout << "\n";
 
    // Peg labels
    for (int p = 0; p < 3; ++p) {
        int center = width / 2;
        std::string label(width, ' ');
        label[center] = PEG_NAMES[p];
        std::cout << label;
        if (p < 2) std::cout << "  ";
    }
    std::cout << "\n";
 
    std::cout << "\n  Moves: " << moveCount
              << "  |  Optimal: " << minMoves() << "\n\n";
}


bool makeMove(int from, int to) {
    if (pegs[from].empty()) {
        std::cout << "  [!] Peg " << PEG_NAMES[from] << " is empty!\n";
        return false;
    }
    if (!pegs[to].empty() && pegs[to].top() < pegs[from].top()) {
        std::cout << "  [!] Cannot place a larger disc on a smaller one!\n";
        return false;
    }
    pegs[to].push(pegs[from].top());
    pegs[from].pop();
    ++moveCount;
    return true;
}
 
bool isWon() {
    return (int)pegs[1].size() == numDiscs || (int)pegs[2].size() == numDiscs;
}

void autoSolve(int disc, int from, int to, int aux) {
    if (disc == 0) return;
    autoSolve(disc - 1, from, aux, to);
    std::cout << "  Move disc " << disc
              << ": " << PEG_NAMES[from] << " -> " << PEG_NAMES[to] << "\n";
    makeMove(from, to);
    drawBoard();
    autoSolve(disc - 1, aux, to, from);
}

void setupGame(int n) {
    numDiscs = n;
    moveCount = 0;
    for (int p = 0; p < 3; ++p)
        while (!pegs[p].empty()) pegs[p].pop();
    for (int d = n; d >= 1; --d)
        pegs[0].push(d);
}


void printBanner() {
    std::cout << R"(

TOWER  OF  HANOI
 
  RULES:
    • Move all discs from peg A to peg C.
    • Only one disc may be moved at a time.
    • A larger disc may never sit on a smaller one.
 
)";
}


int main() {
    printBanner();

    while (true) {
        std::cout << "  Enter number of discs (" << MIN_DISCS
                  << "-" << MAX_DISCS << "): ";
        if (std::cin >> numDiscs && numDiscs >= MIN_DISCS && numDiscs <= MAX_DISCS)
            break;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "  Invalid input. Try again.\n";
    }
 
    setupGame(numDiscs);
    drawBoard();
 
    std::string line;
    std::cin.ignore();
 
    while (true) {
        std::cout << "  Command  (e.g. 'A C' to move A→C | 'solve' | 'reset' | 'quit'): ";
        std::getline(std::cin, line);

        size_t start = line.find_first_not_of(" \t");
        if (start == std::string::npos) continue;
        line = line.substr(start);

        std::string lower = line;
        std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
 
        if (lower == "quit" || lower == "exit" || lower == "q") {
            std::cout << "\n  Thanks for playing!\n\n";
            break;
        }
 
        if (lower == "reset" || lower == "r") {
            setupGame(numDiscs);
            std::cout << "\n  Game reset.\n";
            drawBoard();
            continue;
        }
 
        if (lower == "solve") {
            setupGame(numDiscs);
            std::cout << "\n  Auto-solving...\n\n";
            autoSolve(numDiscs, 0, 2, 1);
            std::cout << "  Solved in " << moveCount << " moves (optimal: "
                      << minMoves() << ").\n\n";
            std::cout << "  Press Enter to play again or type 'quit' to exit.\n";
            std::getline(std::cin, line);
            if (line.find("quit") != std::string::npos) break;
            setupGame(numDiscs);
            drawBoard();
            continue;
        }

        char from = 0, to = 0;
        if (line.size() >= 2) {
            from = std::toupper(line[0]);
            for (size_t i = 1; i < line.size(); ++i) {
                if (std::isalpha(line[i])) { to = std::toupper(line[i]); break; }
            }
        }
 
        int fi = pegIndex(from), ti = pegIndex(to);
        if (fi == -1 || ti == -1 || fi == ti) {
            std::cout << "  [!] Invalid command. Use peg letters A, B, or C.\n";
            continue;
        }
 
        if (makeMove(fi, ti)) {
            drawBoard();
            if (isWon()) {
                std::cout << "  *** Congratulations! You solved it in " << moveCount
                          << " move" << (moveCount == 1 ? "" : "s") << "! ***\n";
                std::cout << "  (Optimal solution: " << minMoves() << " moves)\n\n";
                std::cout << "  Press Enter to play again or type 'quit' to exit.\n";
                std::getline(std::cin, line);
                if (line.find("quit") != std::string::npos) break;
                setupGame(numDiscs);
                drawBoard();
            }
        }
    }
 
    return 0;
}