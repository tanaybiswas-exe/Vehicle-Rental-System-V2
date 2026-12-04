#include "vehicle_rental.h"

int main(void) {
    int choice;
    srand((unsigned int)time(NULL) ^ (unsigned int)clock());
    createVehicles();
    while (1) {
        printf("\n====================================\n");
        printf("       VEHICLE RENTAL SYSTEM\n");
        printf("====================================\n");
        printf("1. Registration\n2. Customer Login\n3. Admin Login\n4. Exit\n");
        choice = number("Enter Choice: ");
        if (choice == 1) registration();
        else if (choice == 2) login();
        else if (choice == 3) adminLogin();
        else if (choice == 4) {
            printf("Thank you for using our system!\n");
            break;
        } else printf("Invalid choice.\n");
    }
    return 0;
}

