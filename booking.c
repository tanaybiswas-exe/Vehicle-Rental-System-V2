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
    fprintf(fp,"Start Date: %s\nEnd Date: %s\nDays: %d\nDriver: %s\nPickup: %s\nPromo: %s (Discount BDT %.2f)\nRental Total: BDT %.2f\nLate Fine: BDT %.2f\nGrand Total: BDT %.2f\nPayment: %s\nBooking Status: %s\n",r->start,r->end,r->days,r->driver,r->pickup,r->promo,r->discount,r->total,getFine(r->id),r->total+getFine(r->id),r->payment,r->status);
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

void logAdminAction(char action[]) {
    FILE *fp=fopen(ACTIVITY_FILE,"a");
    if(fp) { time_t now=time(NULL); struct tm *t=localtime(&now); char stamp[40]="Unknown";
        if(t) strftime(stamp,sizeof(stamp),"%Y-%m-%d %H:%M:%S",t);
        fprintf(fp,"%s,%s\n",stamp,action); fclose(fp); }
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
    r.days=last-first+1;
    printf("\nDriver Option: 1. Self-Drive  2. With Driver (+BDT 800/day)\n");
    if(number("Choose driver option: ")==2) { strcpy(r.driver,"With Driver"); r.total=r.days*(v[found].price+800.0); }
    else { strcpy(r.driver,"Self-Drive"); r.total=r.days*v[found].price; }
    printf("Pickup Location: 1.Ashulia 2.Dhanmondi 3.Uttara 4.Gulshan 5.Airport\n");
    { int p=number("Choose pickup location: ");
      if(p==1)strcpy(r.pickup,"Ashulia"); else if(p==2)strcpy(r.pickup,"Dhanmondi");
      else if(p==3)strcpy(r.pickup,"Uttara"); else if(p==4)strcpy(r.pickup,"Gulshan");
      else if(p==5)strcpy(r.pickup,"Airport"); else {printf("Invalid pickup location.\n");return;} }
    strcpy(r.promo,"None"); r.discount=0;
    { char code[30]; input("Promo Code (Enter NONE to skip): ",code,sizeof(code));
      if(sameText(code,"CHAKA10")){strcpy(r.promo,"CHAKA10");r.discount=r.total*0.10;}
      else if(sameText(code,"FIRST500")){strcpy(r.promo,"FIRST500");r.discount=(r.total<500?r.total:500);}
      else if(!sameText(code,"NONE") && code[0]) printf("Invalid promo code. No discount applied.\n");
      r.total-=r.discount; }
    printf("\nTotal Days: %d | Driver: %s | Pickup: %s\nDiscount: BDT %.2f\nTotal Payable: BDT %.2f\n",r.days,r.driver,r.pickup,r.discount,r.total);
    printf("1. bKash\n2. Nagad\n3. Credit Card\n4. Cash on Delivery (COD)\n");
    input("Select Payment Method: ",paymentChoice,sizeof(paymentChoice));
    if(!strcmp(paymentChoice,"1"))strcpy(r.payment,"bKash"); else if(!strcmp(paymentChoice,"2"))strcpy(r.payment,"Nagad");
    else if(!strcmp(paymentChoice,"3"))strcpy(r.payment,"Credit Card"); else if(!strcmp(paymentChoice,"4"))strcpy(r.payment,"COD");
    else {printf("Invalid payment method.\n");return;}
    printf("%s payment simulation completed.\n",r.payment);
    r.id=nextRentalID(); r.vehicleId=id; strcpy(r.email,email); strcpy(r.status,"Pending");
    { FILE *fp=fopen(RENTAL_FILE,"a"); if(!fp){printf("Cannot save booking.\n");return;}
      fprintf(fp,"%d,%s,%d,%s,%s,%d,%.2f,%s,%s,%s,%s,%s,%.2f\n",r.id,r.email,r.vehicleId,r.start,r.end,r.days,r.total,r.payment,r.status,r.driver,r.pickup,r.promo,r.discount); fclose(fp); }
    uc=loadUsers(users,500); for(i=0;i<uc;i++) if(sameText(users[i].email,email)){strcpy(customer,users[i].name);break;}
    writeInvoice(&r,customer,v[found].name);
    printf("Booking request submitted! Rental ID: %d. Waiting for admin approval.\n",r.id);
    logAdminAction("Customer submitted a booking request");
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
    logAdminAction("Vehicle returned by customer");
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
    logAdminAction("Customer cancelled a booking");
}

void extendTrip(char email[]) {
    struct Rental r[1000]; struct Vehicle v[500]; int rc=loadRentals(r,1000),vc=loadVehicles(v,500),id,i,j,ri=-1,vi=-1,oldEnd,newEnd,extra; char newDate[20]; double rate=0,extraFare;
    myBookings(email); id=number("Active Rental ID to extend: ");
    for(i=0;i<rc;i++)if(r[i].id==id&&sameText(r[i].email,email)&&sameText(r[i].status,"Active")){ri=i;break;}
    if(ri<0){printf("Active rental not found.\n");return;}
    input("New End Date (YYYY-MM-DD): ",newDate,sizeof(newDate)); oldEnd=dateNumber(r[ri].end);newEnd=dateNumber(newDate);
    if(newEnd<=oldEnd){printf("New end date must be later than current end date.\n");return;}
    if(vehicleBookedForDatesExcept(r[ri].vehicleId,r[ri].end,newDate,r[ri].id)){printf("Extension conflicts with another booking.\n");return;}
    for(j=0;j<vc;j++)if(v[j].id==r[ri].vehicleId){vi=j;rate=v[j].price;break;}
    if(vi<0)return;
    extra=newEnd-oldEnd; extraFare=extra*(rate+(sameText(r[ri].driver,"With Driver")?800.0:0));
    r[ri].total+=extraFare;r[ri].days+=extra;strcpy(r[ri].end,newDate);saveRentals(r,rc);refreshInvoice(r[ri].id);
    printf("Trip extended by %d day(s). Extra fare: BDT %.2f. Updated total: BDT %.2f\n",extra,extraFare,r[ri].total);logAdminAction("Customer extended a trip");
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

