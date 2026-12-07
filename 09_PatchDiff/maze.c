#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int row;
    int col;
} Cell;

static void open_wall(char *maze, int width, Cell first, Cell second,
                      char path)
{
    int row = first.row + second.row + 1;
    int col = first.col + second.col + 1;

    maze[row * width + col] = path;
}

static void generate_maze(int size, char path, char wall)
{
    static const int row_step[] = {-1, 1, 0, 0};
    static const int col_step[] = {0, 0, -1, 1};
    int width = size * 2 + 1;
    int room_count = size * size;
    int wall_count = 2 * size * (size - 1);
    int extra_passages = wall_count / 10;
    char *maze = malloc((size_t)width * width);
    unsigned char *visited = calloc((size_t)room_count, 1);
    Cell *stack = malloc((size_t)room_count * sizeof(*stack));
    int top = 0;
    int row;
    int col;

    if (maze == NULL || visited == NULL || stack == NULL) {
        free(stack);
        free(visited);
        free(maze);
        return;
    }

    memset(maze, wall, (size_t)width * width);
    for (row = 0; row < size; row++) {
        for (col = 0; col < size; col++) {
            maze[(row * 2 + 1) * width + col * 2 + 1] = path;
        }
    }

    stack[top++] = (Cell){rand() % size, rand() % size};
    visited[stack[0].row * size + stack[0].col] = 1;

    while (top > 0) {
        Cell current = stack[top - 1];
        Cell next[4];
        int next_count = 0;
        int direction;

        for (direction = 0; direction < 4; direction++) {
            int next_row = current.row + row_step[direction];
            int next_col = current.col + col_step[direction];

            if (next_row >= 0 && next_row < size &&
                next_col >= 0 && next_col < size &&
                !visited[next_row * size + next_col]) {
                next[next_count++] = (Cell){next_row, next_col};
            }
        }

        if (next_count == 0) {
            top--;
        } else {
            Cell chosen = next[rand() % next_count];

            open_wall(maze, width, current, chosen, path);
            visited[chosen.row * size + chosen.col] = 1;
            stack[top++] = chosen;
        }
    }

    while (extra_passages > 0) {
        Cell first = {rand() % size, rand() % size};
        Cell second = first;
        int position;

        if (rand() % 2 == 0) {
            if (second.col + 1 >= size) {
                continue;
            }
            second.col++;
        } else {
            if (second.row + 1 >= size) {
                continue;
            }
            second.row++;
        }

        position = (first.row + second.row + 1) * width +
                   first.col + second.col + 1;
        if (maze[position] == wall) {
            maze[position] = path;
            extra_passages--;
        }
    }

    for (row = 0; row < width; row++) {
        fwrite(maze + row * width, 1, (size_t)width, stdout);
        putchar('\n');
    }

    free(stack);
    free(visited);
    free(maze);
}

int main(void)
{
    srand((unsigned)time(NULL));
    generate_maze(6, '.', '#');

    return 0;
}
