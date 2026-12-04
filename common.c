#include "vehicle_rental.h"

void input(char msg[], char value[], int size) {
    printf("%s", msg);
    if (fgets(value, size, stdin) != NULL)
        value[strcspn(value, "\n")] = '\0';
}

int number(char msg[]) {
    char line[50], extra;
    int n;
    while (1) {
        input(msg, line, sizeof(line));
        if (sscanf(line, "%d %c", &n, &extra) == 1)
            return n;
        printf("Please enter a valid number.\n");
    }
}

double amount(char msg[]) {
    char line[50], extra;
    double n;
    while (1) {
        input(msg, line, sizeof(line));
        if (sscanf(line, "%lf %c", &n, &extra) == 1 && n >= 0)
            return n;
        printf("Please enter a valid amount.\n");
    }
}

int sameText(char a[], char b[]) {
    int i;
    if (strlen(a) != strlen(b)) return 0;
    for (i = 0; a[i]; i++)
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i]))
            return 0;
    return 1;
}

int validEmail(char email[]) {
    char *at = strchr(email, '@');
    char *dot;
    if (!at || at == email || strchr(at + 1, '@')) return 0;
    dot = strrchr(at, '.');
    if (!dot || dot == at + 1 || strlen(dot + 1) < 2) return 0;
    if (strchr(email, ' ') || strchr(email, '|')) return 0;
    return 1;
}

int validPhone(char phone[]) {
    int i;
    if (strlen(phone) != 11 || phone[0] != '0' || phone[1] != '1') return 0;
    for (i = 0; phone[i]; i++)
        if (!isdigit((unsigned char)phone[i])) return 0;
    return 1;
}

int strongPassword(char pass[]) {
    int i, letter = 0, digit = 0, symbol = 0;
    if (strlen(pass) < 6 || strchr(pass, '|')) return 0;
    for (i = 0; pass[i]; i++) {
        if (isalpha((unsigned char)pass[i])) letter = 1;
        else if (isdigit((unsigned char)pass[i])) digit = 1;
        else if (!isspace((unsigned char)pass[i])) symbol = 1;
    }
    return letter && digit && symbol;
}

void lowerEmail(char email[]) {
    int i;
    for (i = 0; email[i]; i++)
        email[i] = (char)tolower((unsigned char)email[i]);
}

