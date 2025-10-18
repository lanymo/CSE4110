/**************************************************
 * Title: DatabaseSystem - Project 2 Example
 * Summary: blah blah
 *  |Date              |Author             |Version
    |2024-12-31        |Gildong Hong       |1.0.0
**************************************************/



#include <stdio.h>
#include <string.h>
#include "mysql.h"


#define _CRT_SECURE_NO_WARNINGS

#pragma comment(lib, "libmysql.lib")

const char* host = "localhost"; // change if necessary
const char* user = "root";      // change if necessary
const char* pw = "Mien82730!";       // change if necessary
const char* db = "db";

#define MAX_LEN			13000

char line[MAX_LEN];
FILE* fp;
int table;
int tuple;

MYSQL* connection = NULL;

int init() {
    char* query;
    int state = 0;
    table = atoi(fgets(line, MAX_LEN, fp));
    tuple = atoi(fgets(line, MAX_LEN, fp));

    for (int i = 0; i < table; i++) {
        query = fgets(line, MAX_LEN, fp);
        state = mysql_query(connection, query);
        puts(query);
        if (state != 0) {
            printf("CREATE TABLE ERROR: %s\n", query);
            return 1;
        }
    }

    for (int i = 0; i < tuple; i++) {
        query = fgets(line, MAX_LEN, fp);
        state = mysql_query(connection, query);
        puts(query);
        if (state != 0) {
            printf("INSERT TABLE ERROR: %s\n", query);
            return 1;
        }
    }
    
    return 0;
}

void exe_q(const char* query) {
    int state = mysql_query(connection, query);
    if (state != 0) {
        printf("Query execution error: %s\n", mysql_error(connection));
    }
    else {
        MYSQL_RES* result = mysql_store_result(connection);
        if (result) {
            int num_fields = mysql_num_fields(result);
            MYSQL_ROW row;
            while ((row = mysql_fetch_row(result))); {
                for (int i = 0; i < num_fields; i++) {
                    printf("%s\t", row[i] ? row[i] : "NULL");
                }
                printf("\n");
            }
            mysql_free_result(result);
        }
    }
}

void query1() {
    const char* query = "SELECT Property_ID, District FROM Property WHERE District = 'Mapo';";
    exe_q(query);
}

void query1_1() {
    const char* query = "SELECT Property_ID, District, Price FROM Property WHERE District = 'Mapo' AND Price BETWEEN 1000000000 AND 1500000000;";
    exe_q(query);
}

void query2() {
    const char* query = "SELECT Property_ID, District FROM Property WHERE District = '8th school district';";
    exe_q(query);
}

void query2_1() {
    const char* query = "SELECT Property_ID, District, num_of_bedroom, num_of_bathroom FROM Property WHERE District = '8th school district' AND num_of_bedroom >= 4 AND num_of_bathroom >= 2;";
    exe_q(query);
}

void query3() {
    const char* query = "SELECT a.Name, COUNT(s.Sale_ID) AS SalesCount, SUM(s.Price) AS TotalSales FROM Sales s JOIN Agent a ON s.Agent_ID = a.Agent_ID WHERE YEAR(s.Date) = 2022 GROUP BY a.Name ORDER BY TotalSales DESC LIMIT 1;";
    exe_q(query);
}

void query3_1(int k) {
    char query[256];
    snprintf(query, sizeof(query), "SELECT a.Name, COUNT(s.Sale_ID) AS SalesCount, SUM(s.Price) AS TotalSales FROM Sales s JOIN Agent a ON s.Agent_ID = a.Agent_ID WHERE YEAR(s.Date) = 2023 GROUP BY a.Name ORDER BY TotalSales DESC LIMIT %d;", k);
    exe_q(query);
}

void query3_2() {
    const char* query = "SELECT a.Name, COUNT(s.Sale_ID) AS SalesCount, SUM(s.Price) AS TotalSales FROM Sales s JOIN Agent a ON s.Agent_ID = a.Agent_ID WHERE YEAR(s.Date) = 2021 GROUP BY a.Name ORDER BY TotalSales ASC LIMIT (SELECT COUNT(DISTINCT Agent_ID) * 0.1 FROM Sales WHERE YEAR(Date) = 2021);";
    exe_q(query);
}

void query4() {
    const char* query = "SELECT a.Name, AVG(s.Price) AS AvgPrice, AVG(DATEDIFF(s.Date, l.List_Date)) AS AvgTimeOnMarket FROM Sales s JOIN Agent a ON s.Agent_ID = a.Agent_ID JOIN Lists l ON s.Property_ID = l.Property_ID WHERE YEAR(s.Date) = 2022 GROUP BY a.Name;";
    exe_q(query);
}

void query4_1() {
    const char* query = "SELECT a.Name, MAX(s.Price) AS MaxPrice FROM Sales s JOIN Agent a ON s.Agent_ID = a.Agent_ID WHERE YEAR(s.Date) = 2023 GROUP BY a.Name;";
    exe_q(query);
}

void query4_2() {
    const char* query = "SELECT a.Name, MAX(DATEDIFF(s.Date, l.List_Date)) AS MaxTimeOnMarket FROM Sales s JOIN Agent a ON s.Agent_ID = a.Agent_ID JOIN Lists l ON s.Property_ID = l.Property_ID GROUP BY a.Name;";
    exe_q(query);
}

void query5() {
    const char* query = "SELECT p.Property_ID, p.Photo_Type, p.Price FROM Property p WHERE p.Price = (SELECT MAX(Price) FROM Property WHERE num_of_bedroom = 1) OR p.Price = (SELECT MAX(Price) FROM Property WHERE num_of_bedroom = 2) OR p.Price = (SELECT MAX(Price) FROM Property WHERE num_of_bedroom > 2);";
    exe_q(query);
}

void query6() {
    const char* query = "INSERT INTO Sales (Sale_ID, Date, Buyer_Agent, Customer_ID, Agent_ID, Property_ID, Price) VALUES (3, '2023-06-01', 'Agent C', 3, 2, 3, 1800000000);";
    exe_q(query);
}

void query7() {
    const char* query = "INSERT INTO Agent (Agent_ID, Name) VALUES (3, 'Agent C');";
    exe_q(query);
}

void Interface() {
    while (1) {
        int select = -1;
        int sub_sel = -1;
        int isEnd = 0;
        int re = 0;
        int k;

        printf("\n---------- SELECT QUERY TYPES ----------\n\n");
        printf("1. TYPE 1\n");
        printf("2. TYPE 2\n");
        printf("3. TYPE 3\n");
        printf("4. TYPE 4\n");
        printf("5. TYPE 5\n");
        printf("6. TYPE 6\n");
        printf("7. TYPE 7\n");
        printf("0. QUIT\n");
        printf("\nSelect type: ");
        scanf("%d", &select);

        switch (select) {
        case 1:
            printf("\n---------- TYPE 1 ----------\n\n");
            printf("***Find address of homes for sale in the district \"Mapo.\" ***\n");

            query1();

            printf("\n---------- Subtypes in TYPE 1 ----------\n\n");
            printf("1. TYPE 1-1\n");
            scanf("Select type ('0': back to QUERY SELECT) : %d", &sub_sel);

            if (sub_sel == 0) {
                re = 1;
            }
            else if (sub_sel == 1) {
                printf("\n---------- TYPE 1-1 ----------\n\n");
                printf("find the costing between 1,000,000,000 won and 1,500,000,000 won\n");
                query1_1();
            }
            else {
                printf("\nThere is no type\n");
                scanf("Select again : %d", &sub_sel);
            }

            if (re) {
                break;
            }

            break;
        case 2:
            printf("\n---------- TYPE 2 ----------\n\n");
            printf("** Find the address of homes for sale in the 8th school district **\n");

            query2();


            printf("\n---------- Subtypes in TYPE 2 ----------\n\n");
            printf("1. TYPE 2-1\n");
            scanf("Select type ('0': back to QUERY SELECT) : %d", &sub_sel);

            if (sub_sel == 0) {
                re = 1;
            }
            else if (sub_sel == 1) {
                printf("\n---------- TYPE 2-1 ----------\n\n");
                printf("**find properties with 4 or more bedrooms and 2 bathrooms**\n");
                query2_1();
            }
            else {
                printf("\nThere is no type\n");
                scanf("Select again : %d", &sub_sel);
            }

            if (re) {
                break;
            }

            break;
        case 3:
            printf("\n---------- TYPE 3 ----------\n\n");
            printf("** Find the name of agent who has sold the most properties in the year 2022 by total won value **\n");

            query3();


            printf("\n---------- Subtypes in TYPE 3 ----------\n\n");
            printf("1. TYPE 3-1\n2. TYPE 3-2\n");
            scanf("Select type ('0': back to QUERY SELECT) : %d", &sub_sel);

            if (sub_sel == 0) {
                re = 1;
            }
            else if (sub_sel == 1) {
                printf("\n---------- TYPE 3-1 ----------\n\n");
                printf("** Then find the top k agents in the year 2023 by total won value. **\n");
                scanf("Which K? : %d", &k);
                query3_1(k);
            }
            else if (sub_sel == 2) {
                printf("\n---------- TYPE 3-2 ----------\n\n");
                printf("** then find the bottom 10% agents in the year 2021 by total won value. **\n");
                query3_2();
            }
            else {
                printf("\nThere is no type\n");
                scanf("Select again : %d", &sub_sel);
            }

            if (re) {
                break;
            }
            break;
        case 4:
            printf("\n---------- TYPE 4 ----------\n\n");
            printf("**For each agent, compute the average selling price of properties sold in 2022, and the average time the property was on the market.**\n");
            
            query4();

            printf("\n---------- Subtypes in TYPE 4 ----------\n\n");
            printf("1. TYPE 4-1\n2. TYPE 4-2\n");
            scanf("Select type ('0': back to QUERY SELECT) : %d", &sub_sel);


            if (sub_sel == 0) {
                re = 1;
            }
            else if (sub_sel == 1) {
                printf("\n---------- TYPE 4-1 ----------\n\n");
                printf("** Then find the top k agents in the year 2023 by total won value. **\n");
                scanf("Which K? : %d", &k);
                query3_1(k);
            }
            else if (sub_sel == 2) {
                printf("\n---------- TYPE 4-2 ----------\n\n");
                printf("** then find the bottom 10% agents in the year 2021 by total won value. **\n");
                query3_2();
            }
            else {
                printf("\nThere is no type\n");
                scanf("Select again : %d", &sub_sel);
            }

            if (re) {
                break;
            }

            break;
        case 5:
            printf("\n---------- TYPE 5 ----------\n\n");
            printf("** Show photos of the most expensive studio,\none-bedroom, multi-bedroom apartments, and detached house(s), respectively, from the database.**\n");

            query5();
            break;
        case 6:
            printf("\n---------- TYPE 6 ----------\n\n");
            printf("** Record the sale of a property that had been listed as being available. **\n");

            query6();
            break;
        case 7:
            printf("\n---------- TYPE 7 ----------\n\n");
            printf("**Add a new agent **\n");

            query7();

            break;
        case 0:
            isEnd = 1;
            break;
        }

        if (isEnd) {
            break;
        }
    }
}

int main(void) {
    MYSQL conn;
    MYSQL_RES* sql_result;
    MYSQL_ROW sql_row;
    FILE* fp = fopen("CRUD.txt", "rt");    // open CRUD file. //file stream 생성
    char line[MAX_LEN];

    if (mysql_init(&conn) == NULL)
        printf("mysql_init() error!");

    connection = mysql_real_connect(&conn, host, user, pw, NULL, 3306, (const char*)NULL, 0);   // the first NULL can be replaced to an existing db instance.
    if (connection == NULL) {
        printf("%d ERROR : %s\n", mysql_errno(&conn), mysql_error(&conn));
        return 1;
    }
    else {
        printf("Connection Succeed\n\n");

        while (fgets(line, sizeof(line), fp) != NULL) {
            /*특정 문자열 인식 -> 그 앞까지 읽을 수 있도록
                delete 수행을 멈추기 위해서
            */
            if (!strcmp(line, "$$$\n"))      // read lines from CRUD file, '$$$' separates CREATE / DELETE parts.
                break;
            mysql_query(connection, line);
        }

        if (mysql_select_db(&conn, "project")) {
            printf("%d ERROR : %s\n", mysql_errno(&conn), mysql_error(&conn));
            return 1;
        }

        /*명시되어 있는 쿼리 작성 후 sever에 전송, result 출력*/

        if (init() != 0) {
            printf("Initialization failed\n");
            return 1;
        }


        Interface();

        const char* query = "select * from customer";
        int state = 0;

        // comment out if you want to persist example db instance.
        while (fgets(line, sizeof(line), fp) != NULL)
            mysql_query(connection, line);			// these are DELETEs & DROPs.

        mysql_close(connection);
    }

    fclose(fp);

    return 0;
}
