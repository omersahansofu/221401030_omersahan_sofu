#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 9 
#define SRN 3 

int board[N][N];

void print_board(int arr[N][N]) {
    for (int r = 0; r < N; r++) {
        for (int d = 0; d < N; d++) {
            printf("%d ", arr[r][d]);
            if ((d + 1) % SRN == 0 && d != N - 1) {
                printf("| ");
            }
        }
        printf("\n");
        if ((r + 1) % SRN == 0 && r != N - 1) {
            printf("---------------------\n");
        }
    }
}

int is_safe(int row, int col, int num) {
    for (int d = 0; d < N; d++) {
        if (board[row][d] == num) {
            return 0;
        }
    }

    for (int r = 0; r < N; r++) {
        if (board[r][col] == num) {
            return 0;
        }
    }

    int box_row_start = row - row % SRN;
    int box_col_start = col - col % SRN;
    for (int r = 0; r < SRN; r++) {
        for (int d = 0; d < SRN; d++) {
            if (board[r + box_row_start][d + box_col_start] == num) {
                return 0;
            }
        }
    }

    return 1;
}

int is_safe_solver(int arr[N][N], int row, int col, int num) {
    for (int d = 0; d < N; d++) {
        if (arr[row][d] == num) {
            return 0;
        }
    }

    for (int r = 0; r < N; r++) {
        if (arr[r][col] == num) {
            return 0;
        }
    }

    int box_row_start = row - row % SRN;
    int box_col_start = col - col % SRN;
    for (int r = 0; r < SRN; r++) {
        for (int d = 0; d < SRN; d++) {
            if (arr[r + box_row_start][d + box_col_start] == num) {
                return 0;
            }
        }
    }
    return 1;
}

int count_solutions(int arr[N][N]) {
    int row, col;
    int solutions = 0;

    int empty_found = 0;
    for (row = 0; row < N; row++) {
        for (col = 0; col < N; col++) {
            if (arr[row][col] == 0) {
                empty_found = 1;
                break;
            }
        }
        if (empty_found) {
            break;
        }
    }

    if (!empty_found) {
        return 1; 
    }

    for (int num = 1; num <= N; num++) {
        if (is_safe_solver(arr, row, col, num)) {
            arr[row][col] = num;
            solutions += count_solutions(arr);
            arr[row][col] = 0; 

            if (solutions >= 2) { 
                return solutions;
            }
        }
    }
    return solutions;
}

int fill_board() {
    int row, col;

    int empty_found = 0;
    for (row = 0; row < N; row++) {
        for (col = 0; col < N; col++) {
            if (board[row][col] == 0) {
                empty_found = 1;
                break;
            }
        }
        if (empty_found) {
            break;
        }
    }

    if (!empty_found) {
        return 1; 
    }

    int numbers[N];
    for (int i = 0; i < N; i++) {
        numbers[i] = i + 1;
    }

    for (int i = N - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = numbers[i];
        numbers[i] = numbers[j];
        numbers[j] = temp;
    }

    for (int i = 0; i < N; i++) {
        int num = numbers[i];
        if (is_safe(row, col, num)) {
            board[row][col] = num;
            if (fill_board()) { 
                return 1;
            }
            board[row][col] = 0; 
        }
    }

    return 0; 
}

void remove_cells(int puzzle[N][N], int num_cells_to_remove) {
    int count = num_cells_to_remove;
    while (count > 0) {
        int cell_row = rand() % N;
        int cell_col = rand() % N;

        if (puzzle[cell_row][cell_col] != 0) {
            int backup_val = puzzle[cell_row][cell_col];
            puzzle[cell_row][cell_col] = 0; 

            int temp_board[N][N];
            for (int i = 0; i < N; i++) {
                for (int j = 0; j < N; j++) {
                    temp_board[i][j] = puzzle[i][j];
                }
            }
            
            if (count_solutions(temp_board) != 1) {
                puzzle[cell_row][cell_col] = backup_val; 
            } else {
                count--;
            }
        }
    }
}

int main() {
    srand(time(NULL)); 

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            board[i][j] = 0;
        }
    }

    if (fill_board()) {
        int solved_board[N][N];
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                solved_board[i][j] = board[i][j];
            }
        }

        int puzzle_board[N][N];
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                puzzle_board[i][j] = board[i][j];
            }
        }
        
        remove_cells(puzzle_board, 40);

        printf("Rastgele Tek Cozumlu Sudoku\n\n");
        print_board(puzzle_board);
        printf("\n\nCozum:\n");
        print_board(solved_board);

    } else {
        printf("Failed to generate a full Sudoku board.\n");
    }

    return 0;
}
