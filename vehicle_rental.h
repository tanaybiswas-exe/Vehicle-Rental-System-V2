#ifndef VEHICLE_RENTAL_H
#define VEHICLE_RENTAL_H
#include <stdio.h>
#define MAX 200
#define NAME_LEN 60
#define EMAIL_LEN 80
#define PASS_LEN 120
#define ADMIN_EMAIL "admin@rental.com"
#define ADMIN_PASS "Admin@123"
#define USER_FILE "users.csv"
#define VEHICLE_FILE "vehicles.csv"
#define RENTAL_FILE "rentals.csv"
#define REVIEW_FILE "reviews.csv"
#define LOG_FILE "activity_log.csv"
#define INVOICE_FILE "invoices.csv"
#define ADMIN_FILE "admin.csv"

typedef struct { char name[NAME_LEN], phone[20], email[EMAIL_LEN], passHash[PASS_LEN], question[120], answer[80]; int attempts, locked; } User;
typedef struct { int id, seats, active; char model[60], category[20], transmission[20], fuel[20], status[24], image[160]; double rate; } Vehicle;
typedef struct { int id, userId, vehicleId, days, active, approved, returned; char email[EMAIL_LEN], start[16], end[16], method[20], drive[20], pickup[40], promo[24]; double total, fine; } Rental;
void initializeCsvFiles(void);
void readLine(const char*,char*,int); int readInt(const char*,int,int); double readDouble(const char*,double,double); void logAction(const char*);
void hashPassword(const char*,char*); int verifyPassword(const char*,const char*); void hashSecurityAnswer(const char*,char*); void readPassword(const char*,char*,int);
int loadUsers(User[]); void saveUsers(User[],int); int loadVehicles(Vehicle[]); void saveVehicles(Vehicle[],int); int loadRentals(Rental[]); void saveRentals(Rental[],int);
void registerUser(void); int customerLogin(char*); void customerMenu(const char*); void updateProfile(const char*); void adminLogin(void); void adminMenu(void);
void seedVehicles(void); void listVehicles(void); void manageVehicles(void); void browseVehicles(void);
void bookingMenu(const char*); void myBookings(const char*); void manageBookings(void); void reviewMenu(const char*); void showReviews(void); void reportsMenu(void);
int dateValid(const char*); int dateDays(const char*,const char*);
#endif
