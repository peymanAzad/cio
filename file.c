#include "file.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

_FILE _fpool[MAX_FILES] = {
    {STDIN_FILENO, _READ, 0, NULL, NULL, NULL},
    {STDOUT_FILENO, _WRITE, 0, NULL, NULL, NULL},
    {STDERR_FILENO, _WRITE | _UNBUF, 0, NULL, NULL, NULL}};

static int _cleanup_registered = 0;

static void _cleanup_files(void) {
    for (_FILE *fp = _fpool; fp < _fpool + MAX_FILES; ++fp) {
        if (fp->flags & (_READ | _WRITE)) {
            _fclose(fp);
        }
    }
}

_FILE *_fopen(char *name, char *mode) {
    if (!_cleanup_registered) {
        atexit(_cleanup_files);
        _cleanup_registered = 1;
    }

    _FILE *fp;
    if (*mode != 'r' && *mode != 'w' && *mode != 'a') {
        return NULL;
    }
    for (fp = _fpool; fp < _fpool + MAX_FILES; ++fp) {
        if ((fp->flags & (_READ | _WRITE)) == 0)
            break;
    }
    if (fp >= _fpool + MAX_FILES) {
        return NULL;
    }

    int fd;
    if (*mode == 'r')
        fd = open(name, O_RDONLY, 0);
    else if (*mode == 'w')
        fd = creat(name, PERM);
    else if (*mode == 'a') {
        if ((fd = open(name, O_WRONLY, 0)) == -1)
            fd = creat(name, PERM);
        lseek(fd, 0L, 2);
    }
    if (fd == -1)
        return NULL;

    fp->fd = fd;
    fp->name = name;
    fp->buff = NULL;
    fp->cursor = NULL;
    fp->count = 0;
    fp->flags = (*mode == 'r') ? _READ : _WRITE;
    return fp;
}

int _fillbuff(_FILE *fp) {
    if ((fp->flags & (_READ | _EOF | _ERR)) != _READ) {
        return EOF;
    }
    int buffsize = (fp->flags & _UNBUF) ? 1 : BUFFSIZE;
    if (fp->buff == NULL) {
        if ((fp->buff = (char *)malloc(buffsize)) == NULL) {
            return EOF;
        }
    }
    fp->cursor = fp->buff;
    fp->count = read(fp->fd, fp->cursor, buffsize);

    if (fp->count <= 0) {
        if (fp->count == 0)
            fp->flags |= _EOF;
        else
            fp->flags |= _ERR;
        return EOF;
    }

    fp->count--;
    return *fp->cursor++;
}

int _flushbuff(_FILE *fp, int c) {
    if ((fp->flags & (_WRITE | _ERR)) != _WRITE) {
        return EOF;
    }

    int buffsize = (fp->flags & _UNBUF) ? 1 : BUFFSIZE;

    if (fp->buff == NULL) {
        if ((fp->buff = (char *)malloc(buffsize)) == NULL) {
            return EOF;
        }
        fp->cursor = fp->buff;
        fp->count = 0;
    }

    int nbytes = fp->cursor - fp->buff;
    if (nbytes > 0) {
        if (write(fp->fd, fp->buff, nbytes) != nbytes) {
            fp->flags |= _ERR;
            return EOF;
        }
    }

    fp->cursor = fp->buff;
    fp->count = buffsize;

    if (c == EOF) {
        return EOF;
    }

    *fp->cursor++ = (char)c;
    fp->count--;
    return (unsigned char)c;
}

void _fclose(_FILE *fp) {
    if (fp->buff != NULL) {
        _flushbuff(fp, EOF);
        free(fp->buff);
    }
    close(fp->fd);
    fp->flags = 0;
    fp->cursor = NULL;
    fp->count = 0;
}
