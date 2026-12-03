#include "vehicle_rental.h"

int dateNumber(char date[]) {
    int y, m, d;
    struct tm t;
    time_t result;
    if (sscanf(date, "%d-%d-%d", &y, &m, &d) != 3) return -1;
    memset(&t, 0, sizeof(t));
    t.tm_year = y - 1900; t.tm_mon = m - 1; t.tm_mday = d;
    t.tm_isdst = -1;
    result = mktime(&t);
    if (result == (time_t)-1 || t.tm_year != y - 1900 ||
        t.tm_mon != m - 1 || t.tm_mday != d) return -1;
    return (int)(result / 86400);
}

int datesOverlap(char start1[], char end1[], char start2[], char end2[]) {
    int a=dateNumber(start1), b=dateNumber(end1), c=dateNumber(start2), d=dateNumber(end2);
    return a>=0 && b>=0 && c>=0 && d>=0 && a<=d && c<=b;
}

int vehicleBookedForDatesExcept(int vehicleId, char start[], char end[], int excludedRentalId) {
    struct Rental r[1000]; int count=loadRentals(r,1000), i;
    for(i=0;i<count;i++) {
        if(r[i].id!=excludedRentalId && r[i].vehicleId==vehicleId &&
           (sameText(r[i].status,"Pending") || sameText(r[i].status,"Active")) &&
           datesOverlap(start,end,r[i].start,r[i].end)) return 1;
    }
    return 0;
}

int vehicleBookedForDates(int vehicleId, char start[], char end[]) {
    return vehicleBookedForDatesExcept(vehicleId,start,end,-1);
}

void writeInvoice(struct Rental *r, char customerName[], char vehicleName[]) {
    char filename[64]; FILE *fp;
    snprintf(filename,sizeof(filename),"invoice_%d.txt",r->id);
    fp=fopen(filename,"w");
    if(!fp) { printf("Could not create invoice file.\n"); return; }
    fprintf(fp,"========== VEHICLE RENTAL INVOICE ==========\n");
    fprintf(fp,"Rental ID: %d\nCustomer: %s\nEmail: %s\nVehicle: %s (ID %d)\n",r->id,customerName,r->email,vehicleName,r->vehicleId);
    fprintf(fp,"Start Date: %s\nEnd Date: %s\nDays: %d\nRental Total: BDT %.2f\nLate Fine: BDT %.2f\nGrand Total: BDT %.2f\nPayment: %s\nBooking Status: %s\n",r->start,r->end,r->days,r->total,getFine(r->id),r->total+getFine(r->id),r->payment,r->status);
    fprintf(fp,"============================================\n"); fclose(fp);
    printf("Invoice saved as %s\n",filename);
}

void refreshInvoice(int rentalId) {
    struct Rental r[1000]; struct User u[500]; struct Vehicle v[500];
    int rc=loadRentals(r,1000),uc=loadUsers(u,500),vc=loadVehicles(v,500),i,j,ri=-1; char customer[100]="Customer",vehicle[100]="Vehicle";
    for(i=0;i<rc;i++) if(r[i].id==rentalId){ri=i;break;}
    if(ri<0)return;
    for(i=0;i<uc;i++) if(sameText(u[i].email,r[ri].email)){strcpy(customer,u[i].name);break;}
    for(j=0;j<vc;j++) if(v[j].id==r[ri].vehicleId){strcpy(vehicle,v[j].name);break;}
    writeInvoice(&r[ri],customer,vehicle);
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

int nextRentalID(void) {
    struct Rental r[1000];
    int count = loadRentals(r, 1000), i, id = 1000;
    for (i = 0; i < count; i++) if (r[i].id > id) id = r[i].id;
    return id + 1;
}

void bookVehicle(char email[]) {
    struct Vehicle v[500]; struct Rental r; struct User users[500];
    int count=loadVehicles(v,500), id,i,found=-1,first,last,uc; char paymentChoice[10],customer[100]="Customer";
    showVehicles(v,count); id=number("Enter Vehicle ID to book: ");
    for(i=0;i<count;i++) if(v[i].id==id){found=i;break;}
    if(found==-1 || sameText(v[found].status,"Under Maintenance")){printf("Vehicle not found or under maintenance.\n");return;}
    input("Start Date (YYYY-MM-DD): ",r.start,sizeof(r.start)); input("End Date (YYYY-MM-DD): ",r.end,sizeof(r.end));
    first=dateNumber(r.start); last=dateNumber(r.end);
    if(first<0 || last<first){printf("Invalid dates.\n");return;}
    { time_t now=time(NULL); struct tm *today=localtime(&now); char todayText[20];
      if(today){strftime(todayText,sizeof(todayText),"%Y-%m-%d",today); if(dateNumber(r.start)<dateNumber(todayText)){printf("Start date cannot be in the past.\n");return;}} }
    if(vehicleBookedForDates(id,r.start,r.end)){printf("Sorry! This vehicle is already booked for overlapping dates.\n");return;}
    r.days=last-first+1; r.total=r.days*v[found].price;
    printf("\nTotal Days: %d\nTotal Payable: BDT %.2f\n",r.days,r.total);
    printf("1. bKash\n2. Nagad\n3. Credit Card\n4. Cash on Delivery (COD)\n");
    input("Select Payment Method: ",paymentChoice,sizeof(paymentChoice));
    if(!strcmp(paymentChoice,"1"))strcpy(r.payment,"bKash"); else if(!strcmp(paymentChoice,"2"))strcpy(r.payment,"Nagad");
    else if(!strcmp(paymentChoice,"3"))strcpy(r.payment,"Credit Card"); else if(!strcmp(paymentChoice,"4"))strcpy(r.payment,"COD");
    else {printf("Invalid payment method.\n");return;}
    printf("%s payment simulation completed.\n",r.payment);
    r.id=nextRentalID(); r.vehicleId=id; strcpy(r.email,email); strcpy(r.status,"Pending");
    { FILE *fp=fopen(RENTAL_FILE,"a"); if(!fp){printf("Cannot save booking.\n");return;}
      fprintf(fp,"%d,%s,%d,%s,%s,%d,%.2f,%s,%s\n",r.id,r.email,r.vehicleId,r.start,r.end,r.days,r.total,r.payment,r.status); fclose(fp); }
    uc=loadUsers(users,500); for(i=0;i<uc;i++) if(sameText(users[i].email,email)){strcpy(customer,users[i].name);break;}
    writeInvoice(&r,customer,v[found].name);
    printf("Booking request submitted! Rental ID: %d. Waiting for admin approval.\n",r.id);
}

void myBookings(char email[]) {
    struct Rental r[1000];
    int count = loadRentals(r, 1000), i, found = 0;
    printf("\n========== MY BOOKINGS ==========\n");
    for (i = 0; i < count; i++)
        if (sameText(r[i].email, email)) {
            printf("Rental ID: %d | Vehicle ID: %d | %s to %s | %d days\n",
                r[i].id, r[i].vehicleId, r[i].start, r[i].end, r[i].days);
            printf("Total: BDT %.2f | Fine: BDT %.2f | Payment: %s | Status: %s\n",
                r[i].total, getFine(r[i].id), r[i].payment, r[i].status);
            found = 1;
        }
    if (!found) printf("No booking history found.\n");
}

void returnVehicle(char email[]) {
    struct Rental r[1000]; struct Vehicle v[500]; int rc=loadRentals(r,1000),vc=loadVehicles(v,500);
    int id,i,j,ri=-1,vi=-1,actual,expected; char returnDate[20]; double fine=0,rate=0;
    myBookings(email); id=number("Enter active Rental ID to return: ");
    for(i=0;i<rc;i++) if(r[i].id==id && sameText(r[i].email,email) && sameText(r[i].status,"Active")){ri=i;break;}
    if(ri<0){printf("Active approved booking not found.\n");return;}
    input("Actual Return Date (YYYY-MM-DD): ",returnDate,sizeof(returnDate)); actual=dateNumber(returnDate); expected=dateNumber(r[ri].end);
    if(actual<0 || expected<0 || actual<dateNumber(r[ri].start)){printf("Invalid return date.\n");return;}
    for(j=0;j<vc;j++) if(v[j].id==r[ri].vehicleId){vi=j;rate=v[j].price;break;}
    if(actual>expected){fine=(actual-expected)*(r[ri].days>0 ? r[ri].total/r[ri].days : rate)*0.5; saveFine(id,fine); printf("Late return: %d day(s). Fine: BDT %.2f (50%% daily surcharge).\n",actual-expected,fine);}
    strcpy(r[ri].status,"Returned"); saveRentals(r,rc); refreshInvoice(r[ri].id);
    if(vi>=0) syncVehicleStatus(r[ri].vehicleId);
    printf("Vehicle returned successfully. Total fine: BDT %.2f\n",fine);
}

void cancelBooking(char email[]) {
    struct Rental r[1000]; struct Vehicle v[500]; int rc=loadRentals(r,1000),vc=loadVehicles(v,500),id,i,j,found=-1,vi=-1;
    char todayText[20]=""; time_t now=time(NULL); struct tm *today=localtime(&now);
    if(today) strftime(todayText,sizeof(todayText),"%Y-%m-%d",today);
    myBookings(email); id=number("Enter Rental ID to cancel: ");
    for(i=0;i<rc;i++) if(r[i].id==id && sameText(r[i].email,email) &&
        (sameText(r[i].status,"Pending") || (sameText(r[i].status,"Active") && dateNumber(r[i].start)>=dateNumber(todayText)))) {found=i;break;}
    if(found<0){printf("Booking cannot be cancelled. Only pending or not-yet-started bookings can be cancelled.\n");return;}
    strcpy(r[found].status,"Cancelled"); saveRentals(r,rc); refreshInvoice(r[found].id);
    for(j=0;j<vc;j++) if(v[j].id==r[found].vehicleId){vi=j;break;}
    if(vi>=0 && sameText(v[vi].status,"Rented")) syncVehicleStatus(r[found].vehicleId);
    printf("Booking cancelled successfully.\n");
}

void submitReview(char email[]) {
    struct Rental r[1000]; int count=loadRentals(r,1000),id,i,found=-1,rating; char review[300]; FILE *fp;
    myBookings(email); id=number("Enter returned Rental ID to review: ");
    for(i=0;i<count;i++) if(r[i].id==id && sameText(r[i].email,email) && sameText(r[i].status,"Returned")){found=i;break;}
    if(found<0){printf("Only returned rentals can be reviewed.\n");return;}
    { FILE *check=fopen(REVIEW_FILE,"r"); int oldId,oldRating,oldVehicle; char oldEmail[100],oldReview[300];
      if(check){while(fscanf(check,"%d,%99[^,],%d,%d,%299[^\n]\n",&oldId,oldEmail,&oldVehicle,&oldRating,oldReview)==5) if(oldId==id){fclose(check);printf("Review already submitted for this rental.\n");return;} fclose(check);} }
    rating=number("Give rating (1-5): "); if(rating<1||rating>5){printf("Rating must be from 1 to 5.\n");return;}
    input("Write a short review (comma not allowed): ",review,sizeof(review));
    if(!review[0]||strchr(review,',')){printf("Invalid review.\n");return;}
    fp=fopen(REVIEW_FILE,"a"); if(!fp){printf("Cannot save review.\n");return;}
    fprintf(fp,"%d,%s,%d,%d,%s\n",id,email,r[found].vehicleId,rating,review); fclose(fp);
    printf("Thank you! Your review has been saved.\n");
}
