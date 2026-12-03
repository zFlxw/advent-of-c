#include "aoc.h"

int main(int argc, char **argv) {
    const char *path = argc > 1 ? argv[1] : "input.txt";

    size_t n;
    char **lines = read_lines(path, &n);

    long part1 = 0, part2 = 0;
    for (size_t i = 0; i < n; i++) {
        // Solution here
    }

    printf("Part 1: %ld\n", part1);
    printf("Part 2: %ld\n", part2);

    free_lines(lines);
    return 0;
}
