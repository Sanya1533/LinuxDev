#define _POSIX_C_SOURCE 200809L

#include "config.h"

#include <ctype.h>
#include <errno.h>
#include <rhash.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>

#ifdef USE_READLINE
#include <readline/history.h>
#include <readline/readline.h>
#endif

static unsigned get_hash_id(const char *name)
{
    if (strcasecmp(name, "MD5") == 0) {
        return RHASH_MD5;
    }
    if (strcasecmp(name, "SHA1") == 0) {
        return RHASH_SHA1;
    }
    if (strcasecmp(name, "TTH") == 0) {
        return RHASH_TTH;
    }

    return 0;
}

static void run_command(char *line)
{
    unsigned char digest[64];
    char output[130];
    char *algorithm;
    char *argument;
    unsigned hash_id;
    int result;
    int flags;

    algorithm = strtok(line, " \t\r\n");
    argument = strtok(NULL, " \t\r\n");

    if (algorithm == NULL) {
        return;
    }
    if (argument == NULL) {
        fprintf(stderr, "Missing argument for %s\n", algorithm);
        return;
    }

    hash_id = get_hash_id(algorithm);
    if (hash_id == 0) {
        fprintf(stderr, "Unknown hash algorithm: %s\n", algorithm);
        return;
    }

    if (argument[0] == '"') {
        result = rhash_msg(hash_id, argument + 1, strlen(argument + 1), digest);
    } else {
        result = rhash_file(hash_id, argument, digest);
    }

    if (result < 0) {
        fprintf(stderr, "Cannot hash %s: %s\n", argument, strerror(errno));
        return;
    }

    flags = isupper((unsigned char)algorithm[0])
                ? RHPR_HEX | RHPR_UPPERCASE
                : RHPR_BASE64;
    rhash_print_bytes(output, digest, rhash_get_digest_size(hash_id), flags);
    printf("%s\n", output);
}

static int run_getline(void)
{
    char *line = NULL;
    size_t size = 0;

    while (1) {
        if (isatty(STDIN_FILENO)) {
            printf("rhasher> ");
            fflush(stdout);
        }
        if (getline(&line, &size, stdin) == -1) {
            break;
        }
        run_command(line);
    }

    if (ferror(stdin)) {
        perror("Cannot read command");
        free(line);
        return EXIT_FAILURE;
    }
    free(line);

    return EXIT_SUCCESS;
}

#ifdef USE_READLINE
static int run_readline(void)
{
    char *line;

    while ((line = readline("rhasher> ")) != NULL) {
        if (line[0] != '\0') {
            add_history(line);
        }
        run_command(line);
        free(line);
    }

    return EXIT_SUCCESS;
}
#endif

int main(void)
{
    rhash_library_init();

#ifdef USE_READLINE
    if (isatty(STDIN_FILENO)) {
        return run_readline();
    }
#endif

    return run_getline();
}
