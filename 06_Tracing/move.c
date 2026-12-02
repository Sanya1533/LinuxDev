#define _POSIX_C_SOURCE 200809L

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

enum {
    ERROR_USAGE = 1,
    ERROR_OPEN_INPUT,
    ERROR_OPEN_OUTPUT,
    ERROR_STAT_INPUT,
    ERROR_STAT_OUTPUT,
    ERROR_SAME_FILE,
    ERROR_TRUNCATE_OUTPUT,
    ERROR_READ_INPUT,
    ERROR_WRITE_OUTPUT,
    ERROR_SYNC_OUTPUT,
    ERROR_CLOSE_INPUT,
    ERROR_CLOSE_OUTPUT,
    ERROR_REMOVE_INPUT,
    ERROR_REMOVE_OUTPUT
};

static int remove_output(const char *path, int error_code)
{
    if (unlink(path) == -1) {
        perror("Cannot remove output file");
        return ERROR_REMOVE_OUTPUT;
    }

    return error_code;
}

static int copy_failed(int input, int output, const char *path, int error_code)
{
    if (close(input) == -1) {
        perror("Cannot close input file during cleanup");
    }
    if (close(output) == -1) {
        perror("Cannot close output file during cleanup");
    }

    return remove_output(path, error_code);
}

int main(int argc, char *argv[])
{
    char buffer[4096];
    struct stat input_stat;
    struct stat output_stat;
    ssize_t count;
    ssize_t written;
    int input;
    int output;
    int output_created = 0;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s infile outfile\n", argv[0]);
        return ERROR_USAGE;
    }

    input = open(argv[1], O_RDONLY);
    if (input == -1) {
        perror("Cannot open input file");
        return ERROR_OPEN_INPUT;
    }

    output = open(argv[2], O_WRONLY | O_CREAT | O_EXCL, 0666);
    if (output == -1 && errno == EEXIST) {
        output = open(argv[2], O_WRONLY);
    } else if (output != -1) {
        output_created = 1;
    }
    if (output == -1) {
        perror("Cannot open output file");
        close(input);
        return ERROR_OPEN_OUTPUT;
    }

    if (fstat(input, &input_stat) == -1) {
        perror("Cannot stat input file");
        close(input);
        close(output);
        if (output_created) {
            return remove_output(argv[2], ERROR_STAT_INPUT);
        }
        return ERROR_STAT_INPUT;
    }

    if (fstat(output, &output_stat) == -1) {
        perror("Cannot stat output file");
        close(input);
        close(output);
        if (output_created) {
            return remove_output(argv[2], ERROR_STAT_OUTPUT);
        }
        return ERROR_STAT_OUTPUT;
    }

    if (input_stat.st_dev == output_stat.st_dev &&
        input_stat.st_ino == output_stat.st_ino) {
        fprintf(stderr, "Input and output are the same file\n");
        close(input);
        close(output);
        return ERROR_SAME_FILE;
    }

    if (ftruncate(output, 0) == -1) {
        perror("Cannot truncate output file");
        return copy_failed(input, output, argv[2], ERROR_TRUNCATE_OUTPUT);
    }

    while ((count = read(input, buffer, sizeof(buffer))) > 0) {
        written = 0;
        while (written < count) {
            ssize_t result = write(output, buffer + written,
                                   (size_t)(count - written));
            if (result == -1) {
                perror("Cannot write output file");
                return copy_failed(input, output, argv[2], ERROR_WRITE_OUTPUT);
            }
            if (result == 0) {
                errno = EIO;
                perror("Cannot write output file");
                return copy_failed(input, output, argv[2], ERROR_WRITE_OUTPUT);
            }
            written += result;
        }
    }

    if (count == -1) {
        perror("Cannot read input file");
        return copy_failed(input, output, argv[2], ERROR_READ_INPUT);
    }

    if (fsync(output) == -1) {
        perror("Cannot sync output file");
        return copy_failed(input, output, argv[2], ERROR_SYNC_OUTPUT);
    }

    if (close(input) == -1) {
        perror("Cannot close input file");
        if (close(output) == -1) {
            perror("Cannot close output file during cleanup");
        }
        return remove_output(argv[2], ERROR_CLOSE_INPUT);
    }

    if (close(output) == -1) {
        perror("Cannot close output file");
        return remove_output(argv[2], ERROR_CLOSE_OUTPUT);
    }

    if (unlink(argv[1]) == -1) {
        perror("Cannot remove input file");
        return remove_output(argv[2], ERROR_REMOVE_INPUT);
    }

    return EXIT_SUCCESS;
}
