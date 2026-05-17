#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HISTORY 10

struct Transaction {
    char type[20];
    float amount;
    float balanceAfter;
};

struct Account {
    int accNo;
    char name[50];
    char password[20];
    float balance;

    struct Transaction history[MAX_HISTORY];
    int historyCount;
};

void createAccount();
int login(struct Account *acc);
void deposit(struct Account *acc);
void withdraw(struct Account *acc);
void checkBalance(struct Account acc);
void changePassword(struct Account *acc);
void transferFunds(struct Account *acc);
void addTransaction(struct Account *acc, const char *type, float amount);
void viewHistory(struct Account acc);
void miniStatement(struct Account acc);

void addTransaction(struct Account *acc, const char *type, float amount) {

    if (acc->historyCount < MAX_HISTORY) {

        strcpy(acc->history[acc->historyCount].type, type);

        acc->history[acc->historyCount].amount = amount;

        acc->history[acc->historyCount].balanceAfter = acc->balance;

        acc->historyCount++;
    }
    else {

        for (int i = 1; i < MAX_HISTORY; i++) {

            acc->history[i - 1] = acc->history[i];
        }

        strcpy(acc->history[MAX_HISTORY - 1].type, type);

        acc->history[MAX_HISTORY - 1].amount = amount;

        acc->history[MAX_HISTORY - 1].balanceAfter = acc->balance;
    }
}

void createAccount() {

    FILE *fp = fopen("bank.dat", "ab");

    struct Account acc;

    if (fp == NULL) {

        printf("File Error!\n");

        return;
    }

    printf("\nEnter Account Number: ");
    scanf("%d", &acc.accNo);

    printf("Enter Account Name: ");
    scanf(" %[^\n]", acc.name);

    printf("Enter Password: ");
    scanf("%19s", acc.password);

    printf("Enter Initial Balance: ");
    scanf("%f", &acc.balance);

    acc.historyCount = 0;

    fwrite(&acc, sizeof(acc), 1, fp);

    fclose(fp);

    printf("Account Created Successfully!\n");
}

int login(struct Account *acc) {

    FILE *fp = fopen("bank.dat", "rb");

    int accNo;
    char pass[20];
    int attempts = 0;

    if (fp == NULL) {

        printf("File Error!\n");

        return 0;
    }

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    while (fread(acc, sizeof(*acc), 1, fp)) {

        if (acc->accNo == accNo) {

            while (attempts < 3) {

                printf("Enter Password: ");
                scanf("%19s", pass);

                if (strcmp(pass, acc->password) == 0) {

                    printf("Login Successful!\n");

                    fclose(fp);

                    return 1;
                }
                else {

                    attempts++;

                    printf("Wrong Password! Attempts Left: %d\n", 3 - attempts);
                }
            }

            printf("Account Locked!\n");

            fclose(fp);

            return 0;
        }
    }

    printf("Account Not Found!\n");

    fclose(fp);

    return 0;
}

void deposit(struct Account *acc) {

    FILE *fp = fopen("bank.dat", "rb+");

    struct Account temp;

    float amt;

    if (fp == NULL) {

        printf("File Error!\n");

        return;
    }

    printf("Enter Amount to Deposit: ");
    scanf("%f", &amt);

    while (fread(&temp, sizeof(temp), 1, fp)) {

        if (temp.accNo == acc->accNo) {

            temp.balance += amt;

            addTransaction(&temp, "Deposit", amt);

            fseek(fp, -sizeof(temp), SEEK_CUR);

            fwrite(&temp, sizeof(temp), 1, fp);

            *acc = temp;

            printf("Deposit Successful!\n");
            printf("New Balance: %.2f\n", acc->balance);

            break;
        }
    }

    fclose(fp);
}

void withdraw(struct Account *acc) {

    FILE *fp = fopen("bank.dat", "rb+");

    struct Account temp;

    float amt;

    if (fp == NULL) {

        printf("File Error!\n");

        return;
    }

    printf("Enter Amount to Withdraw: ");
    scanf("%f", &amt);

    while (fread(&temp, sizeof(temp), 1, fp)) {

        if (temp.accNo == acc->accNo) {

            if (amt > temp.balance) {

                printf("Insufficient Balance!\n");

                fclose(fp);

                return;
            }

            temp.balance -= amt;

            addTransaction(&temp, "Withdraw", amt);

            fseek(fp, -sizeof(temp), SEEK_CUR);

            fwrite(&temp, sizeof(temp), 1, fp);

            *acc = temp;

            printf("Withdraw Successful!\n");
            printf("Remaining Balance: %.2f\n", acc->balance);

            break;
        }
    }

    fclose(fp);
}

void transferFunds(struct Account *acc) {

    FILE *fp = fopen("bank.dat", "rb+");

    struct Account temp;

    int targetAccNo;
    float amt;
    int found = 0;

    if (fp == NULL) {

        printf("File Error!\n");

        return;
    }

    printf("Enter Target Account Number: ");
    scanf("%d", &targetAccNo);

    if (targetAccNo == acc->accNo) {

        printf("Cannot Transfer To Your Own Account!\n");

        fclose(fp);

        return;
    }

    printf("Enter Amount to Transfer: ");
    scanf("%f", &amt);

    if (amt > acc->balance) {

        printf("Insufficient Balance!\n");

        fclose(fp);

        return;
    }

    rewind(fp);

    while (fread(&temp, sizeof(temp), 1, fp)) {

        if (temp.accNo == acc->accNo) {

            temp.balance -= amt;

            addTransaction(&temp, "Transfer Sent", amt);

            fseek(fp, -sizeof(temp), SEEK_CUR);

            fwrite(&temp, sizeof(temp), 1, fp);

            *acc = temp;

            break;
        }
    }

    rewind(fp);

    while (fread(&temp, sizeof(temp), 1, fp)) {

        if (temp.accNo == targetAccNo) {

            temp.balance += amt;

            addTransaction(&temp, "Transfer Received", amt);

            fseek(fp, -sizeof(temp), SEEK_CUR);

            fwrite(&temp, sizeof(temp), 1, fp);

            found = 1;

            break;
        }
    }

    if (found) {

        printf("Transfer Successful!\n");
        printf("New Balance: %.2f\n", acc->balance);
    }
    else {

        printf("Target Account Not Found!\n");
    }

    fclose(fp);
}

void checkBalance(struct Account acc) {

    printf("\nCurrent Balance: %.2f\n", acc.balance);
}

void changePassword(struct Account *acc) {

    FILE *fp = fopen("bank.dat", "rb+");

    struct Account temp;

    char oldpass[20], newpass[20];

    if (fp == NULL) {

        printf("File Error!\n");

        return;
    }

    printf("Enter Old Password: ");
    scanf("%19s", oldpass);

    if (strcmp(oldpass, acc->password) != 0) {

        printf("Wrong Password!\n");

        fclose(fp);

        return;
    }

    printf("Enter New Password: ");
    scanf("%19s", newpass);

    while (fread(&temp, sizeof(temp), 1, fp)) {

        if (temp.accNo == acc->accNo) {

            strcpy(temp.password, newpass);

            fseek(fp, -sizeof(temp), SEEK_CUR);

            fwrite(&temp, sizeof(temp), 1, fp);

            strcpy(acc->password, newpass);

            printf("Password Changed Successfully!\n");

            break;
        }
    }

    fclose(fp);
}

void viewHistory(struct Account acc) {

    printf("\n----- Transaction History -----\n");

    if (acc.historyCount == 0) {

        printf("No Transactions Yet.\n");

        return;
    }

    for (int i = 0; i < acc.historyCount; i++) {

        printf("%d. %s : %.2f | Balance After : %.2f\n",
               i + 1,
               acc.history[i].type,
               acc.history[i].amount,
               acc.history[i].balanceAfter);
    }
}

void miniStatement(struct Account acc) {

    printf("\n========== MINI STATEMENT ==========\n");

    printf("Account Number : %d\n", acc.accNo);

    printf("Account Name   : %s\n", acc.name);

    printf("Current Balance: %.2f\n", acc.balance);

    printf("------------------------------------\n");

    printf("Recent Transactions:\n");

    int start = acc.historyCount > 5 ? acc.historyCount - 5 : 0;

    for (int i = start; i < acc.historyCount; i++) {

        printf("%s : %.2f\n",
               acc.history[i].type,
               acc.history[i].amount);
    }

    printf("====================================\n");
}

int main() {

    int choice;

    struct Account current;

    while (1) {

        printf("\n========== ATM SYSTEM ==========");

        printf("\n1. Create Account");
        printf("\n2. Login Account");
        printf("\n3. Exit");

        printf("\nEnter Choice: ");

        scanf("%d", &choice);

        switch (choice) {

        case 1:

            createAccount();

            break;

        case 2:

            if (login(&current)) {

                int opt;

                while (1) {

                    printf("\n------ ACCOUNT MENU ------");

                    printf("\n1. Withdraw");
                    printf("\n2. Deposit");
                    printf("\n3. Check Balance");
                    printf("\n4. Change Password");
                    printf("\n5. Transfer Funds");
                    printf("\n6. View Transaction History");
                    printf("\n7. Mini Statement");
                    printf("\n8. Logout");

                    printf("\nEnter Choice: ");

                    scanf("%d", &opt);

                    if (opt == 1)
                        withdraw(&current);

                    else if (opt == 2)
                        deposit(&current);

                    else if (opt == 3)
                        checkBalance(current);

                    else if (opt == 4)
                        changePassword(&current);

                    else if (opt == 5)
                        transferFunds(&current);

                    else if (opt == 6)
                        viewHistory(current);

                    else if (opt == 7)
                        miniStatement(current);

                    else if (opt == 8)
                        break;

                    else
                        printf("Invalid Choice!\n");
                }
            }

            break;

        case 3:

            printf("Thank You For Using ATM System!\n");

            exit(0);

        default:

            printf("Invalid Choice!\n");
        }
    }

    return 0;
}