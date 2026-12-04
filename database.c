#include "vehicle_rental.h"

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

int loadVehicles(struct Vehicle v[], int max) {
    FILE *fp = fopen(VEHICLE_FILE, "r");
    int count = 0;
    if (!fp) return 0;
    while (count < max) {
        char line[512]; int got;
        if (!fgets(line, sizeof(line), fp)) break;
        got = sscanf(line, "%d,%99[^,],%19[^,],%lf,%24[^,],%d,%29[^,],%29[^\n]",
            &v[count].id, v[count].name, v[count].category, &v[count].price,
            v[count].status, &v[count].seats, v[count].transmission, v[count].fuel);
        if (got < 5) continue;
        if (got < 6) v[count].seats = 5;
        if (got < 7) strcpy(v[count].transmission, "Automatic");
        if (got < 8) strcpy(v[count].fuel, "Petrol");
        count++;
    }
    fclose(fp);
    return count;
}

void saveVehicles(struct Vehicle v[], int count) {
    FILE *fp = fopen("vehicles_temp.csv", "w");
    int i;
    if (!fp) { printf("Cannot update vehicle file.\n"); return; }
    for (i = 0; i < count; i++)
        fprintf(fp, "%d,%s,%s,%.2f,%s,%d,%s,%s\n", v[i].id, v[i].name,
                v[i].category, v[i].price, v[i].status, v[i].seats, v[i].transmission, v[i].fuel);
    fclose(fp);
    remove(VEHICLE_FILE);
    rename("vehicles_temp.csv", VEHICLE_FILE);
}

int loadRentals(struct Rental r[], int max) {
    FILE *fp = fopen(RENTAL_FILE, "r");
    int count = 0;
    if (!fp) return 0;
    while (count < max) {
        char line[1024]; int got;
        if (!fgets(line, sizeof(line), fp)) break;
        got = sscanf(line, "%d,%99[^,],%d,%19[^,],%19[^,],%d,%lf,%29[^,],%19[^,],%19[^,],%39[^,],%29[^,],%lf",
            &r[count].id, r[count].email, &r[count].vehicleId, r[count].start,
            r[count].end, &r[count].days, &r[count].total, r[count].payment,
            r[count].status, r[count].driver, r[count].pickup, r[count].promo, &r[count].discount);
        if (got < 9) continue;
        if (got < 10) strcpy(r[count].driver, "Self-Drive");
        if (got < 11) strcpy(r[count].pickup, "Not set");
        if (got < 12) strcpy(r[count].promo, "None");
        if (got < 13) r[count].discount = 0;
        count++;
    }
    fclose(fp);
    return count;
}

void saveRentals(struct Rental r[], int count) {
    FILE *fp = fopen("rentals_temp.csv", "w");
    int i;
    if (!fp) { printf("Cannot update rental file.\n"); return; }
    for (i = 0; i < count; i++)
        fprintf(fp, "%d,%s,%d,%s,%s,%d,%.2f,%s,%s,%s,%s,%s,%.2f\n",
        r[i].id, r[i].email, r[i].vehicleId, r[i].start, r[i].end,
        r[i].days, r[i].total, r[i].payment, r[i].status, r[i].driver,
        r[i].pickup, r[i].promo, r[i].discount);
    fclose(fp);
    remove(RENTAL_FILE);
    rename("rentals_temp.csv", RENTAL_FILE);
}

double getFine(int rentalId) {
    FILE *fp=fopen(FINE_FILE,"r"); int id; double fine, total=0;
    if(!fp) return 0;
    while(fscanf(fp,"%d,%lf",&id,&fine)==2) if(id==rentalId) total+=fine;
    fclose(fp); return total;
}

void saveFine(int rentalId, double fine) {
    FILE *fp=fopen(FINE_FILE,"a");
    if(fp) { fprintf(fp,"%d,%.2f\n",rentalId,fine); fclose(fp); }
}

int failedAttempts(char email[]) {
    FILE *fp=fopen(LOCK_FILE,"r"); char saved[100]; int n=0;
    if(!fp)return 0;
    while(fscanf(fp,"%99[^,],%d\n",saved,&n)==2) if(sameText(saved,email)){fclose(fp);return n;}
    fclose(fp); return 0;
}

void setFailedAttempts(char email[], int value) {
    FILE *in=fopen(LOCK_FILE,"r"), *out=fopen("locks_temp.csv","w"); char saved[100]; int n,found=0;
    if(!out){if(in)fclose(in);return;}
    if(in){while(fscanf(in,"%99[^,],%d\n",saved,&n)==2){if(sameText(saved,email)){n=value;found=1;} if(n>0)fprintf(out,"%s,%d\n",saved,n);}fclose(in);}
    if(!found && value>0)fprintf(out,"%s,%d\n",email,value);
    fclose(out); remove(LOCK_FILE); rename("locks_temp.csv",LOCK_FILE);
}

