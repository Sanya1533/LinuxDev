/**
 * @file
 * Number guessing game with Arabic and Roman numerals.
 */

#include "config.h"

#include <libintl.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/** Translate a message using the current locale. */
#define _(message) gettext(message)

/** A value and its Roman representation. */
struct RomanToken {
    int value;          /**< Arabic value. */
    const char *text;   /**< Roman representation. */
};

/** Roman tokens used for numbers from 1 through 100. */
static const struct RomanToken roman_tokens[] = {
    {100, "C"}, {90, "XC"}, {50, "L"}, {40, "XL"}, {10, "X"},
    {9, "IX"}, {5, "V"}, {4, "IV"}, {1, "I"}
};

/**
 * Convert a number from 1 through 100 to Roman notation.
 *
 * @param number Number to convert.
 * @param result Destination character array.
 * @param size Size of the destination array.
 */
void int_to_roman(int number, char *result, size_t size)
{
    size_t index;
    size_t used = 0;

    if (size == 0) {
        return;
    }

    result[0] = '\0';
    for (index = 0; index < sizeof(roman_tokens) / sizeof(roman_tokens[0]);
         index++) {
        size_t length = strlen(roman_tokens[index].text);

        while (number >= roman_tokens[index].value &&
               used + length + 1 <= size) {
            memcpy(result + used, roman_tokens[index].text, length);
            used += length;
            result[used] = '\0';
            number -= roman_tokens[index].value;
        }
    }
}

/** Return the numeric value of one Roman digit. */
static int roman_digit(char digit)
{
    switch (digit) {
    case 'I':
        return 1;
    case 'V':
        return 5;
    case 'X':
        return 10;
    case 'L':
        return 50;
    case 'C':
        return 100;
    default:
        return 0;
    }
}

/**
 * Convert a Roman number to an integer.
 *
 * @param roman NUL-terminated sequence of Roman digits from I through C.
 * @return Converted value, or zero for an unknown digit or a value outside
 * the range from 1 through 100.
 */
int roman_to_int(const char *roman)
{
    int result = 0;
    size_t index;

    for (index = 0; roman[index] != '\0'; index++) {
        int current = roman_digit(roman[index]);
        int next = roman_digit(roman[index + 1]);

        if (current == 0) {
            return 0;
        }
        result += current < next ? -current : current;
    }

    return result >= 1 && result <= 100 ? result : 0;
}

/** Store an Arabic or Roman representation in a character array. */
static void format_number(int number, int roman, char *result, size_t size)
{
    if (roman) {
        int_to_roman(number, result, size);
    } else {
        snprintf(result, size, "%d", number);
    }
}

/** Print localized command-line help. */
static void print_help(FILE *stream)
{
    fputs(_("Usage: guess [OPTION]\n"
            "Guess a number from 1 to 100.\n\n"
            "  -r         use Roman numerals\n"
            "  --help     display this help and exit\n"
            "  --version  output version information and exit\n"), stream);
}

/** Print the English help in Markdown form for the Doxygen main page. */
static void print_help_markdown(void)
{
    puts("# Number guessing game\n");
    puts("```text");
    print_help(stdout);
    puts("```");
}

/** Program entry point. */
int main(int argc, char *argv[])
{
    char answer[16];
    char lower[16];
    char upper[16];
    char middle_text[16];
    int low = 1;
    int high = 100;
    int roman = 0;
    int index;

    setlocale(LC_ALL, "");
    bindtextdomain(PACKAGE, LOCALEDIR);
    textdomain(PACKAGE);

    for (index = 1; index < argc; index++) {
        if (strcmp(argv[index], "-r") == 0) {
            roman = 1;
        } else if (strcmp(argv[index], "--help") == 0) {
            print_help(stdout);
            return EXIT_SUCCESS;
        } else if (strcmp(argv[index], "--version") == 0) {
            printf("guess %s\n", PACKAGE_VERSION);
            return EXIT_SUCCESS;
        } else if (strcmp(argv[index], "--help-md") == 0) {
            print_help_markdown();
            return EXIT_SUCCESS;
        } else {
            fprintf(stderr, _("Unknown option: %s\n"), argv[index]);
            print_help(stderr);
            return EXIT_FAILURE;
        }
    }

    format_number(low, roman, lower, sizeof(lower));
    format_number(high, roman, upper, sizeof(upper));
    printf(_("Think of a number from %s to %s.\n"), lower, upper);

    while (low < high) {
        int middle = (low + high) / 2;

        format_number(middle, roman, middle_text, sizeof(middle_text));
        while (1) {
            printf(_("Is your number greater than %s? (Yes/No) "),
                   middle_text);
            fflush(stdout);

            if (fgets(answer, sizeof(answer), stdin) == NULL) {
                fputs(_("Input error.\n"), stderr);
                return EXIT_FAILURE;
            }

            answer[strcspn(answer, "\r\n")] = '\0';
            if (strcmp(answer, _("Yes")) == 0) {
                low = middle + 1;
                break;
            }
            if (strcmp(answer, _("No")) == 0) {
                high = middle;
                break;
            }

            fputs(_("Please answer Yes or No.\n"), stderr);
        }
    }

    format_number(low, roman, middle_text, sizeof(middle_text));
    printf(_("Your number is %s!\n"), middle_text);

    return EXIT_SUCCESS;
}
