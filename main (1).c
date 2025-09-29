// main.c  — A1 kept intact, A2 added
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdint.h>
#include <stdlib.h>   

/* A1 (unchanged) */
void div_convert(uint32_t n, int base, char *out);
void sub_convert(uint32_t n, int base, char *out);
void print_tables(uint32_t n);

/* A2 (added) */
void oct_to_bin(const char *oct, char *out);
void oct_to_hex(const char *oct, char *out);
void hex_to_bin(const char *hex, char *out);
void to_sign_magnitude(int32_t n, char *out);
void to_ones_complement(int32_t n, char *out);
void to_twos_complement(int32_t n, char *out);

static void rstrip(char *s){
    size_t n = strlen(s);
    while (n && (s[n-1] == '\n' || s[n-1] == '\r')) s[--n] = '\0';
}
static char* lskip(char *s){
    while (*s==' ' || *s=='\t') ++s;
    return s;
}

int main(void){
    char line[512];
    char out[256];
    int test_no = 0;

    while (fgets(line, sizeof line, stdin)) {
        rstrip(line);
        char *p = lskip(line);
        if (*p == '\0' || *p == '#') continue;

        char fname[32];
        if (sscanf(p, "%31s", fname) != 1) continue;

        /* =================== A1 code =================== */
        if (strcmp(fname, "div_convert") == 0) {
            uint32_t val; int base; char expected[256];
            if (sscanf(p, "%*s %u %d %255s", &val, &base, expected) == 3) {
                ++test_no;
                div_convert(val, base, out);
                printf("Test %d: div_convert(%u, %d) -> Expected: \"%s\", Got: \"%s\" [%s]\n",
                       test_no, val, base, expected, out,
                       (strcmp(out, expected) == 0 ? "PASS" : "FAIL"));
            }
        } else if (strcmp(fname, "sub_convert") == 0) {
            uint32_t val; int base; char expected[256];
            if (sscanf(p, "%*s %u %d %255s", &val, &base, expected) == 3) {
                ++test_no;
                sub_convert(val, base, out);
                printf("Test %d: sub_convert(%u, %d) -> Expected: \"%s\", Got: \"%s\" [%s]\n",
                       test_no, val, base, expected, out,
                       (strcmp(out, expected) == 0 ? "PASS" : "FAIL"));
            }
        } else if (strcmp(fname, "print_tables") == 0) {
            uint32_t val; char tag[64];
            if (sscanf(p, "%*s %u %63s", &val, tag) == 2) {
                ++test_no;
                printf("Test %d: print_tables(%u) -> [FORMATTED OUTPUT]\n", test_no, val);
                print_tables(val);
            }

        /* =================== A2 code (newly added) =================== */
        } else if (strcmp(fname, "oct_to_bin") == 0) {
            char in[256], expected[256];
            if (sscanf(p, "%*s %255s %255s", in, expected) == 2) {
                ++test_no;
                oct_to_bin(in, out);
                printf("Test %d: oct_to_bin(\"%s\") -> Expected: \"%s\", Got: \"%s\" [%s]\n",
                       test_no, in, expected, out,
                       (strcmp(out, expected) == 0 ? "PASS" : "FAIL"));
            }
        } else if (strcmp(fname, "oct_to_hex") == 0) {
            char in[256], expected[256];
            if (sscanf(p, "%*s %255s %255s", in, expected) == 2) {
                ++test_no;
                oct_to_hex(in, out);
                printf("Test %d: oct_to_hex(\"%s\") -> Expected: \"%s\", Got: \"%s\" [%s]\n",
                       test_no, in, expected, out,
                       (strcmp(out, expected) == 0 ? "PASS" : "FAIL"));
            }
        } else if (strcmp(fname, "hex_to_bin") == 0) {
            char in[256], expected[256];
            if (sscanf(p, "%*s %255s %255s", in, expected) == 2) {
                ++test_no;
                hex_to_bin(in, out);
                printf("Test %d: hex_to_bin(\"%s\") -> Expected: \"%s\", Got: \"%s\" [%s]\n",
                       test_no, in, expected, out,
                       (strcmp(out, expected) == 0 ? "PASS" : "FAIL"));
            }
        } else if (strcmp(fname, "to_sign_magnitude") == 0) {
            int n; char expected[256];
            if (sscanf(p, "%*s %d %255s", &n, expected) == 2) {
                ++test_no;
                to_sign_magnitude((int32_t)n, out);
                printf("Test %d: to_sign_magnitude(%d) -> Expected: \"%s\", Got: \"%s\" [%s]\n",
                       test_no, n, expected, out,
                       (strcmp(out, expected) == 0 ? "PASS" : "FAIL"));
            }
        } else if (strcmp(fname, "to_ones_complement") == 0) {
            int n; char expected[256];
            if (sscanf(p, "%*s %d %255s", &n, expected) == 2) {
                ++test_no;
                to_ones_complement((int32_t)n, out);
                printf("Test %d: to_ones_complement(%d) -> Expected: \"%s\", Got: \"%s\" [%s]\n",
                       test_no, n, expected, out,
                       (strcmp(out, expected) == 0 ? "PASS" : "FAIL"));
            }
        } else if (strcmp(fname, "to_twos_complement") == 0) {
            int n; char expected[256];
            if (sscanf(p, "%*s %d %255s", &n, expected) == 2) {
                ++test_no;
                to_twos_complement((int32_t)n, out);
                printf("Test %d: to_twos_complement(%d) -> Expected: \"%s\", Got: \"%s\" [%s]\n",
                       test_no, n, expected, out,
                       (strcmp(out, expected) == 0 ? "PASS" : "FAIL"));
            }
        }
        
    }
    return 0;
}
