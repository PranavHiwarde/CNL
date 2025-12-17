#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int s, c;
    struct sockaddr_in addr;
    char msg[50];

    s = socket(AF_INET, SOCK_STREAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(s, (struct sockaddr*)&addr, sizeof(addr));
    listen(s, 1);

    printf("Server waiting...\n");
    c = accept(s, NULL, NULL);

    recv(c, msg, sizeof(msg), 0);
    printf("Client: %s\n", msg);

    send(c, "Hello Client", 12, 0);

    close(c);
    close(s);
    return 0;
}
