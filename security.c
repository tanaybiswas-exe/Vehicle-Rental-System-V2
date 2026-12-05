#include "vehicle_rental.h"
#include <string.h>
#include <stdint.h>
#include <stdio.h>
#include <ctype.h>
#ifdef _WIN32
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

/* Classroom demo hash. Use Argon2id/bcrypt with per-user random salt in production. */
static void hashValue(const char *value, char *out, int normalize) {
    uint32_t h = 2166136261u;
    const char salt[] = "DIU-VRS-2026";
    int i;
    for (i = 0; salt[i]; i++) { h ^= (unsigned char)salt[i]; h *= 16777619u; }
    for (i = 0; value[i]; i++) {
        unsigned char ch = (unsigned char)value[i];
        if (normalize) ch = (unsigned char)tolower(ch);
        h ^= ch; h *= 16777619u;
    }
    sprintf(out, "%08X", h);
}
void hashPassword(const char *p, char *out) { hashValue(p, out, 0); }
int verifyPassword(const char *p, const char *h) { char x[PASS_LEN]; hashPassword(p, x); return strcmp(x, h) == 0; }
void hashSecurityAnswer(const char *a, char *out) { hashValue(a, out, 1); }

#ifdef _WIN32
static int readKey(void) { return _getch(); }
#else
static int readKey(void) {
    struct termios oldt, newt;
    int ch;
    if (tcgetattr(STDIN_FILENO, &oldt) != 0) return getchar();
    newt = oldt; newt.c_lflag &= (tcflag_t)~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}
#endif
void readPassword(const char *prompt, char *out, int size) {
    int ch, len = 0, visible = 0;
    printf("%s", prompt); fflush(stdout);
    while ((ch = readKey()) != '\n' && ch != '\r') {
        if (ch == 8 || ch == 127) {
            if (len > 0) { len--; out[len] = '\0'; printf("\\b \\b"); fflush(stdout); }
            continue;
        }
        if (ch == 9) {
            int i;
            visible = !visible;
            for (i = 0; i < len; i++) printf("\b \b");
            for (i = 0; i < len; i++) putchar(visible ? out[i] : '*');
            fflush(stdout);
            continue;
        }
        if (ch >= 32 && ch <= 126 && len < size - 1) {
            out[len++] = (char)ch; out[len] = '\0';
            putchar(visible ? ch : '*'); fflush(stdout);
        }
    }
    out[len] = '\0'; putchar('\n');
}
