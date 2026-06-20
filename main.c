#include "file.h"
#include <stdio.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    _FILE *fp = _fopen("test.txt", "r");
    char c;
    while ((c = _getc(fp)) != EOF) {
        _putchar(c);
    }
    return 0;
}
