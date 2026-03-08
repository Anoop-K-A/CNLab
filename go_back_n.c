// Go-Back-N ARQ - gcc go_back_n.c -o go_back_n
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int frames, window, loss;
    printf("Enter frames: ");  scanf("%d", &frames);
    printf("Window size: ");   scanf("%d", &window);
    printf("Loss %% (0-100): "); scanf("%d", &loss);
    srand(time(NULL));

    int i = 0, total_sent = 0;
    while (i < frames) {
        int end = (i + window < frames) ? i + window : frames;
        printf("\n[Window: %d to %d]\n", i, end-1);

        int error = -1;
        for (int j = i; j < end; j++) {
            printf("  Sent Frame %d", j); total_sent++;
            if (rand() % 100 < loss) {
                printf(" --> ERROR!\n");
                error = j; break;
            }
            printf(" --> ACK %d\n", j);
        }

        if (error != -1) {
            printf("  Go back to Frame %d\n", error);
            i = error;
        } else {
            i = end;
        }
    }
    printf("\nDone! Total sent: %d | Efficiency: %.1f%%\n",
           total_sent, (float)frames/total_sent*100);
}
