VEHICLE RENTAL SYSTEM - MODULAR C PROJECT

Open Code::Blocks -> Create Empty Project -> add all .c files and vehicle_rental.h.
Set working directory to project folder (Data files are created in current working directory).
Compile all C files together. GCC command:
gcc main.c user.c vehicle.c booking.c admin.c database.c -o vehicle_rental

Admin demo credentials: admin@rental.com / Admin@123
The project is an academic console demo. Payment is simulated; password hashing is a compact SHA-256 implementation, not production password-KDF security.

This modularized source preserves the functions/features present in the prior enhanced single-file source. It does not implement GUI image carousel/Base64 upload or every newer requested feature (driver/pickup/promos/gateway breakdown) yet; terminal stores/prints simple text only.
