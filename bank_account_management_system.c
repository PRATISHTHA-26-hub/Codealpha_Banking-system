/*
  Bank Account Management System (Mini Project)
  Features: Create account, Deposit, Withdraw, Balance Enquiry, Exit
  Uses: structures, functions, file handling (binary file "accounts.dat")
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DATAFILE "accounts.dat"

typedef struct {
    int accno;
    char name[50];
    float balance;
} Account;

/* Utility to open data file for read+write; create if missing */
FILE *open_datafile(const char *mode) {
    FILE *fp = fopen(DATAFILE, mode);
    if (!fp) {
        /* Try to create the file if it doesn't exist */
        fp = fopen(DATAFILE, "wb+");
    }
    return fp;
}

/* Create a new account and append to file */
void create_account() {
    Account acc;
    printf("Enter new account number: ");
    if (scanf("%d", &acc.accno) != 1) {
        printf("Invalid input.\n");
        while (getchar() != '\n'); return;
    }
    while (getchar() != '\n'); /* clear newline */

    printf("Enter account holder name: ");
    if (!fgets(acc.name, sizeof(acc.name), stdin)) return;
    /* strip newline */
    acc.name[strcspn(acc.name, "\n")] = '\0';

    printf("Enter initial deposit amount: ");
    if (scanf("%f", &acc.balance) != 1) {
        printf("Invalid amount.\n");
        while (getchar() != '\n'); return;
    }

    FILE *fp = open_datafile("ab"); /* append binary */
    if (!fp) {
        printf("Unable to open data file.\n");
        return;
    }
    fwrite(&acc, sizeof(Account), 1, fp);
    fclose(fp);
    printf("Account created successfully.\n");
}

/* Find an account by account number; returns 1 if found and fills acc, else 0 */
int find_account(FILE *fp, int accno, Account *acc, long *pos) {
    rewind(fp);
    long p = 0;
    while (fread(acc, sizeof(Account), 1, fp) == 1) {
        if (acc->accno == accno) {
            if (pos) *pos = p;
            return 1;
        }
        p += sizeof(Account);
    }
    return 0;
}

/* Deposit amount into account */
void deposit() {
    int accno;
    float amount;
    printf("Enter account number: ");
    if (scanf("%d", &accno) != 1) { printf("Invalid input.\n"); while (getchar() != '\n'); return; }
    printf("Enter amount to deposit: ");
    if (scanf("%f", &amount) != 1 || amount <= 0) { printf("Invalid amount.\n"); while (getchar() != '\n'); return; }

    FILE *fp = open_datafile("rb+");
    if (!fp) { printf("No accounts file found.\n"); return; }

    Account acc;
    long pos;
    if (find_account(fp, accno, &acc, &pos)) {
        acc.balance += amount;
        fseek(fp, pos, SEEK_SET);
        fwrite(&acc, sizeof(Account), 1, fp);
        fflush(fp);
        printf("Deposit successful. New balance: %.2f\n", acc.balance);
    } else {
        printf("Account number %d not found.\n", accno);
    }
    fclose(fp);
}

/* Withdraw amount from account with balance check */
void withdraw_amount() {
    int accno;
    float amount;
    printf("Enter account number: ");
    if (scanf("%d", &accno) != 1) { printf("Invalid input.\n"); while (getchar() != '\n'); return; }
    printf("Enter amount to withdraw: ");
    if (scanf("%f", &amount) != 1 || amount <= 0) { printf("Invalid amount.\n"); while (getchar() != '\n'); return; }

    FILE *fp = open_datafile("rb+");
    if (!fp) { printf("No accounts file found.\n"); return; }

    Account acc;
    long pos;
    if (find_account(fp, accno, &acc, &pos)) {
        if (acc.balance >= amount) {
            acc.balance -= amount;
            fseek(fp, pos, SEEK_SET);
            fwrite(&acc, sizeof(Account), 1, fp);
            fflush(fp);
            printf("Withdrawal successful. New balance: %.2f\n", acc.balance);
        } else {
            printf("Insufficient funds. Current balance: %.2f\n", acc.balance);
        }
    } else {
        printf("Account number %d not found.\n", accno);
    }
    fclose(fp);
}

/* Display balance for an account */
void balance_enquiry() {
    int accno;
    printf("Enter account number: ");
    if (scanf("%d", &accno) != 1) { printf("Invalid input.\n"); while (getchar() != '\n'); return; }

    FILE *fp = open_datafile("rb");
    if (!fp) { printf("No accounts file found.\n"); return; }

    Account acc;
    if (find_account(fp, accno, &acc, NULL)) {
        printf("Account number: %d\n", acc.accno);
        printf("Account holder: %s\n", acc.name);
        printf("Current balance: %.2f\n", acc.balance);
    } else {
        printf("Account number %d not found.\n", accno);
    }
    fclose(fp);
}

/* Optional: list all accounts (useful for testing) */
void list_accounts() {
    FILE *fp = open_datafile("rb");
    if (!fp) { printf("No accounts file found.\n"); return; }

    Account acc;
    printf("Listing all accounts:\n");
    printf("---------------------\n");
    while (fread(&acc, sizeof(Account), 1, fp) == 1) {
        printf("Acc#: %d | Name: %s | Balance: %.2f\n", acc.accno, acc.name, acc.balance);
    }
    fclose(fp);
}

/* Main menu loop */
int main() {
    int choice;
    printf("==== Banking System (Mini Project) ====\n");
    do {
        printf("\nMenu:\n");
        printf("1. Create new account\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. Balance Enquiry\n");
        printf("5. List all accounts (for testing)\n");
        printf("6. Exit\n");
        printf("Choose an option (1-6): ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }

        switch (choice) {
            case 1: create_account(); break;
            case 2: deposit(); break;
            case 3: withdraw_amount(); break;
            case 4: balance_enquiry(); break;
            case 5: list_accounts(); break;
            case 6: printf("Exiting. Goodbye.\n"); break;
            default: printf("Invalid option, try again.\n");
        }
    } while (choice != 6);

    return 0;
}
