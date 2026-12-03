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

int loadUsers(struct User u[], int max) {
    FILE *fp = fopen(USER_FILE, "r");
    int count = 0;
    if (!fp) return 0;
    while (count < max &&
        fscanf(fp, "%99[^,],%99[^,],%19[^,],%99[^,],%149[^,],%99[^\n]\n",
        u[count].name, u[count].email, u[count].phone, u[count].password,
        u[count].question, u[count].answer) == 6) count++;
    fclose(fp);
    return count;
}

void saveUsers(struct User u[], int count) {
    FILE *fp = fopen("users_temp.csv", "w");
    int i;
    if (!fp) { printf("Cannot update users file.\n"); return; }
    for (i = 0; i < count; i++)
        fprintf(fp, "%s,%s,%s,%s,%s,%s\n", u[i].name, u[i].email,
        u[i].phone, u[i].password, u[i].question, u[i].answer);
    fclose(fp);
    remove(USER_FILE);
    rename("users_temp.csv", USER_FILE);
}

int emailExists(char email[]) {
    struct User u[500];
    int i, count = loadUsers(u, 500);
    for (i = 0; i < count; i++)
        if (sameText(u[i].email, email)) return 1;
    return 0;
}

int loadVehicles(struct Vehicle v[], int max) {
    FILE *fp = fopen(VEHICLE_FILE, "r");
    int count = 0;
    if (!fp) return 0;
    while (count < max &&
        fscanf(fp, "%d,%99[^,],%19[^,],%lf,%24[^\n]\n",
        &v[count].id, v[count].name, v[count].category,
        &v[count].price, v[count].status) == 5) count++;
    fclose(fp);
    return count;
}

void saveVehicles(struct Vehicle v[], int count) {
    FILE *fp = fopen("vehicles_temp.csv", "w");
    int i;
    if (!fp) { printf("Cannot update vehicle file.\n"); return; }
    for (i = 0; i < count; i++)
        fprintf(fp, "%d,%s,%s,%.2f,%s\n", v[i].id, v[i].name,
                v[i].category, v[i].price, v[i].status);
    fclose(fp);
    remove(VEHICLE_FILE);
    rename("vehicles_temp.csv", VEHICLE_FILE);
}

int loadRentals(struct Rental r[], int max) {
    FILE *fp = fopen(RENTAL_FILE, "r");
    int count = 0;
    if (!fp) return 0;
    while (count < max &&
        fscanf(fp, "%d,%99[^,],%d,%19[^,],%19[^,],%d,%lf,%29[^,],%19[^\n]\n",
        &r[count].id, r[count].email, &r[count].vehicleId,
        r[count].start, r[count].end, &r[count].days, &r[count].total,
        r[count].payment, r[count].status) == 9) count++;
    fclose(fp);
    return count;
}

void saveRentals(struct Rental r[], int count) {
    FILE *fp = fopen("rentals_temp.csv", "w");
    int i;
    if (!fp) { printf("Cannot update rental file.\n"); return; }
    for (i = 0; i < count; i++)
        fprintf(fp, "%d,%s,%d,%s,%s,%d,%.2f,%s,%s\n",
        r[i].id, r[i].email, r[i].vehicleId, r[i].start, r[i].end,
        r[i].days, r[i].total, r[i].payment, r[i].status);
    fclose(fp);
    remove(RENTAL_FILE);
    rename("rentals_temp.csv", RENTAL_FILE);
}
