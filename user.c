#include "vehicle_rental.h"

int emailExists(char email[]) {
    struct User u[500];
    int i, count = loadUsers(u, 500);
    for (i = 0; i < count; i++)
        if (sameText(u[i].email, email)) return 1;
    return 0;
}

void registration(void) {
    struct User u;
    FILE *fp;
    printf("\n========== USER REGISTRATION ==========\n");
    input("Enter Name: ", u.name, sizeof(u.name));
    input("Enter Email: ", u.email, sizeof(u.email));
    lowerEmail(u.email);
    input("Enter Phone: ", u.phone, sizeof(u.phone));

    if (!u.name[0] || strchr(u.name, ',') || !validEmail(u.email) ||
        !validPhone(u.phone)) {
        printf("Invalid name, email or phone number.\n");
        return;
    }
    if (emailExists(u.email)) {
        printf("Email already registered.\n");
        return;
    }

    passwordInput("Create Password (6+ chars, letter, number, symbol): ",
                  u.password, sizeof(u.password));
    if (!strongPassword(u.password)) {
        printf("Weak password. Example: Rent@123\n");
        return;
    }
    printf("\nChoose a Security Question:\n");
    printf("1. What is your childhood nickname?\n");
    printf("2. What is your best friend's name?\n");
    printf("3. What is the name of your first school?\n");
    printf("4. What is your favourite teacher's name?\n");
    printf("5. What is your favourite food?\n");

    {
        int qChoice = number("Enter your choice (1-5): ");

        if (qChoice == 1)
            strcpy(u.question, "What is your childhood nickname?");
        else if (qChoice == 2)
            strcpy(u.question, "What is your best friend's name?");
        else if (qChoice == 3)
            strcpy(u.question, "What is the name of your first school?");
        else if (qChoice == 4)
            strcpy(u.question, "What is your favourite teacher's name?");
        else if (qChoice == 5)
            strcpy(u.question, "What is your favourite food?");
        else {
            printf("Invalid security question choice. Registration cancelled.\n");
            return;
        }
    }

    input("Enter your Security Answer: ", u.answer, sizeof(u.answer));

    if (!u.answer[0] || strchr(u.answer, ',') || strchr(u.name, ',')) {
        printf("Invalid information. Do not use | character.\n");
        return;
    }

    fp = fopen(USER_FILE, "a");
    if (!fp) { printf("Cannot open users file.\n"); return; }
    {
        char stored[100];
        srand((unsigned int)time(NULL) ^ (unsigned int)clock());
        hashPassword(u.password, stored, sizeof(stored));
        fprintf(fp, "%s,%s,%s,%s,%s,%s\n", u.name, u.email, u.phone,
                stored, u.question, u.answer);
    }
    fclose(fp);
    printf("Registration successful!\n");
    logAdminAction("Customer registered");
}

void resetPassword(char email[]) {
    struct User u[500];
    int count = loadUsers(u, 500), i, found = -1;
    char answer[100], pass[100], confirm[100];

    for (i = 0; i < count; i++)
        if (sameText(u[i].email, email)) { found = i; break; }
    if (found == -1) return;

    printf("Security Question: %s\n", u[found].question);
    input("Enter Security Answer: ", answer, sizeof(answer));
    if (!sameText(answer, u[found].answer)) {
        printf("Wrong answer. Account remains locked.\n");
        return;
    }

    passwordInput("Enter New Password: ", pass, sizeof(pass));
    if (!strongPassword(pass)) {
        printf("Weak password. Password must contain 6+ chars, letter, number and symbol.\n");
        return;
    }
    passwordInput("Confirm New Password: ", confirm, sizeof(confirm));
    if (strcmp(pass, confirm) != 0) {
        printf("Password does not match.\n");
        return;
    }
    hashPassword(pass, u[found].password, sizeof(u[found].password));
    saveUsers(u, count);
    setFailedAttempts(email,0);
    printf("Password reset successful. Account unlocked.\n");
}

void updateProfile(char email[]) {
    struct User u[500];
    int count = loadUsers(u, 500), i, found = -1, choice;
    char current[100], pass[100], confirm[100];

    for (i = 0; i < count; i++)
        if (sameText(u[i].email, email)) { found = i; break; }
    if (found == -1) return;

    printf("\n1. Update Name\n2. Update Phone\n3. Update Password\n");
    choice = number("Choose: ");
    if (choice == 1) {
        input("New Name: ", u[found].name, sizeof(u[found].name));
        if (!u[found].name[0] || strchr(u[found].name, '|')) {
            printf("Invalid name.\n"); return;
        }
    } else if (choice == 2) {
        input("New Phone: ", u[found].phone, sizeof(u[found].phone));
        if (!validPhone(u[found].phone)) { printf("Invalid phone.\n"); return; }
    } else if (choice == 3) {
        passwordInput("Current Password: ", current, sizeof(current));
        if (!passwordMatches(current, u[found].password)) {
            printf("Current password incorrect.\n"); return;
        }
        passwordInput("New Password: ", pass, sizeof(pass));
        if (!strongPassword(pass)) { printf("Weak password.\n"); return; }
        passwordInput("Confirm Password: ", confirm, sizeof(confirm));
        if (strcmp(pass, confirm)) { printf("Password mismatch.\n"); return; }
        hashPassword(pass, u[found].password, sizeof(u[found].password));
    } else { printf("Invalid choice.\n"); return; }

    saveUsers(u, count);
    printf("Profile updated successfully.\n");
}

void customerDashboard(char email[], char name[]) {
    int choice;
    do {
        printf("\n========== CUSTOMER DASHBOARD ==========\n");
        printf("Welcome, %s!\n", name);
        printf("1. Browse and Filter Vehicles\n");
        printf("2. Book a Vehicle\n");
        printf("3. My Bookings\n");
        printf("4. Return Vehicle\n");
        printf("5. Manage Profile\n");
        printf("6. Check Vehicle Availability by Date\n");
        printf("7. Cancel Booking\n");
        printf("8. Submit Rating & Review\n");
        printf("9. Extend Active Trip\n");
        printf("10. View Vehicle Image Paths\n");
        printf("11. Logout\n");
        choice = number("Enter Choice: ");
        if (choice == 1) browseVehicles();
        else if (choice == 2) bookVehicle(email);
        else if (choice == 3) myBookings(email);
        else if (choice == 4) returnVehicle(email);
        else if (choice == 5) updateProfile(email);
        else if (choice == 6) availabilityChecker();
        else if (choice == 7) cancelBooking(email);
        else if (choice == 8) submitReview(email);
        else if (choice == 9) extendTrip(email);
        else if (choice == 10) showVehicleImages();
        else if (choice == 11) printf("Logout successful.\n");
        else printf("Invalid choice.\n");
    } while (choice != 11);
}

void login(void) {
    struct User u[500]; int count=loadUsers(u,500),i,found=-1,attempt,failed; char email[100],pass[100];
    input("Enter Email: ",email,sizeof(email));lowerEmail(email);
    for(i=0;i<count;i++)if(sameText(u[i].email,email)){found=i;break;}
    if(found<0){printf("Account not found. Please register.\n");return;}
    failed=failedAttempts(email);
    if(failed>=5){printf("This account is locked. Security question verification required.\n");resetPassword(email);return;}
    for(attempt=failed+1;attempt<=5;attempt++){
        passwordInput("Enter Password: ",pass,sizeof(pass));
        if(passwordMatches(pass,u[found].password)){setFailedAttempts(email,0);printf("Login successful!\n");logAdminAction("Customer login successful");customerDashboard(u[found].email,u[found].name);return;}
        failed=attempt;setFailedAttempts(email,failed);printf("Wrong password. Attempts remaining: %d\n",5-failed);
    }
    printf("Account locked after 5 failed attempts.\n");logAdminAction("Customer account locked after failed login");resetPassword(email);
}

