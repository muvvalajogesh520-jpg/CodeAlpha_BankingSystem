#ifndef CODEALPHA_INPUT_H
#define CODEALPHA_INPUT_H

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static inline bool readLine(const char *prompt, char *buffer, size_t size)
{
    size_t length;

    if (size < 2) {
        return false;
    }

    printf("%s", prompt);
    fflush(stdout);

    if (fgets(buffer, (int)size, stdin) == NULL) {
        return false;
    }

    length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[--length] = '\0';
    } else if (!feof(stdin)) {
        int character;

        while ((character = getchar()) != '\n' && character != EOF) {
        }
        buffer[0] = '\0';
        puts("That input is too long. Please try again.");
        return true;
    }

    if (length > 0 && buffer[length - 1] == '\r') {
        buffer[length - 1] = '\0';
    }

    return true;
}

static inline bool readInteger(const char *prompt, int *value)
{
    char line[128];

    while (readLine(prompt, line, sizeof(line))) {
        char *end;
        long parsed;

        errno = 0;
        parsed = strtol(line, &end, 10);
        while (isspace((unsigned char)*end)) {
            end++;
        }

        if (line != end && *end == '\0' && errno != ERANGE &&
            parsed >= INT_MIN && parsed <= INT_MAX) {
            *value = (int)parsed;
            return true;
        }

        puts("Please enter a whole number.");
    }

    return false;
}

static inline bool readFiniteDouble(const char *prompt, double *value)
{
    char line[128];

    while (readLine(prompt, line, sizeof(line))) {
        char *end;
        double parsed;

        errno = 0;
        parsed = strtod(line, &end);
        while (isspace((unsigned char)*end)) {
            end++;
        }

        if (line != end && *end == '\0' && errno != ERANGE &&
            isfinite(parsed)) {
            *value = parsed;
            return true;
        }

        puts("Please enter a valid number.");
    }

    return false;
}

static inline bool readNonEmptyText(const char *prompt, char *value,
                                    size_t size)
{
    while (readLine(prompt, value, size)) {
        size_t length = strlen(value);
        size_t first = 0;

        while (first < length && isspace((unsigned char)value[first])) {
            first++;
        }
        if (first > 0) {
            memmove(value, value + first, length - first + 1);
            length -= first;
        }
        while (length > 0 && isspace((unsigned char)value[length - 1])) {
            value[--length] = '\0';
        }

        if (length > 0) {
            return true;
        }

        puts("This field cannot be empty.");
    }

    return false;
}

#endif
