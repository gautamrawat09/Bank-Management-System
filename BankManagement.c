#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a bank account
typedef struct {
    int account_number;
    char name[50];
    double balance;
} Account;

// Function Prototypes
void create_account();
void deposit_money();
void withdraw_money();
void check_balance();
void display_all_accounts();
int account_exists(int acc_num);

const char* FILE_NAME = "bank_data.bin";

int main() {
    int choice;

    while (1) {
        printf("\n=================================");
        printf("\n     BANK MANAGEMENT SYSTEM      ");
        printf("\n=================================");
        printf("\n1. Create New Account");
        printf("\n2. Deposit Money");
        printf("\n3. Withdraw Money");
        printf("\n4. Check Account Details");
        printf("\n5. Display All Accounts");
        printf("\n6. Exit");
        printf("\n=================================");
        printf("\nEnter your choice (1-6): ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }

        switch (choice) {
            case 1: create_account(); break;
            case 2: deposit_money(); break;
            case 3: withdraw_money(); break;
            case 4: check_balance(); break;
            case 5: display_all_accounts(); break;
            case 6: 
                printf("\nThank you for using our Banking System. Goodbye!\n");
                exit(0);
            default: 
                printf("\nInvalid choice! Please try again.\n");
        }
    }
    return 0;
}

// Function to check if an account number already exists
int account_exists(int acc_num) {
    FILE *file = fopen(FILE_NAME, "rb");
    if (!file) return 0;

    Account acc;
    while (fread(&acc, sizeof(Account), 1, file)) {
        if (acc.account_number == acc_num) {
            fclose(file);
            return 1; // Found
        }
    }
    fclose(file);
    return 0; // Not found
}

// 1. Create a new account
void create_account() {
    FILE *file = fopen(FILE_NAME, "ab");
    if (!file) {
        printf("\nError opening file!\n");
        return;
    }

    Account acc;
    printf("\nEnter Account Number: ");
    scanf("%d", &acc.account_number);

    // Check for duplicate account number
    if (account_exists(acc.account_number)) {
        printf("\nError: Account number %d already exists!\n", acc.account_number);
        fclose(file);
        return;
    }

    printf("Enter Account Holder Name: ");
    getchar(); // Clear newline character from buffer
    fgets(acc.name, sizeof(acc.name), stdin);
    acc.name[strcspn(acc.name, "\n")] = 0; // Remove trailing newline

    printf("Enter Initial Deposit Amount: $");
    scanf("%lf", &acc.balance);

    if (acc.balance < 0) {
        printf("\nInitial deposit cannot be negative!\n");
        fclose(file);
        return;
    }

    fwrite(&acc, sizeof(Account), 1, file);
    fclose(file);
    printf("\nAccount created successfully!\n");
}

// 2. Deposit Money
void deposit_money() {
    FILE *file = fopen(FILE_NAME, "rb+");
    if (!file) {
        printf("\nNo account data found.\n");
        return;
    }

    int acc_num;
    double amount;
    int found = 0;
    Account acc;

    printf("\nEnter Account Number: ");
    scanf("%d", &acc_num);

    while (fread(&acc, sizeof(Account), 1, file)) {
        if (acc.account_number == acc_num) {
            found = 1;
            printf("Current Balance: $%.2f", acc.balance);
            printf("\nEnter Amount to Deposit: $");
            scanf("%lf", &amount);

            if (amount <= 0) {
                printf("\nInvalid amount!\n");
            } else {
                acc.balance += amount;
                // Move file pointer back to rewrite the updated structure
                fseek(file, -sizeof(Account), SEEK_CUR);
                fwrite(&acc, sizeof(Account), 1, file);
                printf("\n$%.2f deposited successfully. New Balance: $%.2f\n", amount, acc.balance);
            }
            break;
        }
    }

    if (!found) printf("\nAccount not found!\n");
    fclose(file);
}

// 3. Withdraw Money
void withdraw_money() {
    FILE *file = fopen(FILE_NAME, "rb+");
    if (!file) {
        printf("\nNo account data found.\n");
        return;
    }

    int acc_num;
    double amount;
    int found = 0;
    Account acc;

    printf("\nEnter Account Number: ");
    scanf("%d", &acc_num);

    while (fread(&acc, sizeof(Account), 1, file)) {
        if (acc.account_number == acc_num) {
            found = 1;
            printf("Current Balance: $%.2f", acc.balance);
            printf("\nEnter Amount to Withdraw: $");
            scanf("%lf", &amount);

            if (amount <= 0) {
                printf("\nInvalid amount!\n");
            } else if (amount > acc.balance) {
                printf("\nInsufficient balance! Transaction failed.\n");
            } else {
                acc.balance -= amount;
                fseek(file, -sizeof(Account), SEEK_CUR);
                fwrite(&acc, sizeof(Account), 1, file);
                printf("\n$%.2f withdrawn successfully. New Balance: $%.2f\n", amount, acc.balance);
            }
            break;
        }
    }

    if (!found) printf("\nAccount not found!\n");
    fclose(file);
}

// 4. Check Account Details
void check_balance() {
    FILE *file = fopen(FILE_NAME, "rb");
    if (!file) {
        printf("\nNo account data found.\n");
        return;
    }

    int acc_num;
    int found = 0;
    Account acc;

    printf("\nEnter Account Number: ");
    scanf("%d", &acc_num);

    while (fread(&acc, sizeof(Account), 1, file)) {
        if (acc.account_number == acc_num) {
            found = 1;
            printf("\n--- Account Details ---");
            printf("\nAccount Number : %d", acc.account_number);
            printf("\nHolder Name    : %s", acc.name);
            printf("\nCurrent Balance: $%.2f\n", acc.balance);
            break;
        }
    }

    if (!found) printf("\nAccount not found!\n");
    fclose(file);
}

// 5. Display All Accounts
void display_all_accounts() {
    FILE *file = fopen(FILE_NAME, "rb");
    if (!file) {
        printf("\nNo account data found.\n");
        return;
    }

    Account acc;
    printf("\n==================================================");
    printf("\n%-15s %-20s %-15s", "Acc No.", "Name", "Balance");
    printf("\n==================================================");

    int count = 0;
    while (fread(&acc, sizeof(Account), 1, file)) {
        printf("\n%-15d %-20s $%-14.2f", acc.account_number, acc.name, acc.balance);
        count++;
    }
    
    if(count == 0) {
        printf("\nNo accounts registered yet.");
    }
    printf("\n==================================================\n");
    fclose(file);
}