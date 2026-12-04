#include "vehicle_rental.h"

void submitReview(char email[]) {
    struct Rental r[1000]; int count=loadRentals(r,1000),id,i,found=-1,rating; char review[300]; FILE *fp;
    myBookings(email); id=number("Enter returned Rental ID to review: ");
    for(i=0;i<count;i++) if(r[i].id==id && sameText(r[i].email,email) && sameText(r[i].status,"Returned")){found=i;break;}
    if(found<0){printf("Only returned rentals can be reviewed.\n");return;}
    { FILE *check=fopen(REVIEW_FILE,"r"); int oldId,oldRating,oldVehicle; char oldEmail[100],oldReview[300];
      if(check){while(fscanf(check,"%d,%99[^,],%d,%d,%299[^\n]\n",&oldId,oldEmail,&oldVehicle,&oldRating,oldReview)==5) if(oldId==id){fclose(check);printf("Review already submitted for this rental.\n");return;} fclose(check);} }
    rating=number("Give rating (1-5): "); if(rating<1||rating>5){printf("Rating must be from 1 to 5.\n");return;}
    input("Write a short review (comma not allowed): ",review,sizeof(review));
    if(!review[0]||strchr(review,',')){printf("Invalid review.\n");return;}
    fp=fopen(REVIEW_FILE,"a"); if(!fp){printf("Cannot save review.\n");return;}
    fprintf(fp,"%d,%s,%d,%d,%s\n",id,email,r[found].vehicleId,rating,review); fclose(fp);
    printf("Thank you! Your review has been saved.\n");
    logAdminAction("Customer submitted a review");
}

void viewReviews(void) {
    FILE *fp=fopen(REVIEW_FILE,"r"); int id,vehicle,rating,found=0; char email[100],review[300];
    if(!fp){printf("No reviews available yet.\n");return;}
    printf("\n========== CUSTOMER REVIEWS ==========\n");
    while(fscanf(fp,"%d,%99[^,],%d,%d,%299[^\n]\n",&id,email,&vehicle,&rating,review)==5){printf("Rental: %d | Vehicle: %d | Customer: %s | Rating: %d/5\nReview: %s\n-----------------------------\n",id,vehicle,email,rating,review);found=1;}
    fclose(fp); if(!found)printf("No reviews available yet.\n");
}

