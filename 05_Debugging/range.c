#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    int start;
    int stop;
    int step;
    int current;

    if (argc < 2 || argc > 4) {
        fprintf(stderr, "Usage: %s STOP | START STOP [STEP]\n", argv[0]);
        return EXIT_FAILURE;
    }

    start = 0;
    stop = atoi(argv[1]);
    step = 1;

    if (argc >= 3) {
        start = atoi(argv[1]);
        stop = atoi(argv[2]);
    }

    if (argc == 4) {
        step = atoi(argv[3]);
    }

    if (step == 0) {
        fprintf(stderr, "Step must not be zero\n");
        return EXIT_FAILURE;
    }

    for (current = start;
         step > 0 ? current < stop : current > stop;
         current += step) {
        printf("%d\n", current);
    }

    return EXIT_SUCCESS;
}
