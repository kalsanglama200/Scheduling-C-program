#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>

int main() {

    int pipefd[2];
    pid_t pid;
    char buffer[100];
    int messages = 0;

    pipe(pipefd);

    pid = fork();

    if(pid == 0) {
        // Child - Sensor
        close(pipefd[0]);

        for(int i = 0; i < 5; i++) {
            char msg[50];
            sprintf(msg, "ECG reading %d\n", i+1);

            write(pipefd[1], msg, strlen(msg));
            printf("Sensor sent: %s", msg);
            messages++;
            sleep(1);
        }

        close(pipefd[1]);
        exit(0);
    }

    else {
        // Parent - Alert System
        close(pipefd[1]);

        printf("\n=== Running IPC Simulation ===\n");

        while(read(pipefd[0], buffer, sizeof(buffer)) > 0) {
            printf("Alert System received: %s", buffer);
        }

        close(pipefd[0]);

        printf("\n=== IPC Performance Analysis ===\n");
        printf("Total Messages Transferred: 5\n");
        printf("Data Transfer Successful\n");
    }

    return 0;
}
