#ifndef VEHICLE_RENTAL_H
#define VEHICLE_RENTAL_H

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>
#include <stdint.h>

#ifdef _WIN32
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

#define USER_FILE "users.csv"
#define VEHICLE_FILE "vehicles.csv"
#define RENTAL_FILE "rentals.csv"
#define FINE_FILE "fines.csv"
#define REVIEW_FILE "reviews.csv"
#define ACTIVITY_FILE "activity_log.csv"
#define LOCK_FILE "account_locks.csv"
#define IMAGE_FILE "vehicle_images.csv"
#define ADMIN_EMAIL "admin@rental.com"
#define ADMIN_PASSWORD "Admin@123"

#define MAX_USERS 500
#define MAX_VEHICLES 500
#define MAX_RENTALS 2000

struct User {
    char name[100], email[100], phone[20], password[100];
    char question[150], answer[100];
};

struct Vehicle {
    int id, seats;
    char name[100], category[20], status[25], transmission[30], fuel[30];
    double price;
};

struct Rental {
    int id, vehicleId, days;
    char email[100], start[20], end[20], payment[30], status[20];
    char driver[20], pickup[40], promo[30];
    double total, discount;
};

void input(char msg[], char value[], int size);
void passwordInput(char msg[], char value[], int size);
void hashPassword(char plain[], char stored[], int size);
int passwordMatches(char plain[], char stored[]);
int number(char msg[]);
double amount(char msg[]);
int sameText(char a[], char b[]);
int validEmail(char email[]);
int validPhone(char phone[]);
int strongPassword(char pass[]);
void lowerEmail(char email[]);
int loadUsers(struct User u[], int max);
void saveUsers(struct User u[], int count);
int emailExists(char email[]);
void registration(void);
void resetPassword(char email[]);
int loadVehicles(struct Vehicle v[], int max);
void saveVehicles(struct Vehicle v[], int count);
void syncVehicleStatus(int vehicleId);
void createVehicles(void);
void showVehicles(struct Vehicle v[], int count);
void browseVehicles(void);
void availabilityChecker(void);
int dateNumber(char date[]);
int datesOverlap(char start1[], char end1[], char start2[], char end2[]);
int vehicleBookedForDatesExcept(int vehicleId, char start[], char end[], int excludedRentalId);
int vehicleBookedForDates(int vehicleId, char start[], char end[]);
void writeInvoice(struct Rental *r, char customerName[], char vehicleName[]);
void refreshInvoice(int rentalId);
void logAdminAction(char action[]);
double getFine(int rentalId);
void saveFine(int rentalId, double fine);
int loadRentals(struct Rental r[], int max);
void saveRentals(struct Rental r[], int count);
int nextRentalID(void);
void bookVehicle(char email[]);
void myBookings(char email[]);
void returnVehicle(char email[]);
void cancelBooking(char email[]);
void submitReview(char email[]);
void updateProfile(char email[]);
void customerDashboard(char email[], char name[]);
void login(void);
void adminAnalytics(void);
void customerDirectory(void);
void addVehicle(void);
void updateVehicle(void);
void deleteVehicle(void);
void exportCSV(void);
void approveBookings(void);
void monthlyRevenueReport(void);
void viewReviews(void);
void viewActivityLog(void);
int failedAttempts(char email[]);
void setFailedAttempts(char email[], int value);
void viewLockedAccounts(void);
void addVehicleImage(void);
void showVehicleImages(void);
void extendTrip(char email[]);
void gatewayRevenueReport(void);
void adminDashboard(void);
void adminLogin(void);

#endif
