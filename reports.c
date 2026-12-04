#include "vehicle_rental.h"

void exportCSV(void) {
    struct Rental r[1000];
    int count = loadRentals(r, 1000), i;
    FILE *fp = fopen("rentals_report.csv", "w");
    if (!fp) { printf("Cannot create CSV file.\n"); return; }
    fprintf(fp, "Rental ID,Customer Email,Vehicle ID,Start Date,End Date,Days,Total BDT,Late Fine,Payment,Status,Driver,Pickup,Promo,Discount\n");
    for (i = 0; i < count; i++)
        fprintf(fp, "%d,%s,%d,%s,%s,%d,%.2f,%.2f,%s,%s,%s,%s,%s,%.2f\n",
            r[i].id, r[i].email, r[i].vehicleId, r[i].start, r[i].end,
            r[i].days, r[i].total, getFine(r[i].id), r[i].payment, r[i].status,
            r[i].driver, r[i].pickup, r[i].promo, r[i].discount);
    fclose(fp);
    printf("Report saved as rentals_report.csv\n");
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

void gatewayRevenueReport(void) {
    struct Rental r[1000];int n=loadRentals(r,1000),i;double bk=0,ng=0,cc=0,cod=0;
    for(i=0;i<n;i++)if(sameText(r[i].status,"Active")||sameText(r[i].status,"Returned")){if(sameText(r[i].payment,"bKash"))bk+=r[i].total;else if(sameText(r[i].payment,"Nagad"))ng+=r[i].total;else if(sameText(r[i].payment,"Credit Card"))cc+=r[i].total;else cod+=r[i].total;}
    printf("\nGateway revenue (approved/returned rentals):\nbKash: BDT %.2f\nNagad: BDT %.2f\nCredit Card: BDT %.2f\nCOD: BDT %.2f\n",bk,ng,cc,cod);
}

