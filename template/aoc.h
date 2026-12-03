#ifndef AOC_H
#define AOC_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Reads the whole file into a single string.
static char *read_file(const char *path, size_t *len) {
    FILE *f = fopen(path, "rb");
    if (!f) {
        perror(path);
        exit(1);
    }

    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);

    char *buf = malloc(size + 1);
    if (!buf || fread(buf, 1, size, f) != (size_t)size) {
        fprintf(stderr, "failed to read %s\n", path);
        exit(1);
    }

    buf[size] = '\0';
    fclose(f);

    if (len) {
        *len = size;
    }

    return buf;
}

// Reads the file ans splits each line into a separate string.
static char **read_lines(const char *path, size_t *count) {
    size_t len;
    char *buf = read_file(path, &len);
    size_t n = 0;
    for (size_t i = 0; i < len; i++) {
        if (buf[i] == '\n') {
            n++;
        }
    }

    if (len > 0 && buf[len - 1] != '\n') {
        n++;
    }

    char **lines = malloc((n + 1) * sizeof(char *));
    char *p = buf;
    for (size_t i = 0; i < n; i++) {
        lines[i] = p;
        char *nl = strchr(p, '\n');
        if (nl) {
            *nl = '\0';
            p = nl + 1;
        }
        size_t l = strlen(lines[i]);
        if (l > 0 && lines[i][l - 1] == '\r')
            lines[i][l - 1] = '\0';
    }

    lines[n] = NULL;

    if (n == 0) {
        free(buf);
    }

    if (count) {
        *count = n;
    }

    return lines;
}

/* All lines share one buffer, which starts at lines[0]. */
static void free_lines(char **lines) {
    if (lines[0]) {
        free(lines[0]);
    }

    free(lines);
}

#endif
