#include "vehicle_rental.h"
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

static int emailEqual(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0;
        a++; b++;
    }
    return *a == '\0' && *b == '\0';
}
static int emailOK(const char *s) {
    const char *p = strchr(s, '@'), *d;
    if (!p || p == s || strchr(p + 1, '@')) return 0;
    d = strrchr(p, '.');
    return d && d > p + 1 && strlen(d) > 1;
}
static int phoneOK(const char *s) {
    int i;
    if (strlen(s) != 11 || s[0] != '0' || s[1] != '1') return 0;
    for (i = 0; s[i]; i++) if (!isdigit((unsigned char)s[i])) return 0;
    return 1;
}
static int passwordOK(const char *s) {
    int i, a = 0, b = 0, c = 0;
    if (strlen(s) < 6) return 0;
    for (i = 0; s[i]; i++) {
        if (isalpha((unsigned char)s[i])) a = 1;
        else if (isdigit((unsigned char)s[i])) b = 1;
        else c = 1;
    }
    return a && b && c;
}
static const char *questionText(int q) {
    if (q == 1) return "What is your birth city?";
    if (q == 2) return "What is your favourite colour?";
    return "What is your school name?";
}
static int verifyRecovery(User *u) {
    char answer[80], answerHash[PASS_LEN];
    printf("Security question: %s\n", questionText(atoi(u->question)));
    readLine("Your answer: ", answer, sizeof answer);
    hashSecurityAnswer(answer, answerHash);
    return strcmp(answerHash, u->answer) == 0;
}
static int resetPassword(User *u) {
    char p[100], confirm[100];
    if (!verifyRecovery(u)) { puts("Incorrect security answer."); return 0; }
    puts("Security answer verified.");
    readPassword("New password (6+, letter + number + symbol): ", p, sizeof p);
    if (!passwordOK(p)) { puts("Weak password. Password not changed."); return 0; }
    readPassword("Confirm new password: ", confirm, sizeof confirm);
    if (strcmp(p, confirm) != 0) { puts("Passwords do not match."); return 0; }
    hashPassword(p, u->passHash);
    u->attempts = 0; u->locked = 0;
    puts("Password reset successful. Please login with your new password.");
    return 1;
}
void registerUser(void) {
    User a[MAX], u;
    int n = loadUsers(a), i, q;
    char p[100], confirm[100], answer[80];
    memset(&u, 0, sizeof u);
    if (n >= MAX) { puts("User storage full"); return; }
    readLine("Full name: ", u.name, sizeof u.name);
    readLine("Phone (11 digits, starts 01): ", u.phone, sizeof u.phone);
    if (!phoneOK(u.phone)) { puts("Invalid phone"); return; }
    readLine("Email: ", u.email, sizeof u.email);
    if (!emailOK(u.email)) { puts("Invalid email"); return; }
    for (i = 0; i < n; i++) if (emailEqual(a[i].email, u.email)) { puts("Email already registered"); return; }
    readPassword("Create password (6+, letter + number + symbol): ", p, sizeof p);
    if (!passwordOK(p)) { puts("Weak password"); return; }
    readPassword("Confirm password: ", confirm, sizeof confirm);
    if (strcmp(p, confirm) != 0) { puts("Passwords do not match"); return; }
    hashPassword(p, u.passHash);
    puts("\nChoose ONE security question:");
    puts("1. What is your birth city?");
    puts("2. What is your favourite colour?");
    puts("3. What is your school name?");
    q = readInt("Your choice (1-3): ", 1, 3);
    sprintf(u.question, "%d", q);
    readLine("Your answer: ", answer, sizeof answer);
    hashSecurityAnswer(answer, u.answer);
    u.attempts = 0; u.locked = 0;
    a[n++] = u; saveUsers(a, n);
    logAction("New customer registered");
    puts("Registration successful. Password and security answer are stored as hashes.");
}
int customerLogin(char *out) {
    User a[MAX];
    int n = loadUsers(a), i, k;
    char e[EMAIL_LEN], p[100];
    readLine("Email: ", e, sizeof e);
    for (i = 0; i < n && !emailEqual(a[i].email, e); i++);
    if (i == n) { puts("Account not found"); return 0; }
    if (a[i].locked) {
        puts("Account is locked.");
        if (readInt("Forgot password / recover account? (1 Yes, 0 No): ", 0, 1) == 1) {
            if (resetPassword(&a[i])) saveUsers(a, n);
        }
        return 0;
    }
    for (k = 0; k < 5; k++) {
        char prompt[80];
        sprintf(prompt, "Password (%d attempts remaining; press TAB to show/hide): ", 5 - k);
        readPassword(prompt, p, sizeof p);
        if (verifyPassword(p, a[i].passHash)) {
            a[i].attempts = 0; saveUsers(a, n); strcpy(out, e);
            logAction("Customer login"); return 1;
        }
        a[i].attempts++;
        printf("Wrong password. Attempt %d of 5.\n", a[i].attempts);
    }
    a[i].locked = 1; saveUsers(a, n);
    puts("\nYou have used all 5 login attempts.");
    puts("1. Forgot Password / Recover Account");
    puts("0. Return to Main Menu");
    if (readInt("Select: ", 0, 1) == 1) {
        if (resetPassword(&a[i])) saveUsers(a, n);
    }
    return 0;
}
void customerMenu(const char *email) {
    int c;
    for (;;) {
        printf("\nCUSTOMER: %s\n1 Browse vehicles\n2 Book vehicle\n3 My bookings / return / cancel / extend\n4 Write review\n5 View reviews\n6 Update profile\n0 Logout\n", email);
        c = readInt("Choice: ", 0, 6);
        if (c == 0) return;
        if (c == 1) browseVehicles();
        if (c == 2) bookingMenu(email);
        if (c == 3) myBookings(email);
        if (c == 4) reviewMenu(email);
        if (c == 5) showReviews();
        if (c == 6) updateProfile(email);
    }
}
void updateProfile(const char *email) {
    User a[MAX]; int n = loadUsers(a), i; char b[100];
    for (i = 0; i < n && strcmp(a[i].email, email); i++);
    if (i == n) { puts("Profile not found"); return; }
    printf("Current name: %s | phone: %s\n", a[i].name, a[i].phone);
    readLine("New name (blank keeps current): ", b, sizeof b);
    if (b[0]) strncpy(a[i].name, b, sizeof a[i].name - 1);
    readLine("New phone (blank keeps current): ", b, sizeof b);
    if (b[0]) { if (!phoneOK(b)) puts("Invalid phone; unchanged"); else strncpy(a[i].phone, b, sizeof a[i].phone - 1); }
    saveUsers(a, n); puts("Profile updated"); logAction("Customer profile updated");
}
