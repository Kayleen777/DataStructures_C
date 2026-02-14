/* TODO: Provide implementations of your tokenize function here */
#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "../vector/vect.h"
#include "tokens.h"

/* Checks for special character tokens */
static int character(char c) {
    return c == '(' || c == ')' || c == '<' || c == '>' ||
         c == ';' || c == '|';
}

/* Checks for whitespace that separate tokens */
static int whitespace(char c) {
    return c == ' ' || c == '\n' || c == '\t';
}

/* Splits the input string into shell tokens and returns them in vector
 * Whitespace separates tokens, special characters form single tokens,
 * and quoted strings are one token */
vect_t *tokenize(const char *input) {
    assert(input != NULL);
    vect_t *tokens = vect_new();
    assert(tokens != NULL);

    char buf[1024];
    int i = 0;

    while (input[i] != '\0') {
        if (whitespace(input[i])) {
            ++i;
            continue;
    }
        /* Quoted token */
        if (input[i] == '"') {
        int in = i + 1;
        int out = 0;
        
        while (input[in] != '\0' && input[in] != '"') {
            buf[out] = input[in];
            ++out;
            ++in;
        }
        buf[out] = '\0';
        vect_add(tokens, buf);

        if (input[i] == '"') {
            in++;
        }
        i = in;
        continue;
        }

        /* Special one character token */
        if (character(input[i])) {
            buf[0] = input[i];
            buf[1] = '\0';
            vect_add(tokens, buf);
            ++i;
            continue;
        }
        /* Read normal word token */
        int in = i;
        int out = 0;
        while (input[in] != '\0' && !whitespace(input[in]) &&
            !character(input[in]) && input[in] != '"') {
                buf[out] = input[in];
                out++;
                in++;
            }

        buf[out] = '\0';

        if (out > 0) {
            vect_add(tokens, buf);
        }
        i = in;
        continue;
    }
    return tokens;
}

#include "../vector/vect.c"