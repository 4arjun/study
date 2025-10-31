#include <stdio.h>

void fifoPageReplacement(int pages[], int n, int framesCount) {
    int frames[10], front = 0, hit = 0, fault = 0, flag, i, j;

    for (i = 0; i < framesCount; i++)
        frames[i] = -1;

    printf("\nPage\tFrames\t\tStatus\n");

    for (i = 0; i < n; i++) {
        flag = 0;

        // Check for page hit
        for (j = 0; j < framesCount; j++) {
            if (frames[j] == pages[i]) {
                flag = 1;
                hit++;
                break;
            }
        }

        // If page not found, replace it using FIFO
        if (flag == 0) {
            frames[front] = pages[i];
            front = (front + 1) % framesCount;
            fault++;
        }

        // Display current frames
        printf("%d\t\t", pages[i]);
        for (j = 0; j < framesCount; j++) {
            if (frames[j] != -1)
                printf("%d ", frames[j]);
            else
                printf("- ");
        }

        if (flag == 1)
            printf("\t\tHit\n");
        else
            printf("\t\tFault\n");
    }

    printf("\nTotal Hits: %d", hit);
    printf("\nTotal Faults: %d\n", fault);
}

int main() {
    int n, framesCount, i;
    int pages[30];

    printf("Enter number of pages: ");
    scanf("%d", &n);

    printf("Enter page reference string: ");
    for (i = 0; i < n; i++)
        scanf("%d", &pages[i]);

    printf("Enter number of frames: ");
    scanf("%d", &framesCount);

    fifoPageReplacement(pages, n, framesCount);

    return 0;
}