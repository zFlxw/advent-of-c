#include "aoc.h"

typedef struct pair {
    int key;
    int amount;
} Pair;

int findIndex(Pair *map, int size, int id) {
    for (int i = 0; i < size; i++) {
        if (map[i].key == 0) {
            break;
        }

        if (map[i].key == id) {
            return i;
        }
    }

    return -1;
}

int cmpMost(const void *a, const void *b) {
    const Pair *firstPair = a;
    const Pair *secondPair = b;

    if (firstPair->amount < secondPair->amount)
        return 1;
    if (firstPair->amount > secondPair->amount)
        return -1;

    return 0;
}

int cmpLeast(const void *a, const void *b) {
    const Pair *firstPair = a;
    const Pair *secondPair = b;

    if (firstPair->amount < secondPair->amount)
        return -1;
    if (firstPair->amount > secondPair->amount)
        return 1;

    return 0;
}

int main(int argc, char **argv) {
    const char *path = argc > 1 ? argv[1] : "input.txt";

    size_t n;
    char **lines = read_lines(path, &n);

    int idCountsSize = 0;
    Pair *idCounts = malloc(sizeof(Pair) * n);
    if (idCounts == NULL) {
        perror("Malloc failed");
        exit(1);
    }

    long part1 = 1, part2 = 1;
    for (size_t i = 0; i < n; i++) {
        int line = atoi(lines[i]);
        if (idCountsSize == 0) {
            Pair entry = {line, 1};
            idCounts[0] = entry;
            idCountsSize++;

            continue;
        }

        int index = findIndex(idCounts, idCountsSize, line);
        if (index == -1) {
            Pair entry = {line, 1};
            idCounts[idCountsSize - 1] = entry;
            idCountsSize++;

            continue;
        }

        idCounts[index].amount++;
    }

    qsort(idCounts, idCountsSize, sizeof(*idCounts), cmpMost);

    int cnt = 0;
    for (int i = 0; cnt < 3; i++) {
        Pair elem = idCounts[i];
        if (elem.key == 0) {
            continue;
        }

        printf("%d. value: %d -> %d\n", i, elem.key, elem.amount);
        part1 *= elem.key;
        cnt++;
    }

    qsort(idCounts, idCountsSize, sizeof(*idCounts), cmpLeast);

    cnt = 0;
    for (int i = 0; cnt < 3; i++) {
        Pair elem = idCounts[i];
        if (elem.key == 0) {
            continue;
        }

        printf("%d. value: %d -> %d\n", i, elem.key, elem.amount);
        part2 *= elem.key;
        cnt++;
    }

    printf("Part 1: %ld\n", part1);
    printf("Part 2: %ld\n", part2);

    free(idCounts);
    free_lines(lines);
    return 0;
}
