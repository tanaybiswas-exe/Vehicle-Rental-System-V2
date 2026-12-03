#include "vehicle_rental.h"
static const uint32_t shaK[64] = {
  0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
  0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
  0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
  0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
  0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
  0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
  0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
  0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2
};

void passwordInput(char msg[], char value[], int size) {
    int ch, i = 0;
    printf("%s", msg);
#ifdef _WIN32
    while ((ch = _getch()) != '\r' && ch != '\n') {
        if (ch == 8) {
            if (i > 0) { i--; printf("\b \b"); }
        } else if (ch >= 32 && ch <= 126 && i < size - 1) {
            value[i++] = (char)ch;
            printf("*");
        }
    }
#else
    {
        struct termios oldt, newt;
        if (tcgetattr(STDIN_FILENO, &oldt) == 0) {
            newt = oldt;
            newt.c_lflag &= (tcflag_t)~(ECHO);
            tcsetattr(STDIN_FILENO, TCSANOW, &newt);
            while ((ch = getchar()) != EOF && ch != '\n' && ch != '\r') {
                if (ch == 127 || ch == 8) {
                    if (i > 0) { i--; printf("\b \b"); }
                } else if (ch >= 32 && ch <= 126 && i < size - 1) {
                    value[i++] = (char)ch;
                    printf("*");
                }
            }
            tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        } else {
            fgets(value, size, stdin);
            value[strcspn(value, "\n")] = '\0';
            return;
        }
    }
#endif
    value[i] = '\0';
    printf("\n");
}

static uint32_t rr(uint32_t x, int n) { return (x >> n) | (x << (32 - n)); }

static void sha256(const unsigned char *data, size_t len, char out[65]) {
    uint32_t h[8]={0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19};
    unsigned char msg[1024]; size_t total=((len+9+63)/64)*64, off; uint64_t bits=(uint64_t)len*8;
    uint32_t w[64],a,b,c,d,e,f,g,hh,t1,t2; int i;
    if (total > sizeof(msg)) { out[0]='\0'; return; }
    memset(msg,0,total); memcpy(msg,data,len); msg[len]=0x80;
    for(i=0;i<8;i++) msg[total-1-i]=(unsigned char)(bits>>(8*i));
    for(off=0;off<total;off+=64) {
        for(i=0;i<16;i++) w[i]=((uint32_t)msg[off+4*i]<<24)|((uint32_t)msg[off+4*i+1]<<16)|((uint32_t)msg[off+4*i+2]<<8)|msg[off+4*i+3];
        for(i=16;i<64;i++){uint32_t s0=rr(w[i-15],7)^rr(w[i-15],18)^(w[i-15]>>3);uint32_t s1=rr(w[i-2],17)^rr(w[i-2],19)^(w[i-2]>>10);w[i]=w[i-16]+s0+w[i-7]+s1;}
        a=h[0];b=h[1];c=h[2];d=h[3];e=h[4];f=h[5];g=h[6];hh=h[7];
        for(i=0;i<64;i++){uint32_t S1=rr(e,6)^rr(e,11)^rr(e,25),ch=(e&f)^(~e&g),S0=rr(a,2)^rr(a,13)^rr(a,22),maj=(a&b)^(a&c)^(b&c);t1=hh+S1+ch+shaK[i]+w[i];t2=S0+maj;hh=g;g=f;f=e;e=d+t1;d=c;c=b;b=a;a=t1+t2;}
        h[0]+=a;h[1]+=b;h[2]+=c;h[3]+=d;h[4]+=e;h[5]+=f;h[6]+=g;h[7]+=hh;
    }
    for(i=0;i<8;i++) sprintf(out+i*8,"%08x",h[i]);
    out[64]='\0';
}

void hashPassword(char plain[], char stored[], int size) {
    char salt[17], inputText[256], digest[65]; int i;
    static const char hex[]="0123456789abcdef";
    for(i=0;i<16;i++) salt[i]=hex[rand()%16];
    salt[16]='\0';
    snprintf(inputText,sizeof(inputText),"%s%s",salt,plain);
    sha256((unsigned char*)inputText,strlen(inputText),digest);
    snprintf(stored,size,"%s$%s",salt,digest);
}

int passwordMatches(char plain[], char stored[]) {
    char salt[17], inputText[256], digest[65], expected[65];
    if(strlen(stored)<81 || stored[16]!='$') return 0;
    memcpy(salt,stored,16); salt[16]='\0';
    strcpy(expected,stored+17);
    snprintf(inputText,sizeof(inputText),"%s%s",salt,plain);
    sha256((unsigned char*)inputText,strlen(inputText),digest);
    return strcmp(digest,expected)==0;
}

void registration(void) {
    struct User u;
    FILE *fp;
    printf("\n========== USER REGISTRATION ==========\n");
    input("Enter Name: ", u.name, sizeof(u.name));
    input("Enter Email: ", u.email, sizeof(u.email));
    lowerEmail(u.email);
    input("Enter Phone: ", u.phone, sizeof(u.phone));

    if (!u.name[0] || strchr(u.name, ',') || !validEmail(u.email) ||
        !validPhone(u.phone)) {
        printf("Invalid name, email or phone number.\n");
        return;
    }
    if (emailExists(u.email)) {
        printf("Email already registered.\n");
        return;
    }

    passwordInput("Create Password (6+ chars, letter, number, symbol): ",
                  u.password, sizeof(u.password));
    if (!strongPassword(u.password)) {
        printf("Weak password. Example: Rent@123\n");
        return;
    }
    printf("\nChoose a Security Question:\n");
    printf("1. What is your childhood nickname?\n");
    printf("2. What is your best friend's name?\n");
    printf("3. What is the name of your first school?\n");
    printf("4. What is your favourite teacher's name?\n");
    printf("5. What is your favourite food?\n");

    {
        int qChoice = number("Enter your choice (1-5): ");

        if (qChoice == 1)
            strcpy(u.question, "What is your childhood nickname?");
        else if (qChoice == 2)
            strcpy(u.question, "What is your best friend's name?");
        else if (qChoice == 3)
            strcpy(u.question, "What is the name of your first school?");
        else if (qChoice == 4)
            strcpy(u.question, "What is your favourite teacher's name?");
        else if (qChoice == 5)
            strcpy(u.question, "What is your favourite food?");
        else {
            printf("Invalid security question choice. Registration cancelled.\n");
            return;
        }
    }

    input("Enter your Security Answer: ", u.answer, sizeof(u.answer));

    if (!u.answer[0] || strchr(u.answer, ',') || strchr(u.name, ',')) {
        printf("Invalid information. Do not use | character.\n");
        return;
    }

    fp = fopen(USER_FILE, "a");
    if (!fp) { printf("Cannot open users file.\n"); return; }
    {
        char stored[100];
        srand((unsigned int)time(NULL) ^ (unsigned int)clock());
        hashPassword(u.password, stored, sizeof(stored));
        fprintf(fp, "%s,%s,%s,%s,%s,%s\n", u.name, u.email, u.phone,
                stored, u.question, u.answer);
    }
    fclose(fp);
    printf("Registration successful!\n");
}

void resetPassword(char email[]) {
    struct User u[500];
    int count = loadUsers(u, 500), i, found = -1;
    char answer[100], pass[100], confirm[100];

    for (i = 0; i < count; i++)
        if (sameText(u[i].email, email)) { found = i; break; }
    if (found == -1) return;

    printf("Security Question: %s\n", u[found].question);
    input("Enter Security Answer: ", answer, sizeof(answer));
    if (!sameText(answer, u[found].answer)) {
        printf("Wrong answer. Account remains locked.\n");
        return;
    }

    passwordInput("Enter New Password: ", pass, sizeof(pass));
    if (!strongPassword(pass)) {
        printf("Weak password. Password must contain 6+ chars, letter, number and symbol.\n");
        return;
    }
    passwordInput("Confirm New Password: ", confirm, sizeof(confirm));
    if (strcmp(pass, confirm) != 0) {
        printf("Password does not match.\n");
        return;
    }
    hashPassword(pass, u[found].password, sizeof(u[found].password));
    saveUsers(u, count);
    printf("Password reset successful. Account unlocked.\n");
}

void updateProfile(char email[]) {
    struct User u[500];
    int count = loadUsers(u, 500), i, found = -1, choice;
    char current[100], pass[100], confirm[100];

    for (i = 0; i < count; i++)
        if (sameText(u[i].email, email)) { found = i; break; }
    if (found == -1) return;

    printf("\n1. Update Name\n2. Update Phone\n3. Update Password\n");
    choice = number("Choose: ");
    if (choice == 1) {
        input("New Name: ", u[found].name, sizeof(u[found].name));
        if (!u[found].name[0] || strchr(u[found].name, '|')) {
            printf("Invalid name.\n"); return;
        }
    } else if (choice == 2) {
        input("New Phone: ", u[found].phone, sizeof(u[found].phone));
        if (!validPhone(u[found].phone)) { printf("Invalid phone.\n"); return; }
    } else if (choice == 3) {
        passwordInput("Current Password: ", current, sizeof(current));
        if (!passwordMatches(current, u[found].password)) {
            printf("Current password incorrect.\n"); return;
        }
        passwordInput("New Password: ", pass, sizeof(pass));
        if (!strongPassword(pass)) { printf("Weak password.\n"); return; }
        passwordInput("Confirm Password: ", confirm, sizeof(confirm));
        if (strcmp(pass, confirm)) { printf("Password mismatch.\n"); return; }
        hashPassword(pass, u[found].password, sizeof(u[found].password));
    } else { printf("Invalid choice.\n"); return; }

    saveUsers(u, count);
    printf("Profile updated successfully.\n");
}

void login(void) {
    struct User u[500];
    int count = loadUsers(u, 500), i, found = -1, attempt;
    char email[100], pass[100];

    input("Enter Email: ", email, sizeof(email));
    lowerEmail(email);
    for (i = 0; i < count; i++)
        if (sameText(u[i].email, email)) { found = i; break; }
    if (found == -1) { printf("Account not found. Please register.\n"); return; }

    for (attempt = 1; attempt <= 5; attempt++) {
        passwordInput("Enter Password: ", pass, sizeof(pass));
        if (passwordMatches(pass, u[found].password)) {
            printf("Login successful!\n");
            customerDashboard(u[found].email, u[found].name);
            return;
        }
        printf("Wrong password. Attempts remaining: %d\n", 5 - attempt);
    }
    printf("Account locked after 5 wrong attempts.\n");
    resetPassword(u[found].email);
}
