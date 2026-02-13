/* TODO: Provide implementations of your tokenize function here */
#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "../vector/vect.h"
#include "tokens.h"

/* Checks for whitespace that separate tokens except in quotes */
static int whitespace(char c) {
    return c == ' ' || c == '\n' || c == '\t';
}

/* Checks for special character tokens */
static int character(char c) {
    return c == '(' || c == ')' || c == '<' || c == '>' ||
         c == ';' || c == '|';
}

/* Copy next token substring into buf and terminate it
 Returns number of characters copied */
static int read(const char *input, char *buf) {
    int i = 0;
    while (input[i] != '\0' && !whitespace(input[i]) &&
        !character(input[i]) && input[i] != '"') {
            buf[i] = input[i];
            ++i;
    }
    buf[i] = '\0';
    return i;
}

/* Read characters inside quotes into buf 
 Returns number of characters from input with quotes */
static int read_quote(const char *input, char *buf) {
    int i = 1;
    int out = 0;
    
    while (input[i] != '\0' && input[i] != '"') {
        buf[out] = input[i];
        ++out;
        ++i;
    }
    buf[out] = '\0';
    if (input[i] == '"') {
        i += 1;
    }
    return i;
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
        int used = read_quote(&input[i], buf);
        vect_add(tokens, buf);
        i += used;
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
        int used = read(&input[i], buf);
        if (used > 0) {
            vect_add(tokens, buf);
            i += used;
            continue;
        }
        ++i;
    }
    return tokens;
}

#include "../vector/vect.c"