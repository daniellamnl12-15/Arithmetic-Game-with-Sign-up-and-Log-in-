//Project 1 by Daniella C. Manalo BSCS 1D
#include <stdio.h>
#include <stdlib.h>     // for system(), rand(), srand(), exit()
#include <string.h>     // for strcpy(), strcmp()
#include <time.h>       // for time() used in randomizer seed
#define MAX 10

// -------------------- STRUCTURE --------------------
// Parti structure stores user information and scores per operation
typedef struct Parti{
    char usern[50];     // username
    char pw[20];        // password
    int add, subt, multi, divi; // scores per operation
}Parti;

// Global array of users
Parti x[MAX];

// -1 means no users yet
int last=-1;

// Function prototypes (declarations)
void addition(int score, int cuser);
void subtraction(int score, int cuser);
void multiplication(int score, int cuser);
void division(int score, int cuser);
int locate(char usern[]);
int isfull();
void overallLB(int lead);
void savetoFile();
void retrievefromFile();

int main (){

    // Load saved records from file before starting the program
    retrievefromFile();

    int ch, choice, i = 10; // i=10 is the number of questions per game
    char repeat;
    char unm[50];
    char pass[20];
    int player = -1; // stores current logged-in user index

    // Randomizer seed so questions will change every run
    srand(time(NULL));

    // -------------------- INTRO DISPLAY --------------------
    system("cls");
    printf("====== WELCOME TO ARITHMETIC GAME ======\n");
    printf("============== + - * / =================\n");
    printf("\nPress any key to start");
    getchar();
    system("cls");

    // -------------------- LOGIN / REGISTER MENU --------------------
    printf("------------------------------------------\n");
    printf("|          Log-in / Register             | \n");
    printf("|            1         2                 | \n");
    printf("------------------------------------------\n");
    printf("Enter your choice: ");
    scanf("%d", &ch);

    switch(ch){

    // -------------------- LOGIN --------------------
    case 1:
        printf("Enter your username: ");
        scanf(" %[^\n]", unm); // reads full name including spaces
        printf("Enter your password: ");
        scanf(" %s", pass);

        // locate checks if username exists in array
        player = locate(unm);

        if(player == -1){
            printf("\nUser not found! Please register first.\n");
            system("pause");
            return main(); // restart program
        }

        // strcmp compares password input with stored password
        if(strcmp(x[player].pw, pass) != 0){
            printf("Wrong password!\n");
            system("pause");
            return main();
        }
        else{
            printf("\nWelcome back %s!\n", unm);
            system("pause");
        }
        break;

    // -------------------- REGISTER --------------------
    case 2:
        printf("Create your username: ");
        scanf(" %[^\n]", unm);
        printf("Create your password: ");
        scanf(" %s", pass);

        // prevent duplicate usernames
        if(locate(unm) != -1){
            printf("This username is already exists!\n");
            system("pause");
            return main();
        }

        // check if leaderboard array is already full
        if(isfull()){
            printf("Leaderboard is full!\n");
            system("pause");
            return main();
        }

        // store new user into array
        last++;
        strcpy(x[last].usern, unm);  // copy username into struct
        strcpy(x[last].pw, pass);    // copy password into struct

        // initialize scores to 0
        x[last].add = x[last].subt = x[last].multi = x[last].divi = 0;

        player = last;

        // save newly registered user to file
        savetoFile();

        printf("\nRegistered Successfully! Please log in to continue\n", unm);
        system("pause");
        system("cls");

        // login again after registration
        while(1){
            printf("Enter your username: ");
            scanf(" %[^\n]", unm);
            printf("Enter your password: ");
            scanf(" %s", pass);

            player = locate(unm);

            if(player == -1){
                printf("\nUser not found! Please register first.\n");
                system("pause");
                return main();
            }

            if(strcmp(x[player].pw, pass) != 0){
                printf("Wrong password!\n");
                system("pause");
                return main();
            }
            else{
                printf("\nHello new user %s!\n", unm);
                system("pause");
                break;
            }
        }
        break;

    default:
        printf("Invalid choice: ");
        break;
    }

    // -------------------- GAME MENU LOOP --------------------
    do {
        system("cls");

        printf("======= Game Option =======\n");
        printf("1. Addition\n");
        printf("2. Subtraction\n");
        printf("3. Multiplication\n");
        printf("4. Division\n");
        printf("5. Leaderboard\n");
        printf("6. Exit\n");
        printf("Choose your option: ");
        scanf("%d", &choice);

        switch(choice) {

            // Each game updates score and saves to file after finishing
            case 1:
                addition(i, player);
                overallLB(1);
                savetoFile();
                break;

            case 2:
                subtraction(i, player);
                overallLB(1);
                savetoFile();
                break;

            case 3:
                multiplication(i, player);
                overallLB(1);
                savetoFile();
                break;

            case 4:
                division(i, player);
                overallLB(1);
                savetoFile();
                break;

            // -------------------- LEADERBOARD MENU --------------------
            case 5:
                while(1){
                    system("cls");
                    printf("|| Leaderboards Menu ||\n");
                    printf("1. Overall LB\n2. Addition LB\n3. Subtraction LB\n4. Multiplication LB\n5. Division LB\n6. Exit\n");
                    printf("\nEnter your choice: ");
                    scanf("%d", &choice);

                    if(choice == 6){
                        break;
                    }

                    if(choice < 1 || choice > 5){
                        printf("Invalid choice!\n");
                        system("pause");
                    }
                    else{
                        // overallLB uses choice to determine what leaderboard to show
                        overallLB(choice);
                    }
                    system("pause");
                }
                break;

            case 6:
                printf("\nThank you for playing user %s!\n", unm);
                return 0;

            default:
                printf("Invalid choice!\n");
        }

        printf("\nDo you return to game menu again?(y/n): ");
        scanf(" %c", &repeat);

    } while(repeat == 'y' || repeat == 'Y');

    printf("\nThanks for playing!\n");
    return 0;
}

// -------------------- ADDITION GAME --------------------
// Generates random addition questions and counts correct answers
void addition(int score, int cuser){
    int i, a, b, ans, c = 0;

    for(i = 1; i <= score; i++){
        a = rand() % 20 + 1;
        b = rand() % 20 + 1;

        printf("\nQuestion %d.) What is %d + %d? ", i, a, b);
        scanf("%d", &ans);

        if(ans == a + b){
            printf("Correct Answer! +1\n");
            c++;
        } else {
            printf("Wrong! The correct answer is %d\n", a + b);
        }
    }

    // store score in current user record
    x[cuser].add = c;

    printf("\nCongratulations ! You got %d / %d items.\n", c, score);
    system("pause");
}

// -------------------- SUBTRACTION GAME --------------------
void subtraction(int score, int cuser){
    int i, a, b, ans, c = 0;

    for(i = 1; i <= score; i++){
        b = rand() % 10 + 1;
        a = b * (rand() % 20 + 1); // ensures subtraction gives whole positive result

        printf("\nQuestion %d.) What is %d - %d? ", i, a, b);
        scanf("%d", &ans);

        if(ans == a - b){
            printf("Correct Answer! +1\n");
            c++;
        } else {
            printf("Wrong! The correct answer is %d\n", a - b);
        }
    }

    x[cuser].subt = c;
    printf("\nCongratulations ! You got %d / %d items.\n", c, score);
    system("pause");
}

// -------------------- MULTIPLICATION GAME --------------------
void multiplication(int score, int cuser){
    int i, a, b, ans, c = 0;

    for(i = 1; i <= score; i++){
        a = rand() % 20 + 1;
        b = rand() % 20 + 1;

        printf("\nQuestion %d.) What is %d x %d? ", i, a, b);
        scanf("%d", &ans);

        if(ans == a * b){
            printf("Correct Answer! +1\n");
            c++;
        } else {
            printf("Wrong! The correct answer is %d\n", a * b);
        }
    }

    x[cuser].multi = c;
    printf("\nCongratulations ! You got %d / %d items.\n", c, score);
    system("pause");
}

// -------------------- DIVISION GAME --------------------
void division(int score, int cuser){
    int i, a, b, ans, c = 0;

    for(i = 1; i <= score; i++){
        b = rand() % 10 + 1;
        a = b * (rand() % 20 + 1); // ensures division has whole number answer

        printf("\nQuestion %d.) What is %d / %d? ", i, a, b);
        scanf("%d", &ans);

        if(ans == a / b){
            printf("Correct Answer! +1\n");
            c++;
        } else {
            printf("Wrong! The correct answer is %d\n", a / b);
        }
    }

    x[cuser].divi = c;
    printf("\nCongratulations ! You got %d / %d items.\n", c, score);
    system("pause");
}

// -------------------- LEADERBOARD DISPLAY --------------------
// lead determines what leaderboard to show:
// 1=overall, 2=addition, 3=subtraction, 4=multiplication, 5=division
void overallLB(int lead){
    int i, j, temp;
    int index[MAX], total[MAX];

    // index array is used to sort without changing original x[] data
    for(i=0; i<=last; i++){
        index[i] = i;

        if(lead == 1)
            total[i] = x[i].add + x[i].subt + x[i].multi + x[i].divi;
        else if(lead == 2)
            total[i] = x[i].add;
        else if(lead == 3)
            total[i] = x[i].subt;
        else if(lead == 4)
            total[i] = x[i].multi;
        else
            total[i] = x[i].divi;
    }

    // sorting leaderboard (descending)
    for(i=0; i<last; i++){
        for(j=i+1; j<=last; j++){
            if(total[index[j]] > total[index[i]]){
                temp = index[i];
                index[i] = index[j];
                index[j] = temp;
            }
        }
    }

    system("cls");

    // OVERALL LEADERBOARD
    if(lead == 1){
        printf("================== OVERALL LEADERBOARD ======================\n");
        printf("%-5s %-20s %-6s %-6s %-6s %-6s %-8s\n",
               "RANK", "USERNAME", "Add+", "Sub-", "Mult*", "Div/", "OVERALL");

        int top = (last < 9) ? last : 9; // show top 10 only

        int rank = 1;

        for(i = 0; i <= top; i++){
            int d = index[i];
            int overall = x[d].add + x[d].subt + x[d].multi + x[d].divi;

            if(i > 0){
                int prev = index[i-1];
                int prevOverall = x[prev].add + x[prev].subt + x[prev].multi + x[prev].divi;

                if(overall != prevOverall){
                    rank++;   // only increase rank if score changed
                }
            }
    printf("%-5d %-20s %-6d %-6d %-6d %-6d %-8d\n",
           rank, x[d].usern, x[d].add, x[d].subt, x[d].multi, x[d].divi, overall);
    }
}

    // OPERATION LEADERBOARD
    else{
        if(lead == 2) printf("===== ADDITION LEADERBOARD =====\n");
        if(lead == 3) printf("===== SUBTRACTION LEADERBOARD =====\n");
        if(lead == 4) printf("===== MULTIPLICATION LEADERBOARD =====\n");
        if(lead == 5) printf("===== DIVISION LEADERBOARD =====\n");

        printf("%-5s %-20s %-12s\n", "RANK", "USERNAME", "SCORE");

        int top = (last < 9) ? last : 9;

        int rank = 1;

        for(i = 0; i <= top; i++){
            int d = index[i];

            if(i > 0){
                int prev = index[i-1];

                if(total[d] != total[prev]){
                    rank++;   // increase only when score changes
                }
            }

            printf("%-5d %-20s %-12d\n", rank, x[d].usern, total[d]);
        }
    }

    getchar();
}

// -------------------- LOCATE FUNCTION --------------------
// searches username and returns index if found, otherwise -1
int locate(char usern[]){
    int i;
    for (i=0;i<=last;i++){
        if (strcmp(x[i].usern, usern) == 0)
            return i;
    }
    return -1;
}

// -------------------- ISFULL FUNCTION --------------------
// checks if the array already reached maximum capacity
int isfull(){
    return (last == MAX - 1);
}

// -------------------- SAVE TO FILE --------------------
// saves all user records into "gamefile.txt"
void savetoFile() {
    FILE *fp;
    int i;

    fp = fopen("gamefile.txt", "w");

    if (fp == NULL) {
        printf("File error.\n");
        system("pause");
    } else {
        for (i = 0; i <= last; i++) {
            fprintf(fp, "%s,%s,%d,%d,%d,%d\n",
                    x[i].usern, x[i].pw, x[i].add, x[i].subt, x[i].multi, x[i].divi);
        }
        fclose(fp);
    }
}

// -------------------- RETRIEVE FROM FILE --------------------
// loads saved user records from "gamefile.txt"
void retrievefromFile() {
    FILE *fp;
    char line[100];

    fp = fopen("gamefile.txt", "r"); // "r" reads file

    if (fp == NULL) {
        // if file does not exist yet, just return
        printf("File error.\n");
        system("pause");
        system("cls");
        return;
    }

    // reset last before reading
    last = -1;

    // read each line from the file
    while (fgets(line, sizeof(line), fp)) {
        last++;

        sscanf(line,"%[^,],%[^,],%d,%d,%d,%d",
               x[last].usern, x[last].pw,
               &x[last].add, &x[last].subt,
               &x[last].multi, &x[last].divi);
    }

    fclose(fp);
}
