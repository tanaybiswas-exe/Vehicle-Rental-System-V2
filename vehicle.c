#include "vehicle_rental.h"

void syncVehicleStatus(int vehicleId) {
    struct Rental r[1000]; struct Vehicle v[500]; int rc=loadRentals(r,1000),vc=loadVehicles(v,500),i,j,active=0;
    for(i=0;i<rc;i++) if(r[i].vehicleId==vehicleId && sameText(r[i].status,"Active")){active=1;break;}
    for(j=0;j<vc;j++) if(v[j].id==vehicleId) {
        if(sameText(v[j].status,"Under Maintenance")) return;
        strcpy(v[j].status,active ? "Rented" : "Available"); saveVehicles(v,vc); return;
    }
}

void createVehicles(void) {
    FILE *fp = fopen(VEHICLE_FILE, "r");
    if (fp) { fclose(fp); return; }
    fp = fopen(VEHICLE_FILE, "w");
    if (!fp) return;
    fprintf(fp, "1,Toyota Corolla,Sedans,1500,Available\n");
    fprintf(fp, "2,Honda Civic,Sedans,2000,Available\n");
    fprintf(fp, "3,Toyota Axio,Sedans,1200,Available\n");
    fprintf(fp, "4,Nissan X-Trail,SUVs,3000,Available\n");
    fprintf(fp, "5,Toyota Fortuner,SUVs,3500,Available\n");
    fprintf(fp, "6,Yamaha FZ,Bikes,800,Available\n");
    fclose(fp);
}

void showVehicles(struct Vehicle v[], int count) {
    int i;
    printf("\n%-5s %-22s %-12s %-14s %-20s\n",
           "ID", "Vehicle", "Category", "Price/Day", "Status");
    printf("--------------------------------------------------------------------------\n");
    for (i = 0; i < count; i++)
        printf("%-5d %-22s %-12s BDT %-10.2f %-20s\n",
               v[i].id, v[i].name, v[i].category, v[i].price, v[i].status);
    if (!count) printf("No vehicles found.\n");
}

void browseVehicles(void) {
    struct Vehicle v[500], temp; int count=loadVehicles(v,500), category, sort, i,j;
    char start[20], end[20]; int dateFilter=0, a,b;
    printf("\n1. All\n2. Sedans\n3. SUVs\n4. Bikes\n"); category=number("Choose category: ");
    printf("Check availability for specific dates? (1=Yes, 0=No): "); dateFilter=number("Enter choice: ");
    if(dateFilter!=0 && dateFilter!=1){printf("Invalid choice.\n");return;}
    if(dateFilter==1) {
        input("Start Date (YYYY-MM-DD): ",start,sizeof(start)); input("End Date (YYYY-MM-DD): ",end,sizeof(end));
        a=dateNumber(start); b=dateNumber(end);
        if(a<0 || b<a) { printf("Invalid date range.\n"); return; }
    }
    printf("1. Low to High\n2. High to Low\n3. No Sorting\n"); sort=number("Choose price sorting: ");
    if(sort==1 || sort==2) for(i=0;i<count-1;i++) for(j=i+1;j<count;j++)
        if((sort==1 && v[i].price>v[j].price)||(sort==2 && v[i].price<v[j].price)){temp=v[i];v[i]=v[j];v[j]=temp;}
    printf("\nAvailable Vehicles:\n");
    for(i=0;i<count;i++) {
        int match=(category==1)||(category==2&&sameText(v[i].category,"Sedans"))||(category==3&&sameText(v[i].category,"SUVs"))||(category==4&&sameText(v[i].category,"Bikes"));
        int freeDates=!dateFilter || !vehicleBookedForDates(v[i].id,start,end);
        if(match && !sameText(v[i].status,"Under Maintenance") && freeDates &&
           (sameText(v[i].status,"Available") || (dateFilter && sameText(v[i].status,"Rented"))))
            printf("ID: %d | %s | %s | BDT %.2f/day\n",v[i].id,v[i].name,v[i].category,v[i].price);
    }
}

void availabilityChecker(void) {
    struct Vehicle v[500]; int count=loadVehicles(v,500), i, a,b, shown=0; char start[20],end[20];
    input("Start Date (YYYY-MM-DD): ",start,sizeof(start)); input("End Date (YYYY-MM-DD): ",end,sizeof(end));
    a=dateNumber(start); b=dateNumber(end);
    if(a<0 || b<a) { printf("Invalid date range.\n"); return; }
    printf("\nVehicles available from %s to %s:\n",start,end);
    for(i=0;i<count;i++) if(!sameText(v[i].status,"Under Maintenance") && !vehicleBookedForDates(v[i].id,start,end)) {
        printf("ID: %d | %s | %s | BDT %.2f/day\n",v[i].id,v[i].name,v[i].category,v[i].price); shown=1;
    }
    if(!shown) printf("No vehicles available for these dates.\n");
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
    printf("1. Available\n2. Under Maintenance\n");
    if (number("Choose Status: ") == 2) strcpy(item.status, "Under Maintenance");
    else strcpy(item.status, "Available");
    v[count] = item;
    saveVehicles(v, count + 1);
    logAdminAction("Added a vehicle");
    printf("Vehicle added successfully.\n");
}

void updateVehicle(void) {
    struct Vehicle v[500];
    int count = loadVehicles(v, 500), id, i, found = -1, choice;
    showVehicles(v, count);
    id = number("Enter Vehicle ID: ");
    for (i = 0; i < count; i++) if (v[i].id == id) { found = i; break; }
    if (found == -1) { printf("Vehicle not found.\n"); return; }

    printf("1. Update Name\n2. Update Category\n3. Update Price\n4. Update Status\n");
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
