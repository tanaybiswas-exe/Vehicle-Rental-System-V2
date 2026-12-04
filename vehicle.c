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
    fprintf(fp, "1,Toyota Corolla,Sedans,1500,Available,5,Automatic,Petrol\n");
    fprintf(fp, "2,Honda Civic,Sedans,2000,Available,5,Automatic,Petrol\n");
    fprintf(fp, "3,Toyota Axio,Sedans,1200,Available,5,Automatic,Hybrid\n");
    fprintf(fp, "4,Nissan X-Trail,SUVs,3000,Available,7,Automatic,Diesel\n");
    fprintf(fp, "5,Toyota Fortuner,SUVs,3500,Available,7,Automatic,Diesel\n");
    fprintf(fp, "6,Yamaha FZ,Bikes,800,Available,2,Manual,Petrol\n");
    fclose(fp);
}

void showVehicles(struct Vehicle v[], int count) {
    int i;
    printf("\n%-5s %-22s %-12s %-14s %-20s\n",
           "ID", "Vehicle", "Category", "Price/Day", "Status");
    printf("--------------------------------------------------------------------------\n");
    for (i = 0; i < count; i++)
        printf("%-5d %-22s %-12s BDT %-10.2f %-8d %-12s %-12s %-20s\n",
               v[i].id, v[i].name, v[i].category, v[i].price, v[i].seats, v[i].transmission, v[i].fuel, v[i].status);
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
    { char term[100]; input("Search model or enter ALL: ",term,sizeof(term));
      printf("\nAvailable Vehicles:\n");
      for(i=0;i<count;i++) {
        int match=(category==1)||(category==2&&sameText(v[i].category,"Sedans"))||(category==3&&sameText(v[i].category,"SUVs"))||(category==4&&sameText(v[i].category,"Bikes"));
        int freeDates=!dateFilter || !vehicleBookedForDates(v[i].id,start,end);
        if(match && (!term[0] || sameText(term,"ALL") || strstr(v[i].name,term) || atoi(term)==v[i].id) && !sameText(v[i].status,"Under Maintenance") && freeDates &&
           (sameText(v[i].status,"Available") || (dateFilter && sameText(v[i].status,"Rented"))))
            printf("ID: %d | %s | %s | Seats:%d | %s | %s | BDT %.2f/day\n",v[i].id,v[i].name,v[i].category,v[i].seats,v[i].transmission,v[i].fuel,v[i].price);
      }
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

void addVehicleImage(void) {
    int id; char path[240]; FILE *fp;
    id=number("Vehicle ID: ");
    {struct Vehicle v[500];int c=loadVehicles(v,500),i,ok=0;for(i=0;i<c;i++)if(v[i].id==id)ok=1;if(!ok){printf("Vehicle not found.\n");return;}}
    input("Image file path or URL: ",path,sizeof(path)); if(!path[0]||strchr(path,',')){printf("Invalid path.\n");return;}
    fp=fopen(IMAGE_FILE,"a"); if(!fp){printf("Cannot open image file.\n");return;}
    fprintf(fp,"%d,%s\n",id,path);fclose(fp);logAdminAction("Added vehicle image path");printf("Image path saved. Terminal displays the path; it does not render a photo gallery.\n");
}

void showVehicleImages(void) {
    int id,found=0,saved; char path[240]; FILE *fp;
    id=number("Vehicle ID: "); fp=fopen(IMAGE_FILE,"r"); if(!fp){printf("No vehicle images saved.\n");return;}
    printf("Image paths for vehicle %d:\n",id); while(fscanf(fp,"%d,%239[^\n]\n",&saved,path)==2)if(saved==id){printf("- %s\n",path);found=1;} fclose(fp);if(!found)printf("No images found.\n");
}

