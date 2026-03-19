// Lab12.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

// Счётчик решений
int solutions = 0;

// СПОСОБ 1: В ЛОБ С МАТРИЦЕЙ
bool isSafeMatrix(vector<vector<int>>& board, int row, int col, int K) {
    // Проверка вертикали
    for (int i = 0; i < row; i++)
        if (board[i][col] == 1) return false;

    // Проверка диагонали влево-вверх
    for (int i = row, j = col; i >= 0 && j >= 0; i--, j--)
        if (board[i][j] == 1) return false;

    // Проверка диагонали вправо-вверх
    for (int i = row, j = col; i >= 0 && j < K; i--, j++)
        if (board[i][j] == 1) return false;

    return true;
}

void solveMatrix(vector<vector<int>>& board, int row, int K) {
    if (row == K) {
        // Нашли решение
        solutions++;
        cout << "Решение " << solutions << ":\n";
        for (int i = 0; i < K; i++) {
            for (int j = 0; j < K; j++)
                cout << (board[i][j] ? "Q " : ". ");
            cout << endl;
        }
        cout << endl;
        return;
    }

    for (int col = 0; col < K; col++) {
        if (isSafeMatrix(board, row, col, K)) {
            board[row][col] = 1;
            solveMatrix(board, row + 1, K);
            board[row][col] = 0;
        }
    }
}

void queensMatrix(int K) {
    cout << "\n=== СПОСОБ 1: С ИСПОЛЬЗОВАНИЕМ МАТРИЦЫ ===\n";
    solutions = 0;
    vector<vector<int>> board(K, vector<int>(K, 0));
    solveMatrix(board, 0, K);
    cout << "Всего решений: " << solutions << endl;
}

// СПОСОБ 2: АЛГОРИТМ ИЗ ЛЕКЦИИ
void solveLecture(vector<int>& pos, vector<bool>& col,
    vector<bool>& diag1, vector<bool>& diag2, int row, int K) {
    if (row == K) {
        solutions++;
        cout << "Решение " << solutions << ":\n";
        for (int i = 0; i < K; i++) {
            for (int j = 0; j < K; j++)
                cout << (pos[i] == j ? "Q " : ". ");
            cout << endl;
        }
        cout << endl;
        return;
    }

    for (int j = 0; j < K; j++) {
        // Проверяем: не занята ли вертикаль и две диагонали
        if (!col[j] && !diag1[row - j + K - 1] && !diag2[row + j]) {
            pos[row] = j;
            col[j] = true;
            diag1[row - j + K - 1] = true;
            diag2[row + j] = true;

            solveLecture(pos, col, diag1, diag2, row + 1, K);

            col[j] = false;
            diag1[row - j + K - 1] = false;
            diag2[row + j] = false;
        }
    }
}

void queensLecture(int K) {
    cout << "\n=== СПОСОБ 2: АЛГОРИТМ ИЗ ЛЕКЦИИ ===\n";
    solutions = 0;

    // pos[i] - номер столбца для ферзя в строке i
    vector<int> pos(K, 0);

    // Массивы для отслеживания занятых линий
    vector<bool> col(K, false);              // вертикали
    vector<bool> diag1(2 * K - 1, false);      // диагонали (столбец - строка)
    vector<bool> diag2(2 * K - 1, false);      // диагонали (столбец + строка)

    solveLecture(pos, col, diag1, diag2, 0, K);
    cout << "Всего решений: " << solutions << endl;
}

int main() {
    setlocale(LC_ALL, "Rus");
    int K;
    cout << "Введите количество ферзей K: ";
    cin >> K;

    if (K <= 0) {
        cout << "K должно быть положительным числом!\n";
        return 1;
    }

    // Способ 1
    queensMatrix(K);

    // Способ 2
    queensLecture(K);

    return 0;
}

