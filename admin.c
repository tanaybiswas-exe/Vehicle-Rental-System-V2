#include "vehicle_rental.h"

void adminAnalytics(void) {
    struct Rental r[1000];
    struct Vehicle v[500];
    int rc = loadRentals(r, 1000), vc = loadVehicles(v, 500);
    int i, active = 0, available = 0;
    double revenue = 0;
    for (i = 0; i < rc; i++) {
        if (sameText(r[i].status, "Active")) active++;
        if (sameText(r[i].status, "Active") || sameText(r[i].status, "Returned"))
            revenue += r[i].total + getFine(r[i].id);
    }
    printf("\n========== AdminOS Analytics ==========\n");
    printf("Total Revenue: BDT %.2f\n", revenue);
    printf("Active Rentals: %d\n", active);
    for(i=0;i<vc;i++)if(sameText(v[i].status,"Available"))available++;
    printf("Total Fleet: %d\nAvailable Vehicles: %d\n", vc, available);
}

void customerDirectory(void) {
    struct User u[500];
    int count = loadUsers(u, 500), i;
    printf("\n%-25s %-30s %-15s\n", "Name", "Email", "Phone");
    for (i = 0; i < count; i++)
        printf("%-25s %-30s %-15s\n", u[i].name, u[i].email, u[i].phone);
    if (!count) printf("No customers registered.\n");
}

void updateVehicle(void) {
    struct Vehicle v[500];
    int count = loadVehicles(v, 500), id, i, found = -1, choice;
    showVehicles(v, count);
    id = number("Enter Vehicle ID: ");
    for (i = 0; i < count; i++) if (v[i].id == id) { found = i; break; }
    if (found == -1) { printf("Vehicle not found.\n"); return; }

    printf("1. Update Name\n2. Update Category\n3. Update Price\n4. Update Status\n5. Update Specifications\n");
    choice = number("Choose: ");
    if (choice == 1) input("New Name: ", v[found].name, sizeof(v[found].name));
    else if (choice == 2) input("New Category: ", v[found].category, sizeof(v[found].category));
    else if (choice == 3) v[found].price = amount("New Price: ");
    else if (choice == 4) {
        printf("1. Available\n2. Rented\n3. Under Maintenance\n");
        choice = number("Choose Status: ");
        if (choice == 1) strcpy(v[found].status, "Available");
        else if (choice == 2) strcpy(v[found].status, "Rented");
        else if (choice == 3) strcpy(v[found].status, "Under Maintenance");
        else { printf("Invalid status.\n"); return; }
    } else if (choice == 5) {
        v[found].seats = number("New number of seats: ");
        input("Transmission: ", v[found].transmission, sizeof(v[found].transmission));
        input("Fuel Type: ", v[found].fuel, sizeof(v[found].fuel));
    } else { printf("Invalid choice.\n"); return; }
    saveVehicles(v, count);
    logAdminAction("Updated a vehicle");
    printf("Vehicle updated successfully.\n");
}

void deleteVehicle(void) {
    struct Vehicle v[500];
    int count = loadVehicles(v, 500), id, i, found = -1;
    showVehicles(v, count);
    id = number("Enter Vehicle ID to delete: ");
    for (i = 0; i < count; i++) if (v[i].id == id) { found = i; break; }
    if (found == -1) { printf("Vehicle not found.\n"); return; }
    if (sameText(v[found].status, "Rented")) {
        printf("Cannot delete a rented vehicle.\n"); return;
    }
    if (number("Confirm delete? (1=Yes, 0=No): ") != 1) {
        printf("Delete cancelled.\n"); return;
    }
    for (i = found; i < count - 1; i++) v[i] = v[i + 1];
    saveVehicles(v, count - 1);
    logAdminAction("Deleted a vehicle");
    printf("Vehicle deleted.\n");
}

void viewActivityLog(void) {
    FILE *fp=fopen(ACTIVITY_FILE,"r"); char line[300];
    if(!fp){printf("No admin activity recorded yet.\n");return;}
    printf("\n========== ADMIN ACTIVITY LOG ==========\n"); while(fgets(line,sizeof(line),fp))printf("%s",line); fclose(fp);
}

void viewLockedAccounts(void) {
    FILE *fp=fopen(LOCK_FILE,"r"); char email[100]; int n,found=0;
    printf("\n========== ACCOUNT LOCK MONITOR ==========\n");
    if(!fp){printf("No locked accounts.\n");return;}
    while(fscanf(fp,"%99[^,],%d\n",email,&n)==2) if(n>=5){printf("%s | Failed attempts: %d | LOCKED\n",email,n);found=1;}
    fclose(fp); if(!found)printf("No locked accounts.\n");
}

void adminDashboard(void) {
    int choice;
    do {
        printf("\n============== AdminOS ==============\n");
        printf("1. Live Revenue & Fleet Analytics\n");
        printf("2. View All Vehicles\n");
        printf("3. Add New Vehicle\n");
        printf("4. Update Vehicle\n");
        printf("5. Delete Vehicle\n");
        printf("6. Customer Directory\n");
        printf("7. Export Rental History to CSV\n");
        printf("8. Approve / Reject Bookings\n");
        printf("9. Monthly Revenue Report\n");
        printf("10. View Customer Reviews\n");
        printf("11. View System Activity Log\n");
        printf("12. Payment Gateway Revenue\n");
        printf("13. Account Lock Monitor\n");
        printf("14. Add Vehicle Image Path\n");
        printf("15. Logout\n");
        choice = number("Enter Choice: ");
        if (choice == 1) adminAnalytics();
        else if (choice == 2) {
            struct Vehicle v[500];
            int count = loadVehicles(v, 500);
            showVehicles(v, count);
        }
        else if (choice == 3) addVehicle();
        else if (choice == 4) updateVehicle();
        else if (choice == 5) deleteVehicle();
        else if (choice == 6) customerDirectory();
        else if (choice == 7) exportCSV();
        else if (choice == 8) approveBookings();
        else if (choice == 9) monthlyRevenueReport();
        else if (choice == 10) viewReviews();
        else if (choice == 11) viewActivityLog();
        else if (choice == 12) gatewayRevenueReport();
        else if (choice == 13) viewLockedAccounts();
        else if (choice == 14) addVehicleImage();
        else if (choice == 15) printf("Admin logged out.\n");
        else printf("Invalid choice.\n");
    } while (choice != 15);
}

void adminLogin(void) {
    char email[100], pass[100];
    input("Admin Email: ", email, sizeof(email));
    passwordInput("Admin Password: ", pass, sizeof(pass));
    if (!strcmp(email, ADMIN_EMAIL) && !strcmp(pass, ADMIN_PASSWORD)) {
        printf("Admin login successful.\n");
        adminDashboard();
    } else printf("Access denied. Invalid admin credentials.\n");
}

void addVehicle(void) {
    struct Vehicle v[500], item;
    int count = loadVehicles(v, 500), i;
    item.id = number("Vehicle ID: ");
    for (i = 0; i < count; i++)
        if (v[i].id == item.id) { printf("Vehicle ID already exists.\n"); return; }
    input("Vehicle Name: ", item.name, sizeof(item.name));
    input("Category (Sedans/SUVs/Bikes): ", item.category, sizeof(item.category));
    if (strchr(item.name, ',') || strchr(item.category, ',')) {
        printf("Do not use | character.\n"); return;
    }
    item.price = amount("Price per day (BDT): ");
    item.seats = number("Number of seats: ");
    input("Transmission (Manual/Automatic): ", item.transmission, sizeof(item.transmission));
    input("Fuel Type (Petrol/Diesel/Hybrid/Electric): ", item.fuel, sizeof(item.fuel));
    printf("1. Available\n2. Under Maintenance\n");
    if (number("Choose Status: ") == 2) strcpy(item.status, "Under Maintenance");
    else strcpy(item.status, "Available");
    v[count] = item;
    saveVehicles(v, count + 1);
    logAdminAction("Added a vehicle");
    printf("Vehicle added successfully.\n");
}

