// Stop and Wait - gcc stop_wait.c -o stop_wait
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int frames, loss;
    printf("Enter frames: "); scanf("%d", &frames);
    printf("Loss probability (0-100%%): "); scanf("%d", &loss);
    srand(time(NULL));

    int total_sent = 0;
    for (int i = 0; i < frames; ) {
        printf("Sending Frame %d... ", i);
        total_sent++;
        if (rand() % 100 < loss) {
            printf("LOST! Timeout. Retransmitting.\n");
        } else {
            printf("ACK %d received.\n", i);
            i++;
        }
    }
    printf("\nTotal transmissions: %d | Efficiency: %.1f%%\n",
           total_sent, (float)frames/total_sent*100);
}
