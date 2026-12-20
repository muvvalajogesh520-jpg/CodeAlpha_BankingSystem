#include <errno.h>
#include <float.h>
#include <stdio.h>
#include <string.h>

#include "../common/input.h"

#define FIELD_SIZE 80
#define ACCOUNT_FILE "bank_account.txt"

typedef struct {
    int number;
    char holder[FIELD_SIZE];
    double balance;
} Account;

static bool loadAccount(Account *account, bool *found)
{
    FILE *file = fopen(ACCOUNT_FILE, "r");
    char line[160];
    char extra;
    int fields;

    *found = false;
    if (file == NULL) {
        if (errno == ENOENT) {
            return true;
        }
        perror("Could not open the account data file");
        return false;
    }

    if (fgets(line, sizeof(line), file) == NULL) {
        if (ferror(file)) {
            perror("Could not read the account data file");
            fclose(file);
            return false;
        }
        puts("The account data file is empty or damaged.");
        fclose(file);
        return false;
    }
    if (strchr(line, '\n') == NULL && !feof(file)) {
        puts("The account data file contains an overlong record.");
        fclose(file);
        return false;
    }
    line[strcspn(line, "\r\n")] = '\0';
    fields = sscanf(line, "%d|%79[^|]|%lf %c", &account->number,
                    account->holder, &account->balance, &extra);
    if (fields != 3 || account->number <= 0 || *account->holder == '\0' ||
        strchr(account->holder, '|') != NULL || account->balance < 0.0 ||
        !isfinite(account->balance)) {
        puts("The account data file contains an invalid record.");
        fclose(file);
        return false;
    }

    if (fclose(file) != 0) {
        perror("Could not close the account data file");
        return false;
    }
    *found = true;
    return true;
}

static bool saveAccount(const Account *account)
{
    FILE *file = fopen(ACCOUNT_FILE, "w");

    if (file == NULL) {
        perror("Could not save the account data file");
        return false;
    }
    if (fprintf(file, "%d|%s|%.2f\n", account->number, account->holder,
                account->balance) < 0) {
        perror("Could not write the account data file");
        fclose(file);
        return false;
    }
    if (fclose(file) != 0) {
        perror("Could not close the account data file");
        return false;
    }

    return true;
}

static bool createAccount(Account *account)
{
    for (;;) {
        if (!readInteger("Choose an account number: ", &account->number)) {
            return false;
        }
        if (account->number > 0) {
            break;
        }
        puts("The account number must be positive.");
    }

    for (;;) {
        if (!readNonEmptyText("Account holder name: ", account->holder,
                              sizeof(account->holder))) {
            return false;
        }
        if (strchr(account->holder, '|') == NULL) {
            break;
        }
        puts("The | character cannot be used in the account holder name.");
    }

    account->balance = 0.0;
    if (!saveAccount(account)) {
        return false;
    }
    puts("Account created with a starting balance of 0.00.");
    return true;
}

static bool deposit(Account *account)
{
    double amount;

    if (!readFiniteDouble("Amount to deposit: ", &amount)) {
        return false;
    }
    if (amount <= 0.0) {
        puts("The deposit must be greater than zero.");
        return true;
    }
    if (account->balance > DBL_MAX - amount) {
        puts("That deposit is too large.");
        return true;
    }

    account->balance += amount;
    if (!saveAccount(account)) {
        return false;
    }
    printf("Deposit complete. New balance: %.2f\n", account->balance);
    return true;
}

static bool withdraw(Account *account)
{
    double amount;

    if (!readFiniteDouble("Amount to withdraw: ", &amount)) {
        return false;
    }
    if (amount <= 0.0) {
        puts("The withdrawal must be greater than zero.");
        return true;
    }
    if (amount > account->balance) {
        puts("There are not enough funds for that withdrawal.");
        return true;
    }

    account->balance -= amount;
    if (!saveAccount(account)) {
        return false;
    }
    printf("Withdrawal complete. New balance: %.2f\n", account->balance);
    return true;
}

int main(void)
{
    Account account;
    bool found;
    int choice;

    if (!loadAccount(&account, &found)) {
        return 1;
    }
    if (!found && !createAccount(&account)) {
        return 1;
    }

    for (;;) {
        printf("\nBank Account Management - %s (Account %d)\n",
               account.holder, account.number);
        puts("1. Deposit");
        puts("2. Withdraw");
        puts("3. Balance enquiry");
        puts("0. Exit");

        if (!readInteger("Choose an option: ", &choice)) {
            puts("\nInput ended. Goodbye.");
            return 0;
        }

        switch (choice) {
        case 0:
            return 0;
        case 1:
            if (!deposit(&account)) {
                return 1;
            }
            break;
        case 2:
            if (!withdraw(&account)) {
                return 1;
            }
            break;
        case 3:
            printf("Current balance: %.2f\n", account.balance);
            break;
        default:
            puts("Choose 0, 1, 2 or 3.");
            break;
        }
    }
}
