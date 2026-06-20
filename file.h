#ifndef FILE_H
#define FILE_H

#define BUFFSIZE 1024
#define MAX_FILES 20
#define EOF -1
#define PERM 0666
#define _feof(p) (((p)->flags & _EOF) != 0)
#define _ferr(p) (((p)->flags & _ERR) != 0)
#define _fileno(p) ((p)->fd)
#define _getc(p) (--(p)->count >= 0 ? *(p)->cursor++ : _fillbuff(p))
#define _putc(x, p)                                                            \
    (--(p)->count >= 0 ? *(p)->cursor++ = (x) : _flushbuff(p, x))
#define _stdin (&_fpool[0])
#define _stdout (&_fpool[1])
#define _stderr (&_fpool[2])
#define _getchar() _getc(_stdin)
#define _putchar(x) _putc((x), _stdout)

typedef enum _flags {
    _READ = 01,
    _WRITE = 02,
    _UNBUF = 04,
    _EOF = 010,
    _ERR = 020
} FFLAG;

typedef struct {
    int fd;
    int flags;
    int count;
    char *name;
    char *cursor;
    char *buff;
} _FILE;

extern _FILE _fpool[MAX_FILES];

int _fillbuff(_FILE *);
int _flushbuff(_FILE *, int);

_FILE *_fopen(char *, char *);
void _fclose(_FILE *fp);

#endif
