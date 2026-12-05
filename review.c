#include "vehicle_rental.h"
#include <string.h>
void reviewMenu(const char*email){Rental r[MAX];int n=loadRentals(r),i,ok=0;char msg[180];int id,stars;for(i=0;i<n;i++)if(!strcmp(r[i].email,email)&&r[i].returned)ok=1;if(!ok){puts("You can review after a completed return.");return;}id=readInt("Booking ID: ",1,999999);stars=readInt("Rating (1-5): ",1,5);readLine("Review (avoid commas): ",msg,sizeof msg);FILE*f=fopen(REVIEW_FILE,"a");if(f){fprintf(f,"%s,%d,%d,%s\n",email,id,stars,msg);fclose(f);puts("Review saved.");}}
void showReviews(void){FILE*f=fopen(REVIEW_FILE,"r");char line[300];if(!f){puts("No reviews yet");return;}while(fgets(line,sizeof line,f))fputs(line,stdout);fclose(f);}
