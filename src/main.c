#include <stdio.h>
#include <mach-o/dyld.h>

int main() {
    char path[1024];
    uint32_t size = sizeof(path);

    if (_NSGetExecutablePath(path, &size) == 0) {
        printf("exe path : %s\n", path);
    } else {
        fprintf(stderr, "cannot find exe path\n");
        return 1;
    }

    return 0;
}
