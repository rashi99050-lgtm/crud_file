C CRUD Application using MySQL on macOS (M2)

1. Install MySQL:
   brew install mysql
   brew services start mysql

2. Enable Apache & CGI

3. Copy files:
   html/index.html -> /Library/WebServer/Documents/
   cgi/*.c -> /Library/WebServer/CGI-Executables/

4. Compile CGI:
   gcc file.c -o file.cgi $(mysql_config --cflags --libs)

5. Access:
   http://localhost/index.html
