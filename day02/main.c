#include "aoc.h"

const char order[] = {'r', 'o', 'y', 'g', 'b', 'v'};

int distance(char from, char to) {
    int n = sizeof(order) / sizeof(char);
    if (from == to) {
        return n;
    }

    int fromIdx = -1, toIdx = -1;
    for (int i = 0; i < n; i++) {
        if (fromIdx != -1 && toIdx != -1)
            continue;
        if (order[i] == from) {
            fromIdx = i;
            continue;
        }
        if (order[i] == to) {
            toIdx = i;
            continue;
        }
    }

    if (fromIdx - toIdx > 0) {
        int res = n - (fromIdx - toIdx);
        return res;
    }

    return toIdx - fromIdx;
}

int main(int argc, char **argv) {
    const char *path = argc > 1 ? argv[1] : "input.txt";

    size_t n;
    char *line = read_file(path, &n);

    long part1 = 0, part2 = 0;

    int i = 0;
    char lastChar = 'r';
    while (line[i] != '\n') {
        char curChar = line[i];
        int dist = distance(lastChar, curChar);
        part1 += dist;
        lastChar = curChar;
        i++;
    }

    printf("Part 1: %ld\n", part1);
    printf("Part 2: %ld\n", part2);

    free(line);
    return 0;
}
