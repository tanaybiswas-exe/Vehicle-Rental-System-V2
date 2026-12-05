#include "vehicle_rental.h"
#include <string.h>
#include <stdlib.h>
int loadUsers(User a[]){
    FILE *f=fopen(USER_FILE,"r");
    char line[600];
    int n=0;
    if(!f) return 0;
    while(n<MAX && fgets(line,sizeof line,f)){
        size_t len=strlen(line);
        while(len && (line[len-1]=='\n' || line[len-1]=='\r')) line[--len]='\0';
        if(!len || !strchr(line,',')) continue;
        if(sscanf(line,"%59[^,],%19[^,],%79[^,],%119[^,],%119[^,],%79[^,],%d,%d",
                  a[n].name,a[n].phone,a[n].email,a[n].passHash,a[n].question,
                  a[n].answer,&a[n].attempts,&a[n].locked)==8) n++;
    }
    fclose(f);
    return n;
}
void saveUsers(User a[],int n){FILE*f=fopen(USER_FILE,"w");int i;if(!f)return;for(i=0;i<n;i++)fprintf(f,"%s,%s,%s,%s,%s,%s,%d,%d\n",a[i].name,a[i].phone,a[i].email,a[i].passHash,a[i].question,a[i].answer,a[i].attempts,a[i].locked);fclose(f);}
int loadVehicles(Vehicle a[]){
    FILE *f=fopen(VEHICLE_FILE,"r");
    char line[512];
    int n=0;
    if(!f) return 0;
    while(n<MAX && fgets(line,sizeof line,f)){
        char *p1, *p2;
        int commas=0;
        size_t len=strlen(line);
        if(len && line[len-1]=='\n') line[len-1]='\0';
        /* Older records may have an empty image field: ...,Status,,1 */
        for(p1=line; *p1; p1++){
            if(*p1==','){
                commas++;
                if(commas==8){
                    if(p1[1]==','){
                        size_t remain=strlen(p1+1);
                        memmove(p1+2,p1+1,remain+1);
                        p1[1]='-';
                    }
                    break;
                }
            }
        }
        p2=strchr(line,'\0');
        (void)p2;
        if(sscanf(line,"%d,%59[^,],%19[^,],%lf,%d,%19[^,],%19[^,],%23[^,],%159[^,],%d",
                  &a[n].id,a[n].model,a[n].category,&a[n].rate,&a[n].seats,
                  a[n].transmission,a[n].fuel,a[n].status,a[n].image,&a[n].active)==10){
            n++;
        }
    }
    fclose(f);
    return n;
}
void saveVehicles(Vehicle a[],int n){FILE*f=fopen(VEHICLE_FILE,"w");int i;if(!f)return;for(i=0;i<n;i++)fprintf(f,"%d,%s,%s,%.2f,%d,%s,%s,%s,%s,%d\n",a[i].id,a[i].model,a[i].category,a[i].rate,a[i].seats,a[i].transmission,a[i].fuel,a[i].status,a[i].image[0]?a[i].image:"-",a[i].active);fclose(f);}
int loadRentals(Rental a[]){FILE*f=fopen(RENTAL_FILE,"r");int n=0;if(!f)return 0;while(n<MAX&&fscanf(f,"%d,%d,%d,%d,%d,%d,%d,%79[^,],%15[^,],%15[^,],%19[^,],%19[^,],%39[^,],%23[^,],%lf,%lf\n",&a[n].id,&a[n].userId,&a[n].vehicleId,&a[n].days,&a[n].active,&a[n].approved,&a[n].returned,a[n].email,a[n].start,a[n].end,a[n].method,a[n].drive,a[n].pickup,a[n].promo,&a[n].total,&a[n].fine)==16)n++;fclose(f);return n;}
void saveRentals(Rental a[],int n){FILE*f=fopen(RENTAL_FILE,"w");int i;if(!f)return;for(i=0;i<n;i++)fprintf(f,"%d,%d,%d,%d,%d,%d,%d,%s,%s,%s,%s,%s,%s,%s,%.2f,%.2f\n",a[i].id,a[i].userId,a[i].vehicleId,a[i].days,a[i].active,a[i].approved,a[i].returned,a[i].email,a[i].start,a[i].end,a[i].method,a[i].drive,a[i].pickup,a[i].promo,a[i].total,a[i].fine);fclose(f);}
