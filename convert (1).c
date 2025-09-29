// convert.c
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <limits.h>

/*  A1 code  */

static char d2c(unsigned d){ return (d < 10) ? ('0' + d) : ('A' + (d - 10)); }

void div_convert(uint32_t n, int base, char *out) {
    if (base < 2)  base = 2;
    if (base > 16) base = 16;

    if (n == 0) { out[0] = '0'; out[1] = '\0'; return; }

    char tmp[65];
    int t = 0;

    while (n > 0 && t < (int)sizeof(tmp) - 1) {
        unsigned r = n % (unsigned)base;
        n /= (unsigned)base;
        tmp[t++] = d2c(r);
    }

    int i = 0;
    while (t > 0) out[i++] = tmp[--t];
    out[i] = '\0';
}

void sub_convert(uint32_t n, int base, char *out) {
    if (base < 2)  base = 2;
    if (base > 16) base = 16;

    if (n == 0) { out[0] = '0'; out[1] = '\0'; return; }

    char tmp[65];
    int t = 0;

    uint32_t power = 1;
    while (power <= n / base) {
        power *= base;
    }

    while (power > 0) {
        int digit = n / power;
        n -= digit * power;
        power /= base;

        tmp[t++] = (digit < 10) ? ('0' + digit) : ('A' + (digit - 10));
    }

    tmp[t] = '\0';
    strcpy(out, tmp);
}

void print_tables(uint32_t n) {
    char bin[33], oct[12], dec[11], hex[9];

    // Original
    div_convert(n, 2,  bin);
    div_convert(n, 8,  oct);
    div_convert(n, 10, dec);
    div_convert(n, 16, hex);
    printf("Original: Binary=%s Octal=%s Decimal=%s Hex=%s\n", bin, oct, dec, hex);

    // 
    uint32_t shifted = n << 3;
    div_convert(shifted, 2,  bin);
    div_convert(shifted, 8,  oct);
    div_convert(shifted, 10, dec);
    div_convert(shifted, 16, hex);
    printf("Left Shift by 3: Binary=%s Octal=%s Decimal=%s Hex=%s\n", bin, oct, dec, hex);

    //
    uint32_t masked = n & 0xFFu;
    div_convert(masked, 2,  bin);
    div_convert(masked, 8,  oct);
    div_convert(masked, 10, dec);
    div_convert(masked, 16, hex);
    printf("AND with 0xFF: Binary=%s Octal=%s Decimal=%s Hex=%s\n", bin, oct, dec, hex);
}

/* A2 ADDED code */


static void to32(uint32_t v, char *out) {
    for (int i = 31; i >= 0; --i) out[31 - i] = ((v >> i) & 1u) ? '1' : '0';
    out[32] = '\0';
}

/* direct mappings */

void oct_to_bin(const char *oct, char *out) {
    static const char *tbl[8] = { "000","001","010","011","100","101","110","111" };
    while (*oct==' ' || *oct=='\t') ++oct;

    int k = 0;
    int wrote_any = 0;
    for (const char *p = oct; *p; ++p) {
        char c = *p;
        if (c < '0' || c > '7') break;            
        const char *bits = tbl[c - '0'];          
        out[k++] = bits[0];
        out[k++] = bits[1];
        out[k++] = bits[2];
        wrote_any = 1;
    }
    if (!wrote_any) {                             
        out[0]='0'; out[1]='0'; out[2]='0'; k=3;
    }
    out[k] = '\0';
}

static char nibble_to_hex4(const char *b4) {
    int v = (b4[0]-'0')*8 + (b4[1]-'0')*4 + (b4[2]-'0')*2 + (b4[3]-'0');
    return (v < 10) ? ('0' + v) : ('A' + (v - 10));  
}

void oct_to_hex(const char *oct, char *out) {
    char bin[256];
    oct_to_bin(oct, bin);                         
    if (strcmp(bin, "000") == 0 || strcmp(bin, "0") == 0) {
        out[0]='0'; out[1]='\0'; return;
    }

    int len = (int)strlen(bin);
    int pad = (4 - (len % 4)) & 3;               
    char tmp[260];
    int k = 0;
    for (int i=0;i<pad;i++) tmp[k++] = '0';
    memcpy(tmp + k, bin, len + 1);               
    k += len;

    int w = 0;
    for (int i=0;i<k;i+=4) out[w++] = nibble_to_hex4(&tmp[i]);
    out[w] = '\0';

    
    if (w > 1 && out[0] == '0') {
        memmove(out, out+1, w);                  // shift left 
    }
}

void hex_to_bin(const char *hex, char *out) {
    while (*hex==' ' || *hex=='\t') ++hex;

    int k = 0;
    int wrote_any = 0;
    for (const char *p = hex; *p; ++p) {
        char c = *p;
        int d = -1;
        if      (c>='0' && c<='9') d = c - '0';
        else if (c>='A' && c<='F') d = 10 + (c - 'A');
        else if (c>='a' && c<='f') d = 10 + (c - 'a');
        else break;                               // stop at first non-hex

        out[k++] = (char)('0' + ((d>>3)&1));
        out[k++] = (char)('0' + ((d>>2)&1));
        out[k++] = (char)('0' + ((d>>1)&1));
        out[k++] = (char)('0' + ((d   )&1));
        wrote_any = 1;
    }
    if (!wrote_any) {                             // if input doesnt have  no digits, it should write "0000"
        out[0]='0'; out[1]='0'; out[2]='0'; out[3]='0'; k=4;
    }
    out[k] = '\0';
}

/* */

void to_sign_magnitude(int32_t n, char *out) {
    if (n >= 0) {
        to32((uint32_t)n, out);
    } else {
        uint32_t mag = (n == INT32_MIN) ? (1u<<31) : (uint32_t)(-n);
        uint32_t pattern = (1u<<31) | (mag & 0x7FFFFFFFu);
        to32(pattern, out);
    }
}

void to_ones_complement(int32_t n, char *out) {
    if (n >= 0) {
        to32((uint32_t)n, out);
    } else {
        uint32_t mag = (n == INT32_MIN) ? (1u<<31) : (uint32_t)(-n);
        uint32_t pattern = ~mag;
        to32(pattern, out);
    }
}

void to_twos_complement(int32_t n, char *out) {
    to32((uint32_t)n, out);
}

