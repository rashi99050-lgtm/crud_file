#include <stdio.h>
#include <mysql.h>

#define DB_HOST "localhost"
#define DB_USER "root"
#define DB_PASS "sweety0126"
#define DB_NAME "user"

int main() {
    MYSQL *conn;
    MYSQL_RES *res;
    MYSQL_ROW row;

    printf("Content-Type: text/html; charset=UTF-8\n\n");

    conn = mysql_init(NULL);
    if (!mysql_real_connect(
            conn,
            DB_HOST,
            DB_USER,
            DB_PASS,
            DB_NAME,
            0, NULL, 0)) {
        printf("Database connection failed");
        return 0;
    }

    mysql_query(conn, "SELECT * FROM users");
    res = mysql_store_result(conn);

    printf("<table border='1' cellpadding='5'>");
    printf("<tr><th>ID</th><th>Name</th><th>Email</th><th>Action</th></tr>");

    while ((row = mysql_fetch_row(res))) {
        printf("<tr>");
        printf("<td>%s</td><td>%s</td><td>%s</td>", row[0], row[1], row[2]);
        printf("<td>");
        printf("<a href='/cgi-bin/edit.cgi?id=%s'>Edit</a> | ", row[0]);
        printf("<a href='/cgi-bin/delete.cgi?id=%s'>Delete</a>", row[0]);
        printf("</td>");
        printf("</tr>");
    }

    printf("</table>");

    mysql_free_result(res);
    mysql_close(conn);
    return 0;
}
