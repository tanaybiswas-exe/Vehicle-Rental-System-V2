#include "vehicle_rental.h"
#include <string.h>
#include <stdlib.h>
void seedVehicles(void){Vehicle a[MAX];int n=loadVehicles(a);if(n)return;Vehicle v[]={ {101,5,1,"Toyota Axio","Sedan", "Automatic","Hybrid","Available","",2500},{102,7,1,"Toyota Noah","SUV","Automatic","Hybrid","Available","",4500},{103,5,1,"Honda Civic","Sedan","Automatic","Petrol","Available","",3500},{104,2,1,"Yamaha FZ","Bike","Manual","Petrol","Available","",900} };memcpy(a,v,sizeof v);saveVehicles(a,4);}
void listVehicles(void){Vehicle a[MAX];int n=loadVehicles(a),i,shown=0;puts("\nID   MODEL                 CATEGORY RATE/DAY STATUS");for(i=0;i<n;i++)if(a[i].active){printf("%-4d %-21s %-8s BDT %-7.0f %s\n",a[i].id,a[i].model,a[i].category,a[i].rate,a[i].status);shown++;}if(!shown)puts("No active vehicles found. Admin must add vehicles first.");}
void browseVehicles(void){
    Vehicle a[MAX],tmp;
    int n=loadVehicles(a),i,j,shown=0,auth;
    char email[EMAIL_LEN];

    puts("\n========== PUBLIC VEHICLE CATALOGUE ==========");
    puts("Available vehicles can be viewed without an account.");
    for(i=0;i<n;i++)
        for(j=i+1;j<n;j++)
            if(a[i].rate>a[j].rate){tmp=a[i];a[i]=a[j];a[j]=tmp;}

    puts("\nID   MODEL                 CATEGORY RATE/DAY STATUS");
    for(i=0;i<n;i++){
        if(a[i].active){
            printf("%-4d %-21s %-8s BDT %-7.0f %s\n",
                   a[i].id,a[i].model,a[i].category,a[i].rate,a[i].status);
            shown++;
        }
    }

    if(!shown) puts("No vehicles found in this category.");
    puts("\nTo view full vehicle details or rent a vehicle, customer login is required.");
    puts("1 Customer Login  2 New Registration  0 Back to Main Menu");
    auth=readInt("Select: ",0,2);
    if(auth==1){
        if(customerLogin(email)) customerMenu(email);
    }else if(auth==2){
        registerUser();
        puts("\nRegistration complete? Please login to continue.");
        if(customerLogin(email)) customerMenu(email);
    }
}
void manageVehicles(void){Vehicle a[MAX];int n=loadVehicles(a),ch,id,i;listVehicles();puts("1 Add  2 Update rate/status  3 Delete  4 Add image path/URL");ch=readInt("Choice: ",1,4);if(ch==1){if(n>=MAX)return;Vehicle*v=&a[n];memset(v,0,sizeof *v);v->id=readInt("Vehicle ID: ",1,99999);readLine("Model: ",v->model,60);readLine("Category (Sedan/SUV/Bike): ",v->category,20);v->rate=readDouble("Daily rate: ",1,1000000);v->seats=readInt("Seats: ",1,20);readLine("Transmission: ",v->transmission,20);readLine("Fuel: ",v->fuel,20);strcpy(v->status,"Available");v->active=1;n++;}else{id=readInt("Vehicle ID: ",1,99999);for(i=0;i<n&&a[i].id!=id;i++);if(i==n){puts("Not found");return;}if(ch==2){a[i].rate=readDouble("New daily rate: ",1,1000000);readLine("Status (Available/Rented/UnderMaintenance): ",a[i].status,24);}if(ch==3)a[i].active=0;if(ch==4)readLine("Image file path or URL: ",a[i].image,160);}saveVehicles(a,n);logAction("Vehicle data changed");}
