#include "vehicle_rental.h"

void logAdminAction(char action[]) {
    FILE *fp=fopen(ACTIVITY_FILE,"a");
    if(fp) { time_t now=time(NULL); struct tm *t=localtime(&now); char stamp[40]="Unknown";
        if(t) strftime(stamp,sizeof(stamp),"%Y-%m-%d %H:%M:%S",t);
        fprintf(fp,"%s,%s\n",stamp,action); fclose(fp); }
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
        printf("9. Logout\n");
        choice = number("Enter Choice: ");
        if (choice == 1) browseVehicles();
        else if (choice == 2) bookVehicle(email);
        else if (choice == 3) myBookings(email);
        else if (choice == 4) returnVehicle(email);
        else if (choice == 5) updateProfile(email);
        else if (choice == 6) availabilityChecker();
        else if (choice == 7) cancelBooking(email);
        else if (choice == 8) submitReview(email);
        else if (choice == 9) printf("Logout successful.\n");
        else printf("Invalid choice.\n");
    } while (choice != 9);
}

void adminAnalytics(void) {
    struct Rental r[1000];
    struct Vehicle v[500];
    int rc = loadRentals(r, 1000), vc = loadVehicles(v, 500);
    int i, active = 0;
    double revenue = 0;
    for (i = 0; i < rc; i++) {
        if (sameText(r[i].status, "Active")) active++;
        if (sameText(r[i].status, "Active") || sameText(r[i].status, "Returned"))
            revenue += r[i].total + getFine(r[i].id);
    }
    printf("\n========== AdminOS Analytics ==========\n");
    printf("Total Revenue: BDT %.2f\n", revenue);
    printf("Active Rentals: %d\n", active);
    printf("Total Fleet: %d\n", vc);
}

void customerDirectory(void) {
    struct User u[500];
    int count = loadUsers(u, 500), i;
    printf("\n%-25s %-30s %-15s\n", "Name", "Email", "Phone");
    for (i = 0; i < count; i++)
        printf("%-25s %-30s %-15s\n", u[i].name, u[i].email, u[i].phone);
    if (!count) printf("No customers registered.\n");
}

void exportCSV(void) {
    struct Rental r[1000];
    int count = loadRentals(r, 1000), i;
    FILE *fp = fopen("rentals_report.csv", "w");
    if (!fp) { printf("Cannot create CSV file.\n"); return; }
    fprintf(fp, "Rental ID,Customer Email,Vehicle ID,Start Date,End Date,Days,Total BDT,Late Fine,Payment,Status\n");
    for (i = 0; i < count; i++)
        fprintf(fp, "%d,%s,%d,%s,%s,%d,%.2f,%.2f,%s,%s\n",
            r[i].id, r[i].email, r[i].vehicleId, r[i].start, r[i].end,
            r[i].days, r[i].total, getFine(r[i].id), r[i].payment, r[i].status);
    fclose(fp);
    printf("Report saved as rentals_report.csv\n");
}

void approveBookings(void) {
    struct Rental r[1000]; struct Vehicle v[500]; int rc=loadRentals(r,1000),vc=loadVehicles(v,500),i,j,id,found=-1,choice,vi=-1;
    printf("\n========== PENDING BOOKINGS ==========\n");
    for(i=0;i<rc;i++) if(sameText(r[i].status,"Pending")) printf("ID: %d | Customer: %s | Vehicle: %d | %s to %s | BDT %.2f\n",r[i].id,r[i].email,r[i].vehicleId,r[i].start,r[i].end,r[i].total);
    id=number("Enter Rental ID to process (0=Back): "); if(id==0)return;
    for(i=0;i<rc;i++) if(r[i].id==id && sameText(r[i].status,"Pending")){found=i;break;}
    if(found<0){printf("Pending booking not found.\n");return;}
    printf("1. Approve\n2. Reject\n"); choice=number("Choose: ");
    if(choice==1){
        if(vehicleBookedForDatesExcept(r[found].vehicleId,r[found].start,r[found].end,r[found].id)){printf("Cannot approve: date conflict detected.\n");return;}
        for(j=0;j<vc;j++) if(v[j].id==r[found].vehicleId){vi=j;break;}
        if(vi<0 || sameText(v[vi].status,"Under Maintenance")){printf("Cannot approve: vehicle is unavailable or under maintenance.\n");return;}
        strcpy(r[found].status,"Active"); saveRentals(r,rc); refreshInvoice(r[found].id);
        if(vi>=0){strcpy(v[vi].status,"Rented");saveVehicles(v,vc);}
        logAdminAction("Approved a booking"); printf("Booking approved. Customer can now collect the vehicle.\n");
    } else if(choice==2){strcpy(r[found].status,"Rejected");saveRentals(r,rc);refreshInvoice(r[found].id);logAdminAction("Rejected a booking");printf("Booking rejected.\n");}
    else printf("Invalid choice.\n");
}

void monthlyRevenueReport(void) {
    struct Rental r[1000]; int count=loadRentals(r,1000),i; char month[8]; double revenue=0,fines=0; int bookings=0;
    FILE *fp;
    input("Enter month (YYYY-MM): ",month,sizeof(month));
    if(strlen(month)!=7 || month[4]!='-'){printf("Invalid month format.\n");return;}
    for(i=0;i<count;i++) if(strncmp(r[i].start,month,7)==0 && (sameText(r[i].status,"Active")||sameText(r[i].status,"Returned"))){revenue+=r[i].total;fines+=getFine(r[i].id);bookings++;}
    fp=fopen("monthly_report.csv","w"); if(!fp){printf("Cannot create monthly report.\n");return;}
    fprintf(fp,"Month,Approved Bookings,Rental Revenue,Late Fines,Total Revenue\n");
    fprintf(fp,"%s,%d,%.2f,%.2f,%.2f\n",month,bookings,revenue,fines,revenue+fines); fclose(fp);
    printf("Month: %s | Bookings: %d | Rental Revenue: BDT %.2f | Fines: BDT %.2f | Total: BDT %.2f\n",month,bookings,revenue,fines,revenue+fines);
    printf("Report saved as monthly_report.csv\n"); logAdminAction("Generated monthly revenue report");
}

void viewReviews(void) {
    FILE *fp=fopen(REVIEW_FILE,"r"); int id,vehicle,rating,found=0; char email[100],review[300];
    if(!fp){printf("No reviews available yet.\n");return;}
    printf("\n========== CUSTOMER REVIEWS ==========\n");
    while(fscanf(fp,"%d,%99[^,],%d,%d,%299[^\n]\n",&id,email,&vehicle,&rating,review)==5){printf("Rental: %d | Vehicle: %d | Customer: %s | Rating: %d/5\nReview: %s\n-----------------------------\n",id,vehicle,email,rating,review);found=1;}
    fclose(fp); if(!found)printf("No reviews available yet.\n");
}

void viewActivityLog(void) {
    FILE *fp=fopen(ACTIVITY_FILE,"r"); char line[300];
    if(!fp){printf("No admin activity recorded yet.\n");return;}
    printf("\n========== ADMIN ACTIVITY LOG ==========\n"); while(fgets(line,sizeof(line),fp))printf("%s",line); fclose(fp);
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
        printf("11. View Admin Activity Log\n");
        printf("12. Logout\n");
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
        else if (choice == 12) printf("Admin logged out.\n");
        else printf("Invalid choice.\n");
    } while (choice != 12);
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
