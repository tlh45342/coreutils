/* Blackjack port: system identity until the uname syscall is available. */
extern int blackjack_write(int fd, char *buf, int len);
extern int blackjack_read(int fd, char *buf, int len);
extern int blackjack_open(char *path, int flags);
extern int blackjack_close(int fd);
extern int blackjack_getargs(char *buf, int len);

int print_field(int s, int len, int printed)
{
    if (printed) blackjack_write(1, " ", 1);
    blackjack_write(1, s, len);
    return 1;
}

int main(void)
{
    char args[256];
    char host[128];
    int i;
    int fd;
    int len;
    int s;
    int n;
    int r;
    int v;
    int m;
    int o;
    int printed;
    s = 0; n = 0; r = 0; v = 0; m = 0; o = 0;
    printed = 0;
    blackjack_getargs(args, 256);
    i = 0;
    while (args[i] != 0) {
        if (args[i] == 32) break;
        i = i + 1;
    }
    while (args[i] != 0) {
        while (args[i] == 32) i = i + 1;
        if (args[i] == 0) break;
        if (args[i] != 45) {
            blackjack_write(2, "uname: invalid argument\n", 24);
            return 1;
        }
        i = i + 1;
        if (args[i] == 0) return 1;
        if (args[i] == 32) return 1;
        while (args[i] != 0) {
            if (args[i] == 32) break;
            if (args[i] == 97) {
                s = 1; n = 1; r = 1; v = 1; m = 1; o = 1;
            } else if (args[i] == 115) s = 1;
            else if (args[i] == 110) n = 1;
            else if (args[i] == 114) r = 1;
            else if (args[i] == 118) v = 1;
            else if (args[i] == 109) m = 1;
            else if (args[i] == 111) o = 1;
            else {
                blackjack_write(2, "uname: invalid option\n", 22);
                return 1;
            }
            i = i + 1;
        }
    }
    if (s+n+r+v+m+o == 0) s = 1;
    if (s) printed = print_field("Blackjack", 9, printed);
    if (n) {
        len = 0;
        fd = blackjack_open("/etc/hostname", 0);
        if (fd >= 0) {
            len = blackjack_read(fd, host, 127);
            blackjack_close(fd);
        }
        if (len > 0) {
            i = 0;
            while (i < len) {
                if (host[i] == 10) break;
                if (host[i] == 13) break;
                i = i + 1;
            }
            host[i] = 0;
            if (i > 0) printed = print_field(host, i, printed);
            else printed = print_field("unknown", 7, printed);
        } else printed = print_field("unknown", 7, printed);
    }
    if (r) printed = print_field("unknown", 7, printed);
    if (v) printed = print_field("unknown", 7, printed);
    if (m) printed = print_field("t32", 3, printed);
    if (o) printed = print_field("Blackjack", 9, printed);
    blackjack_write(1, "\n", 1);
    return 0;
}
