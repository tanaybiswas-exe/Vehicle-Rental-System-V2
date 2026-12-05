#include "vehicle_rental.h"
#include <string.h>
void adminLogin(void){
    char e[80],p[80],savedEmail[80],savedPass[80];
    FILE *f;
    readLine("Admin email: ",e,sizeof e);
    readLine("Admin password: ",p,sizeof p);
    f=fopen(ADMIN_FILE,"r");
    if(f && fscanf(f,"%79[^,],%79[^\n]",savedEmail,savedPass)==2 && !strcmp(e,savedEmail) && !strcmp(p,savedPass)){
        fclose(f); puts("Admin login successful"); logAction("Admin login"); adminMenu(); return;
    }
    if(f) fclose(f);
    puts("Invalid admin credentials");
}
void adminMenu(void){int c;for(;;){puts("\nADMIN DASHBOARD\n1 Vehicle management\n2 Booking approvals / returns / fines\n3 Reports and CSV export\n4 Customer directory\n5 Reviews\n6 Activity log\n0 Logout");c=readInt("Choice: ",0,6);if(!c)return;if(c==1)manageVehicles();if(c==2)manageBookings();if(c==3)reportsMenu();if(c==4){User a[MAX];int n=loadUsers(a),i;for(i=0;i<n;i++)printf("%s | %s | %s | %s\n",a[i].name,a[i].email,a[i].phone,a[i].locked?"LOCKED":"Active");}if(c==5)showReviews();if(c==6){FILE*f=fopen(LOG_FILE,"r");char b[300];if(f){while(fgets(b,sizeof b,f))fputs(b,stdout);fclose(f);}else puts("No activity yet");}}}
