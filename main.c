#include<stdio.h>
#include<stdlib.h>
#include<libpq-fe.h>
int main()
{
    PGconn *conn;
    PGresult *res;
    int rows,i;
    char name[50];
    char phone[15];
    char email[50];
    char address[150];
    char query[500];
    char searchphone[15];
    char accountNo[50];
    char fromAccount[50];
    char toAccount[50];
    char newName[50];
    char newPhone[50];
    char newEmail[50];
    char newAddress[150];
    char accountType[50];
    float balance;
    int customerId;
    float amount;
    int choice;
    conn = PQconnectdb("host=localhost port=5432 dbname=smartbank user=postgres password=1234");

    if(PQstatus(conn) !=CONNECTION_OK)
    {
        printf("Connection Failed!\n");
        printf("%s\n",PQerrorMessage(conn));
        PQfinish(conn);
        return 1;
    }
    printf("connected Successfully!\n");
    do
    {
    printf("\n======== SMART BANK ========\n");
    printf("1. View Customers\n");
    printf("2. Add Customer\n");
    printf("3. Search Customers\n");
    printf("4. Deposit Money\n");
    printf("5. Withdraw Money\n");
    printf("6. Transfer Money\n");
    printf("7. View Transaction History\n");
    printf("8. Check Balance\n");
    printf("9. Update Customer Details\n");
    printf("10. Delete Customer\n");
    printf("11. Create New Bank Account\n");
    printf("12. View all Accounts\n");
    printf("13. Search account\n");
    printf("14. Close Account\n");
    printf("15. Mini Statement\n");
    printf("16. Exit\n");

    printf("Enter Choice: ");
    scanf("%d",&choice);
    switch(choice)
{
case 1:
    res = PQexec(conn,"SELECT namee, phone, email, address FROM customers");
    if (PQresultStatus(res) !=PGRES_TUPLES_OK)
    {
        printf("Query Failed\n");
        printf("%s\n",PQerrorMessage(conn));
        PQclear(res);
        PQfinish(conn);
        return 1;
    }
    rows = PQntuples(res);

    printf("===== CUSTOMER LIST =====\n\n");
    for (i =0; i < rows; i++)
    {
        printf("Name    : %s\n",PQgetvalue(res,i,0));
        printf("Phone   : %s\n",PQgetvalue(res,i,1));
        printf("Email   : %s\n",PQgetvalue(res,i,2));
        printf("Address : %s\n",PQgetvalue(res,i,3));
        printf("------------------------------\n");
    }
    PQclear(res);
    break;
case 2:
    printf("\n===== ADD CUSTOMER =====\n");

    printf("Enter Name: ");
    scanf(" %[^\n]", name);

    printf("Enter Phone: ");
    scanf(" %s", phone);

    printf("Enter Email: ");
    scanf(" %s", email);

    printf("Enter Address: ");
    scanf(" %[^\n]", address);

    sprintf(query,
    "INSERT INTO customers(namee, phone, email, address) VALUES('%s','%s','%s','%s')",
    name, phone, email, address);

    res =PQexec(conn,query);

    if(PQresultStatus(res) == PGRES_COMMAND_OK)
{
    printf("\nCustomer Added Successfully!\n");
}
    else
    {
       printf("\nInsert Failed!\n");
       printf("%s\n",PQerrorMessage(conn));
    }
    PQclear(res);
    break;
case 3:
    printf("\n===== SEARCH CUSTOMER =====\n");

    printf("Enter Phone Number: ");
    scanf("%s", searchphone);

    sprintf(query,
    "SELECT namee, phone, email, address FROM customers WHERE phone='%s'",
    searchphone);

    res = PQexec(conn,query);
    if(PQresultStatus(res) != PGRES_TUPLES_OK)
    {
        printf("Query Failed!\n");
        printf("%s\n",PQerrorMessage(conn));
    }
    else if(PQntuples(res) == 0)
    {
        printf("\nCustomer Not Found!\n");
    }
    else
    {
        printf("\nCustomer Found\n");
        printf("Name    : %s\n",PQgetvalue(res,0,0));
        printf("Phone   : %s\n",PQgetvalue(res,0,1));
        printf("Email   : %s\n",PQgetvalue(res,0,2));
        printf("Address : %s\n",PQgetvalue(res,0,3));
    }
    PQclear(res);
    break;
case 4:
    printf("\n===== DEPOSIT MONEY=====\n");

    printf("Enter Account Number: ");
    scanf("%s",accountNo);

    printf("Enter Amount: ");
    scanf("%f",&amount);

    sprintf(query,
    "UPDATE accounts SET balance = balance + %.2f WHERE account_number='%s'",
    amount, accountNo);

    res = PQexec(conn, query);
    printf("%s\n",PQerrorMessage(conn));
    if(PQresultStatus(res) == PGRES_COMMAND_OK)
    {
        printf("\nMoney Deposited Successfully!\n");
        PQclear(res);
        sprintf(query,
        "INSERT INTO transactions(account_id, transaction_type, amount)"
        "SELECT account_id, 'Deposit', %.2f FROM accounts WHERE account_number='%s'",
        amount, accountNo);

        res = PQexec(conn, query);
        if(PQresultStatus(res) != PGRES_COMMAND_OK)
        {
            printf("Transaction Save Failed!\n");
        }
        PQclear(res);
    }
    else
    {
        printf("\nDeposit Failed\n");
        printf("%s\n", PQerrorMessage(conn));
        PQclear(res);
    }
    break;
case 5:
    printf("\n=====Withdraw Money=====\n");

    printf("Enter Account Number: ");
    scanf("%s",accountNo);

    printf("Enter Amount: ");
    scanf("%f", &amount);

    sprintf(query,
    "UPDATE accounts SET balance = balance - %.2f WHERE account_number='%s'",
    amount, accountNo);

    res = PQexec(conn, query);
    printf("%s\n",PQerrorMessage(conn));
    if(PQresultStatus(res) == PGRES_COMMAND_OK)
    {
        printf("\nMoney Withdrawn Successfully!\n");
        PQclear(res);
        sprintf(query,
        "INSERT INTO transactions(account_id, transaction_type, amount)"
        "SELECT account_id, 'Withdraw', %.2f FROM accounts WHERE account_number='%s'",
        amount, accountNo);

        res = PQexec(conn, query);
        if(PQresultStatus(res) != PGRES_COMMAND_OK)
        {
            printf("Transaction Save Failed!\n");
        }
        PQclear(res);
    }
    else
    {
        printf("\nDeposit Failed\n");
        PQclear(res);
    }

    break;
case 6:
    printf("\n=====TRANSFER MONEY=====\n");

    printf("Enter Sender Account Number:");
    scanf("%s", fromAccount);

    printf("Enter Receiver Account Number:");
    scanf("%s", toAccount);

    printf("Enter Amount: ");
    scanf("%f", &amount);

    sprintf(query,
    "UPDATE accounts SET balance = balance - %.2f WHERE account_number='%s'",
    amount, fromAccount);

    res = PQexec(conn, query);

    if(PQresultStatus(res) != PGRES_COMMAND_OK)
    {
        printf("\nTransfer Failed!\n");
        PQclear(res);
        break;
    }
    PQclear(res);

    sprintf(query,
    "UPDATE accounts SET balance = balance + %.2f WHERE account_number='%s'",
    amount, toAccount);

    res = PQexec(conn, query);
    printf("%s\n",PQerrorMessage(conn));

    if(PQresultStatus(res) == PGRES_COMMAND_OK)
    {
        printf("\nMoney Transfer Successfully!\n");
        PQclear(res);
        sprintf(query,
        "INSERT INTO transactions(account_id, transaction_type, amount)"
        "SELECT account_id, 'Transfer', %.2f FROM accounts WHERE account_number='%s'",
        amount, fromAccount);

        res = PQexec(conn, query);
        if(PQresultStatus(res) != PGRES_COMMAND_OK)
        {
            printf("Transaction Save Failed!\n");
        }
        PQclear(res);
    }
    else
    {
        printf("\nTransfer Failed!\n");
        printf("%s\n", PQerrorMessage(conn));
        PQclear(res);
    }

    break;
case 7:

    printf("\n===== TRANSACTION HISTORY =====\n");

    res = PQexec(conn,
    "SELECT transaction_id, account_id, transaction_type, amount, transaction_date "
    "FROM transactions ORDER BY transaction_id");

    if(PQresultStatus(res) != PGRES_TUPLES_OK)
    {
        printf("Query Failed!\n");
        printf("%s\n", PQerrorMessage(conn));
        PQclear(res);
        break;
    }

    rows = PQntuples(res);

    for(i = 0; i < rows; i++)
    {
        printf("Transaction ID : %s\n", PQgetvalue(res,i,0));
        printf("Account ID     : %s\n", PQgetvalue(res,i,1));
        printf("Type           : %s\n", PQgetvalue(res,i,2));
        printf("Amount         : %s\n", PQgetvalue(res,i,3));
        printf("Date           : %s\n", PQgetvalue(res,i,4));
        printf("-------------------------------------\n");
    }

    PQclear(res);
    break;
case 8:
    printf("\n===== CHECK BALANCE =====\n");

    printf("Enter Account Number: ");
    scanf("%s", accountNo);

    sprintf(query,
    "SELECT balance FROM accounts WHERE account_number='%s'",
    accountNo);

    res = PQexec(conn, query);

    if(PQresultStatus(res) != PGRES_TUPLES_OK)
    {
        printf("Query Failed!\n");
        printf("%s\n", PQerrorMessage(conn));
        PQclear(res);
        break;
    }
    if(PQntuples(res) == 0)
    {
        printf("\nAccount Not Found!\n");
    }
    else
    {
        printf("\nCurrent Balance: Rs%s\n",PQgetvalue(res,0,0));
    }
    PQclear(res);
    break;
case 9:
    printf("\n===== UPDATE CUSTOMER DETAILS =====\n");

    printf("Enter Existing Phone Number: ");
    scanf("%s", searchphone);

    printf("Enter New Name: ");
    scanf(" %[^\n]", newName);

    printf("Enter New Phone: ");
    scanf("%s", newPhone);

    printf("Enter New Email: ");
    scanf("%s", newEmail);

    printf("Enter New Address: ");
    scanf(" %[^\n]", newAddress);

    sprintf(query,
    "UPDATE customers SET"
    "namee='%s',"
    "phone='%s',"
    "email='%s',"
    "address='%s'"
    "WHERE phone='%s'",
    newName, newPhone, newEmail, newAddress, searchphone);

    res =PQexec(conn,query);

    if(PQresultStatus(res) == PGRES_COMMAND_OK)
    {
        printf("\nCustomer Details Updated Successfully!\n");
    }
    else
    {
        printf("\nUpdated Failed!\n");
        printf("%s\n",PQerrorMessage(conn));
    }
    PQclear(res);
    break;
case 10:
    printf("\n===== DELETE CUSTOMER =====\n");

    printf("Enter Phone Number: ");
    scanf("%s", searchphone);

    sprintf(query,
        "DELETE FROM customers WHERE phone='%s'",
    searchphone);

    res = PQexec(conn, query);

    if(PQresultStatus(res) == PGRES_COMMAND_OK)
    {
        printf("\nCustomer Deleted Successfully!\n");
    }
    else
    {
        printf("\nDeleted Failed!\n");
        printf("%s",PQerrorMessage(conn));
    }
    PQclear(res);
    break;

case 11:
    printf("\n===== CREATE NEW BANK ACCOUNT =====\n");

    printf("Enter Customer Phone Number: ");
    scanf("%s", searchphone);

    sprintf(query,
    "SELECT customer_id FROM customers WHERE phone = '%s'",
    searchphone);

    res=PQexec(conn, query);

    if(PQresultStatus(res) !=PGRES_TUPLES_OK || PQntuples(res) ==0)
    {
        printf("\nCustomer Not Found!\n");
        PQclear(res);
        break;
    }
    customerId = atoi(PQgetvalue(res,0,0));
    PQclear(res);

    printf("Enter Account Number: ");
    scanf("%s", accountNo);

    printf("Enter Account Type (Savings/Current):");
    scanf("%s", accountType);

    printf("Enter Opening Balance: ");
    scanf("%f", &balance);

    sprintf(query,
    "INSERT INTO accounts(customer_id,account_number,account_type,balance)"
    "VALUES(%d,'%s','%s',%.2f)",
    customerId, accountNo, accountType, balance);

    res=PQexec(conn,query);
    if(PQresultStatus(res)==PGRES_COMMAND_OK)
    {
        printf("\nNew Account Created Successfully");
    }
    else
    {
        printf("\nAccount Creation Failed!\n");
        printf("%s\n",PQerrorMessage(conn));
    }
    PQclear(res);
    break;
case 12:
    printf("\n===== ALL BANK ACCOUNTS =====\n");

    res = PQexec(conn,
    "SELECT c.namee, a.account_number, a.account_type, a.balance "
    "FROM customers c "
    "JOIN accounts a ON c.customer_id = a.customer_id "
    "ORDER BY a.account_number");

    if(PQresultStatus(res) != PGRES_TUPLES_OK)
    {
        printf("Query Failed!\n");
        printf("%s\n", PQerrorMessage(conn));
        PQclear(res);
        break;
    }

    rows = PQntuples(res);

    if(rows == 0)
    {
        printf("\nNo Accounts Found!\n");
    }
    else
    {
        for(i = 0; i < rows; i++)
        {
            printf("\nCustomer Name : %s\n", PQgetvalue(res,i,0));
            printf("Account No    : %s\n", PQgetvalue(res,i,1));
            printf("Account Type  : %s\n", PQgetvalue(res,i,2));
            printf("Balance       : Rs.%s\n", PQgetvalue(res,i,3));
            printf("-------------------------------------\n");
        }
    }

    PQclear(res);
    break;

case 13:

    printf("\n===== SEARCH ACCOUNT =====\n");

    printf("Enter Account Number: ");
    scanf("%s", accountNo);

    sprintf(query,
    "SELECT c.namee, a.account_number, a.account_type, a.balance "
    "FROM customers c "
    "JOIN accounts a ON c.customer_id = a.customer_id "
    "WHERE a.account_number='%s'",
    accountNo);

    res = PQexec(conn, query);

    if(PQresultStatus(res) != PGRES_TUPLES_OK)
    {
        printf("Query Failed!\n");
        printf("%s\n", PQerrorMessage(conn));
        PQclear(res);
        break;
    }

    if(PQntuples(res) == 0)
    {
        printf("\nAccount Not Found!\n");
    }
    else
    {
        printf("\n===== ACCOUNT DETAILS =====\n");
        printf("Customer Name : %s\n", PQgetvalue(res,0,0));
        printf("Account No    : %s\n", PQgetvalue(res,0,1));
        printf("Account Type  : %s\n", PQgetvalue(res,0,2));
        printf("Balance       : Rs.%s\n", PQgetvalue(res,0,3));
    }

    PQclear(res);

    break;

case 14:

    printf("\n===== CLOSE ACCOUNT =====\n");

    printf("Enter Account Number: ");
    scanf("%s", accountNo);

    sprintf(query,
    "DELETE FROM accounts WHERE account_number='%s'",
    accountNo);

    res = PQexec(conn, query);

    if(PQresultStatus(res) == PGRES_COMMAND_OK)
    {
        printf("\nAccount Closed Successfully!\n");
    }
    else
    {
        printf("\nAccount Close Failed!\n");
        printf("%s\n", PQerrorMessage(conn));
    }

    PQclear(res);

    break;

case 15:

    printf("\n===== MINI STATEMENT =====\n");

    printf("Enter Account Number: ");
    scanf("%s", accountNo);

    sprintf(query,
    "SELECT t.transaction_type, t.amount, t.transaction_date "
    "FROM transactions t "
    "JOIN accounts a ON t.account_id = a.account_id "
    "WHERE a.account_number='%s' "
    "ORDER BY t.transaction_date",
    accountNo);

    res = PQexec(conn, query);

    if(PQresultStatus(res) != PGRES_TUPLES_OK)
    {
        printf("Query Failed!\n");
        printf("%s\n", PQerrorMessage(conn));
        PQclear(res);
        break;
    }

    rows = PQntuples(res);

    if(rows == 0)
    {
        printf("\nNo Transactions Found!\n");
    }
    else
    {
        for(i = 0; i < rows; i++)
        {
            printf("\nType   : %s\n", PQgetvalue(res,i,0));
            printf("Amount : Rs.%s\n", PQgetvalue(res,i,1));
            printf("Date   : %s\n", PQgetvalue(res,i,2));
            printf("----------------------------------\n");
        }
    }

    PQclear(res);

    break;
case 16:
    printf("\nThank You!\n");
    break;
default:
    printf("\nInvalid Choice\n");
}
}while (choice !=15);
    PQfinish(conn);
    return 0;
}

