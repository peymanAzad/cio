# C IO

A lightweight reimplementation of a subset of the C standard I/O library for educational purposes.

This project recreates core file and character I/O functionality using only the following UNIX system calls:

* `open()`
* `creat()`
* `read()`
* `write()`
* `lseek()`
* `close()`

The goal is to better understand how buffered I/O libraries such as `stdio` are implemented under the hood.

## Features

* `_fopen()`
* `_fclose()`
* `_putc()`
* `_putchar()`
* `_getc()`
* `_getchar()`

## Educational Objectives

* Understand low-level UNIX file descriptors
* Learn how standard I/O abstractions are built
* Explore buffering and stream management
* Practice systems programming in C
