#include "vehicle_rental.h"
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
void readLine(const char *p,char *b,int n){ printf("%s",p); if(fgets(b,n,stdin)){ size_t l=strlen(b); if(l&&b[l-1]=='\n') b[l-1]=0; else {int c;while((c=getchar())!='\n'&&c!=EOF){}} } }
int readInt(const char*p,int lo,int hi){char b[80],*e;long v;for(;;){readLine(p,b,sizeof b);v=strtol(b,&e,10);if(e!=b&&!*e&&v>=lo&&v<=hi)return(int)v;puts("Invalid number. Try again.");}}
double readDouble(const char*p,double lo,double hi){char b[80],*e;double v;for(;;){readLine(p,b,sizeof b);v=strtod(b,&e);if(e!=b&&!*e&&v>=lo&&v<=hi)return v;puts("Invalid amount. Try again.");}}
void initializeCsvFiles(void){
    FILE *f;
    f=fopen(USER_FILE,"a"); if(f) fclose(f);
    f=fopen(VEHICLE_FILE,"a"); if(f) fclose(f);
    f=fopen(RENTAL_FILE,"a"); if(f) fclose(f);
    f=fopen(REVIEW_FILE,"a"); if(f) fclose(f);
    f=fopen(INVOICE_FILE,"a"); if(f) fclose(f);
    f=fopen(LOG_FILE,"a"); if(f) fclose(f);
    f=fopen("rentals_report.csv","a"); if(f) fclose(f);
    f=fopen("monthly_report.csv","a"); if(f) fclose(f);
    f=fopen(ADMIN_FILE,"r");
    if(!f){
        f=fopen(ADMIN_FILE,"w");
        if(f){fprintf(f,"%s,%s\n",ADMIN_EMAIL,ADMIN_PASS);fclose(f);}
    }else fclose(f);
}
void logAction(const char*s){FILE*f=fopen(LOG_FILE,"a");if(f){time_t t=time(NULL);struct tm *tmv=localtime(&t);char stamp[32];if(tmv)strftime(stamp,sizeof stamp,"%Y-%m-%d %H:%M:%S",tmv);else strcpy(stamp,"unknown");fprintf(f,"%s,%s\n",stamp,s);fclose(f);}}
int dateValid(const char*s){int y,m,d;if(strlen(s)!=10||s[4]!='-'||s[7]!='-')return 0;if(sscanf(s,"%4d-%2d-%2d",&y,&m,&d)!=3)return 0;if(y<2020||m<1||m>12||d<1||d>31)return 0;return 1;}
int dateDays(const char*a,const char*b){struct tm x={0},y={0};time_t tx,ty;if(!dateValid(a)||!dateValid(b))return -1;sscanf(a,"%d-%d-%d",&x.tm_year,&x.tm_mon,&x.tm_mday);sscanf(b,"%d-%d-%d",&y.tm_year,&y.tm_mon,&y.tm_mday);x.tm_year-=1900;y.tm_year-=1900;x.tm_mon--;y.tm_mon--;tx=mktime(&x);ty=mktime(&y);return (int)(difftime(ty,tx)/86400)+1;}
