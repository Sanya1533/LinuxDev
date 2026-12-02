#include <dlfcn.h>
#include <errno.h>
#include <string.h>

typedef int (*unlink_function)(const char *);

int unlink(const char *path)
{
    static unlink_function real_unlink;

    if (strstr(path, "PROTECT") != NULL) {
        errno = EPERM;
        return -1;
    }

    if (real_unlink == NULL) {
        void *symbol = dlsym(RTLD_NEXT, "unlink");
        memcpy(&real_unlink, &symbol, sizeof(real_unlink));
    }

    if (real_unlink == NULL) {
        errno = ENOSYS;
        return -1;
    }

    return real_unlink(path);
}
