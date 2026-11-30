#include <locale.h>
#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    FILE *file;
    WINDOW *frame;
    WINDOW *win;
    char line[BUFSIZ];
    int col;
    int key;
    int row;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s FILE\n", argv[0]);
        return EXIT_FAILURE;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        perror(argv[1]);
        return EXIT_FAILURE;
    }

    setlocale(LC_ALL, "");
    initscr();
    noecho();
    cbreak();

    frame = newwin(LINES, COLS, 0, 0);
    box(frame, 0, 0);
    mvwaddstr(frame, 0, 2, argv[1]);
    wrefresh(frame);

    win = newwin(LINES - 2, COLS - 2, 1, 1);
    scrollok(win, TRUE);

    for (row = 0; row < LINES - 2 && fgets(line, sizeof(line), file) != NULL; row++) {
        for (col = 0; line[col] != '\0'; col++) {
            if (line[col] == '\r' || line[col] == '\n') {
                line[col] = '\0';
                break;
            }
        }
        if (row != 0) {
            wprintw(win, "\n");
        }
        wprintw(win, "%.*s", COLS - 3, line);
    }

    while ((key = wgetch(win)) != 27) {
        if (key == ' ' && fgets(line, sizeof(line), file) != NULL) {
            for (col = 0; line[col] != '\0'; col++) {
                if (line[col] == '\r' || line[col] == '\n') {
                    line[col] = '\0';
                    break;
                }
            }
            wprintw(win, "\n%.*s", COLS - 3, line);
        }
    }

    delwin(win);
    delwin(frame);
    endwin();
    fclose(file);

    return EXIT_SUCCESS;
}
