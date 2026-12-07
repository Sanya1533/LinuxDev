#include "config.h"

#include <libintl.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define _(string) gettext(string)

int main(void)
{
    char answer[16];
    int low = 1;
    int high = 100;

    setlocale(LC_ALL, "");
    bindtextdomain(PACKAGE, LOCALEDIR);
    textdomain(PACKAGE);

    puts(_("Think of a number from 1 to 100."));

    while (low < high) {
        int middle = (low + high) / 2;

        while (1) {
            printf(_("Is your number greater than %d? (Yes/No) "), middle);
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

    printf(_("Your number is %d!\n"), low);

    return EXIT_SUCCESS;
}
