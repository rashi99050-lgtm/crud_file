#include <stdio.h>
#include <stdlib.h>
#include <mysql.h>

#define DB_HOST "localhost"
#define DB_USER "root"
#define DB_PASS "sweety0126"
#define DB_NAME "user"

int main() {
    int id;
    sscanf(getenv("QUERY_STRING"), "id=%d", &id);

    MYSQL *conn;
    MYSQL_RES *res;
    MYSQL_ROW row;

    printf("Content-type:text/html\n\n");

    conn = mysql_init(NULL);
    mysql_real_connect(conn, DB_HOST, DB_USER, DB_PASS, DB_NAME, 0, NULL, 0);

    char query[100];
    sprintf(query, "SELECT * FROM users WHERE id=%d", id);
    mysql_query(conn, query);

    res = mysql_store_result(conn);
    row = mysql_fetch_row(res);

    printf("<form action='/cgi-bin/update.cgi' method='get'>");
    printf("<input type='hidden' name='id' value='%s'>", row[0]);
    printf("Name: <input type='text' name='name' value='%s'><br>", row[1]);
    printf("Email: <input type='text' name='email' value='%s'><br>", row[2]);
    printf("<input type='submit' value='Update'>");
    printf("</form>");

    mysql_close(conn);
    return 0;
}
