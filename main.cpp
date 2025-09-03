#include <GLFW/glfw3.h>
#include <iostream>
#include <array>
#include <thread>
#include <chrono>

constexpr int ROWS = 50;
constexpr int COLS = 50;
constexpr float CELL_SIZE = 10.0f;

using Board = std::array<std::array<int, COLS>, ROWS>;

int countAliveNeighbors(const Board& board, int row, int col) {
    int aliveNeighbors = 0;

    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;
            int r = row + i;
            int c = col + j;
            if (r >= 0 && r < ROWS && c >= 0 && c < COLS) {
                aliveNeighbors += board[r][c];
            }
        }
    }

    return aliveNeighbors;
}

void updateBoard(Board& board) {
    Board newBoard{};

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int neighbors = countAliveNeighbors(board, i, j);

            if (board[i][j] == 1) {
                // Alive cell
                if (neighbors < 2 || neighbors > 3) {
                    newBoard[i][j] = 0; // Dies
                } else {
                    newBoard[i][j] = 1; // Survives
                }
            } else {
                // Dead cell
                if (neighbors == 3) {
                    newBoard[i][j] = 1; // Revives
                } else {
                    newBoard[i][j] = 0; // Stays dead
                }
            }
        }
    }

    board = newBoard;
}

void drawBoard(const Board& board) {
    glClear(GL_COLOR_BUFFER_BIT); // Clear the screen

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                float x = j * CELL_SIZE - (COLS / 2.0f) * CELL_SIZE;
                float y = (ROWS / 2.0f) * CELL_SIZE - i * CELL_SIZE;

                glBegin(GL_QUADS);
                glColor3f(1.0f, 1.0f, 1.0f);
                glVertex2f(x, y);
                glVertex2f(x + CELL_SIZE, y);
                glVertex2f(x + CELL_SIZE, y - CELL_SIZE);
                glVertex2f(x, y - CELL_SIZE);
                glEnd();
            }
        }
    }

    glFlush();
}

int main() {
    if (!glfwInit()) {
        std::cerr << "Error initializing GLFW" << std::endl;
        return -1;
    }

    GLFWwindow* window = glfwCreateWindow(600, 600, "Conway's Game of Life - OpenGL", nullptr, nullptr);
    if (!window) {
        glfwTerminate();
        std::cerr << "Failed to create GLFW window" << std::endl;
        return -1;
    }

    glfwMakeContextCurrent(window);

    Board board{};

    // Gosper Glider Gun
    board[5][1] = 1;
    board[5][2] = 1;
    board[6][1] = 1;
    board[6][2] = 1;

    board[5][11] = 1;
    board[6][11] = 1;
    board[7][11] = 1;
    board[4][12] = 1;
    board[8][12] = 1;
    board[3][13] = 1;
    board[9][13] = 1;
    board[3][14] = 1;
    board[9][14] = 1;
    board[6][15] = 1;
    board[4][16] = 1;
    board[8][16] = 1;
    board[5][17] = 1;
    board[6][17] = 1;
    board[7][17] = 1;
    board[6][18] = 1;

    board[3][21] = 1;
    board[4][21] = 1;
    board[5][21] = 1;
    board[3][22] = 1;
    board[4][22] = 1;
    board[5][22] = 1;
    board[2][23] = 1;
    board[6][23] = 1;
    board[1][25] = 1;
    board[2][25] = 1;
    board[6][25] = 1;
    board[7][25] = 1;

    board[3][35] = 1;
    board[3][36] = 1;
    board[4][35] = 1;
    board[4][36] = 1;

    glOrtho(-300.0f, 300.0f, -300.0f, 300.0f, -1.0f, 1.0f);

    while (!glfwWindowShouldClose(window)) {
        drawBoard(board);
        updateBoard(board);

        glfwSwapBuffers(window);
        glfwPollEvents();
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}