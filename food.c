
#define _GNU_SOURCE
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

#define F "data/donations.txt"

int load(char *b) {
    int fd = open(F, O_RDONLY);
    int n = (fd < 0) ? 0 : read(fd, b, 4095);

    if (fd >= 0) close(fd);
    if (n < 0) n = 0;

    b[n] = '\0';
    return n;
}

int main() {
    char b[4096], out[8192], line[256];
    char key[30], donor[30], food[30], cat[20], loc[40], date[15], status[15];
    int ch, qty, id, n, found;

    mkdir("data", 0755);

    while (1) {
        printf("\n1.Add 2.View 3.Search 4.Update 5.Exit\nChoice: ");

        if (scanf("%d", &ch) != 1) {
            puts("Invalid choice");
            while (getchar() != '\n');
            continue;
        }

        if (ch == 5) break;

        if (ch == 1) {
            printf("Donor Food Category Qty Location Expiry: ");

            if (scanf("%29s %29s %19s %d %39s %14s",
                donor, food, cat, &qty, loc, date) != 6 || qty <= 0 ||
                strlen(date) != 10 || date[2] != '-' || date[5] != '-') {
                puts("Invalid input");
                while (getchar() != '\n');
                continue;
            }

            load(b);
            id = 1;
            for (char *p = b; *p; p++)
                if (*p == '\n') id++;

            n = snprintf(line, sizeof line,
                "%d|%s|%s|%s|%d|%s|%s|Available\n",
                id, donor, food, cat, qty, loc, date);

            int fd = open(F, O_WRONLY | O_CREAT | O_APPEND, 0644);

            if (fd < 0) perror("open");
            else {
                if (write(fd, line, n) == n)
                    printf("Saved! ID=%d\n", id);
                else perror("write");

                close(fd);
            }
        }

        else if (ch == 2) {
            if (load(b) > 0) puts(b);
            else puts("No records");
        }

        else if (ch == 3) {
            printf("Food name: ");
            scanf("%29s", key);
            load(b);

            found = 0;
            char *p = strtok(b, "\n");

            while (p) {
                char name[30];

                if (sscanf(p, "%*[^|]|%*[^|]|%29[^|]", name) == 1 &&
                    strcasestr(name, key)) {
                    puts(p);
                    found = 1;
                }

                p = strtok(NULL, "\n");
            }

            if (!found) puts("Not found");
        }

        else if (ch == 4) {
            printf("Donation ID and new status: ");

            if (scanf("%d %14s", &id, status) != 2 ||
                (strcmp(status,"Available") && strcmp(status,"Picked") &&
                 strcmp(status,"Completed"))) {
                puts("Invalid input");
                continue;
            }

            load(b);
            out[0] = '\0';
            found = 0;

            char *p = strtok(b, "\n");

            while (p) {
                int old;
                char *last;

                if (sscanf(p, "%d|", &old) == 1 && old == id &&
                    (last = strrchr(p, '|'))) {
                    *last = '\0';
                    found = 1;
                    snprintf(line, sizeof line, "%s|%s", p, status);
                    p = line;
                }

                strncat(out, p, sizeof(out) - strlen(out) - 2);
                strncat(out, "\n", sizeof(out) - strlen(out) - 1);

                p = strtok(NULL, "\n");
            }

            if (!found) puts("ID not found");
            else {
                int fd = open(F, O_WRONLY | O_TRUNC);

                if (fd < 0) perror("open");
                else {
                    if (write(fd, out, strlen(out)) == (ssize_t)strlen(out))
                        puts("Updated!");
                    else perror("write");

                    close(fd);
                }
            }
        }

        else puts("Invalid choice");
    }

    return 0;
}
