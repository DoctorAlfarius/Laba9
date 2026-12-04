#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <time.h>

#define N 15
#define M 15

#define UP 1
#define DOWN 2
#define LEFT 3
#define RIGHT 4

void makeMatrix(int *a) {
    for (int y = 0; y < N; y++) {
        for (int x = 0; x < M; x++) {
            if (y == 0 || x == 0 || y == N - 1 || x == M - 1)
                a[y * M + x] = 1;
            else
                a[y * M + x] = 0;
        }
    }
}

void spawnSnake(int *a, int *snake, int length) {
    for (int i = 0; i < length; i++) {
        snake[i] = 5 * M + 3 + i;

        if (i == length - 1)
            a[snake[i]] = 3;
        else
            a[snake[i]] = 4;
    }
}

int movingSnake(int **snake, int *length, int *length2, int *a, int direction, int foodX, int foodY) {
    int head = (*snake)[*length - 1];
    int x = head % M;
    int y = head / M;

    if (direction == UP) y--;
    if (direction == DOWN) y++;
    if (direction == LEFT) x--;
    if (direction == RIGHT) x++;

    // Столкновение со стеной
    if (x <= 0 || x >= M - 1 || y <= 0 || y >= N - 1)
        return 1;
    int newHead = y * M + x;

    // Столкновение с телом.
    for (int i = 1; i < *length; i++) {
        if ((*snake)[i] == newHead)
            return 1;
    }

    // Столкновение с едой
    int eda = (x == foodX && y == foodY);
    if (eda)  {
        if (*length == *length2) {
        int newLength = *length2 + 1;

        int *temp = realloc(*snake, newLength * sizeof(**snake));

        if (temp == NULL) {
            return -1;
        }

        *snake = temp;
        *length2 = newLength;
        }
        
    } 
    a[head] = 4;
    if (eda) {
        (*snake)[*length] = newHead;
        (*length)++;
    } else { // Просто движение
        a[(*snake)[0]] = 0;
        for (int i = 0; i < *length - 1; i++) {
            (*snake)[i] = (*snake)[i + 1];
        }
        (*snake)[*length - 1] = newHead;
    }
    a[newHead] = 3;
    return eda ? 2 : 0;
}

char whatIsThis(int value, int x, int y) {
    int l = 1;
    switch (value) {
        case 0: return ' ';
        case 1: 
         if ((x == 0) && (y==0) || (x == M-l) && (y==0) || (x == 0) && (y==N-l) || (x == M-l) && (y==N-l)) {
                return '*';
            } else if (x == 0 || x == M-l) {
                return '|';
            } else {
                return '-';
            }
        case 2: return '*';
        case 3: return '#';
        case 4: return 'o';
    }

    return '?';
}

void updateDisplay(int *a) {
    for (int y = 0; y < N; y++) {
        for (int x = 0; x < M; x++) {
            printw("%c ", whatIsThis(a[y * M + x], x, y));
        }
        printw("\n");
    }
}
int spawnFood(int *snake, int length, int *a, int *foodX, int *foodY) {
    int x = (rand() % (M-2))+1;
    int y = (rand() % (N-2))+1;
    for (int i = 0; i < length; i++) {
        if ((y*N + x) == snake[i]) {
            spawnFood(snake, length, a, foodX, foodY);
            return 0, 0;
        }
    }
    a[y*N+x] = 2;
    *foodX = x;
    *foodY = y;
}

int main(void) {

    srand((unsigned)time(NULL));

    int *pole = malloc(N * M * sizeof(*pole));

    int score = 1;
    int length = 3;
    int foodX = 0;
    int foodY = 0;
    int speed = 200;
    int lenght2 = length;
    int *snake = malloc(lenght2 * sizeof(*snake));

    if (pole == NULL || snake == NULL) {
        free(pole);
        free(snake);
        printf("Ошибка выделения памяти\n");
        return 1;
    }

    makeMatrix(pole);
    spawnSnake(pole, snake, length);
    spawnFood(snake, length, pole, &foodX, &foodY);

    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);

    int direction = RIGHT;
    int gameOver = 0;

    while (1) {
        int key = getch();

        if (key == 'q')
            break;

        // Нельзя развернуться прямо в противоположную сторону
        switch (key) {
            case KEY_UP:
                if (direction != DOWN) direction = UP;
                break;
            case KEY_DOWN:
                if (direction != UP) direction = DOWN;
                break;
            case KEY_LEFT:
                if (direction != RIGHT) direction = LEFT;
                break;
            case KEY_RIGHT:
                if (direction != LEFT) direction = RIGHT;
                break;
        }
        int kakTam = movingSnake(&snake, &length, &lenght2, pole, direction, foodX, foodY);
        if (kakTam == 1 || kakTam == -1) {
            gameOver = 1;
            break;
        } else if (kakTam == 2) {
            score++;
            spawnFood(snake, length, pole, &foodX, &foodY);
            speed -= 5;
        }

        clear();
        updateDisplay(pole);
        printw("\nScore: %d\n", score);
        refresh();

        napms(speed);
    }

    endwin();

    free(pole);
    free(snake);

    if (gameOver)
        printf("Ты столкнулся с собой/стеной!\n");

    return 0;
}