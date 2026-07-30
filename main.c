
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100

typedef struct {
    int id;
    char name[50];
    double balance;
} Account;

Account accounts[MAX_ACCOUNTS];
int accountCount = 0;

// Load accounts from file
void loadAccounts() {
    FILE *file = fopen("accounts.csv", "r");

    if (file == NULL)
        return;

    while (fscanf(file, "%d,%49[^,],%lf\n",
                  &accounts[accountCount].id,
                  accounts[accountCount].name,
                  &accounts[accountCount].balance) == 3) {

        accountCount++;

        if (accountCount >= MAX_ACCOUNTS)
            break;
    }

    fclose(file);
}

// Save accounts to file
void saveAccounts() {

    FILE *file = fopen("accounts.csv", "w");

    if (file == NULL) {
        printf("Error saving file.\n");
        return;
    }

    for (int i = 0; i < accountCount; i++) {
        fprintf(file, "%d,%s,%.2lf\n",
                accounts[i].id,
                accounts[i].name,
                accounts[i].balance);
    }

    fclose(file);
}

// Find account index
int findAccount(int id) {

    for (int i = 0; i < accountCount; i++) {

        if (accounts[i].id == id)
            return i;
    }

    return -1;
}

// Create account
void createAccount() {

    if (accountCount >= MAX_ACCOUNTS) {
        printf("Bank is full.\n");
        return;
    }

    Account newAccount;

    printf("Enter Account ID: ");
    scanf("%d", &newAccount.id);

    if (findAccount(newAccount.id) != -1) {
        printf("ID already exists.\n");
        return;
    }

    printf("Enter Name: ");
    scanf(" %[^\n]", newAccount.name);

    printf("Initial Deposit: ");
    scanf("%lf", &newAccount.balance);

    accounts[accountCount++] = newAccount;

    saveAccounts();

    printf("Account created successfully!\n");
}

// Deposit
void depositMoney() {

    int id;
    double amount;

    printf("Account ID: ");
    scanf("%d", &id);

    int index = findAccount(id);

    if (index == -1) {
        printf("Account not found.\n");
        return;
    }

    printf("Amount: ");
    scanf("%lf", &amount);

    if (amount <= 0) {
        printf("Invalid amount.\n");
        return;
    }

    accounts[index].balance += amount;

    saveAccounts();

    printf("Deposit successful!\n");
}

// Withdraw
void withdrawMoney() {

    int id;
    double amount;

    printf("Account ID: ");
    scanf("%d", &id);

    int index = findAccount(id);

    if (index == -1) {
        printf("Account not found.\n");
        return;
    }

    printf("Amount: ");
    scanf("%lf", &amount);

    if (amount > accounts[index].balance) {
        printf("Insufficient funds.\n");
        return;
    }

    accounts[index].balance -= amount;

    saveAccounts();

    printf("Withdrawal successful!\n");
}

// Transfer
void transferMoney() {

    int fromID, toID;
    double amount;

    printf("Sender ID: ");
    scanf("%d", &fromID);

    printf("Receiver ID: ");
    scanf("%d", &toID);

    int from = findAccount(fromID);
    int to = findAccount(toID);

    if (from == -1 || to == -1) {
        printf("Invalid account.\n");
        return;
    }

    printf("Amount: ");
    scanf("%lf", &amount);

    if (amount > accounts[from].balance) {
        printf("Insufficient funds.\n");
        return;
    }

    accounts[from].balance -= amount;
    accounts[to].balance += amount;

    saveAccounts();

    printf("Transfer complete.\n");
}

// Display accounts
void displayAccounts() {

    printf("\n------ Accounts ------\n");

    for (int i = 0; i < accountCount; i++) {

        printf("ID: %d\n", accounts[i].id);
        printf("Name: %s\n", accounts[i].name);
        printf("Balance: $%.2lf\n", accounts[i].balance);
        printf("----------------------\n");
    }
}

int main() {

    loadAccounts();

    int choice;

    while (1) {

        printf("\n===== BANK SYSTEM =====\n");
        printf("1. Create Account\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Transfer Money\n");
        printf("5. View Accounts\n");
        printf("6. Exit\n");
        printf("Choice: ");

        scanf("%d", &choice);

        switch (choice) {

            case 1:
                createAccount();
                break;

            case 2:
                depositMoney();
                break;

            case 3:
                withdrawMoney();
                break;

            case 4:
                transferMoney();
                break;

            case 5:
                displayAccounts();
                break;

            case 6:
                printf("Goodbye!\n");
                return 0;

            default:
                printf("Invalid option.\n");
        }
    }

    return 0;
}