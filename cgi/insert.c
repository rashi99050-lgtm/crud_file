#include <stdio.h>
#include <stdlib.h>
#include <mysql.h>

#define DB_HOST "localhost"
#define DB_USER "root"
#define DB_PASS "sweety0126"
#define DB_NAME "user"

int main() {
    char name[100], email[100];
    sscanf(getenv("QUERY_STRING"), "name=%[^&]&email=%s", name, email);

    MYSQL *conn = mysql_init(NULL);
    mysql_real_connect(conn, DB_HOST, DB_USER, DB_PASS, DB_NAME, 0, NULL, 0);

    char query[300];
    sprintf(query, "INSERT INTO users(name,email) VALUES('%s','%s')", name, email);
    mysql_query(conn, query);

    mysql_close(conn);

    printf("Content-type:text/html\n\n");
    printf("<script>location.href='/index.html';</script>");
    return 0;
}
