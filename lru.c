#include <stdio.h>

int findLRU(int time[], int n) {
    int i, min = time[0], pos = 0;
    for (i = 1; i < n; i++) {
        if (time[i] < min) {
            min = time[i];
            pos = i;
        }
    }
    return pos;
}

void LRU(int pages[], int n, int framesCount) {
    int frames[framesCount], time[framesCount];
    int counter = 0, i, j, hit = 0, flag1, flag2, pos, fault = 0;

    for (i = 0; i < framesCount; i++)
        frames[i] = -1;

    printf("\nPage\tFrames\t\tStatus\n");

    for (i = 0; i < n; i++) {
        flag1 = flag2 = 0;

        // Check for hit
        for (j = 0; j < framesCount; j++) {
            if (frames[j] == pages[i]) {
                counter++;
                hit++;
                flag1 = flag2 = 1;
                time[j] = counter;
                break;
            }
        }

        // Check for empty frame
        if (flag1 == 0) {
            for (j = 0; j < framesCount; j++) {
                if (frames[j] == -1) {
                    counter++;
                    frames[j] = pages[i];
                    time[j] = counter;
                    fault++;
                    flag2 = 1;
                    break;
                }
            }
        }

        // Replace least recently used
        if (flag2 == 0) {
            pos = findLRU(time, framesCount);
            counter++;
            frames[pos] = pages[i];
            time[pos] = counter;
            fault++;
        }

        // Print current state
        printf("%d\t", pages[i]);
        for (j = 0; j < framesCount; j++) {
            if (frames[j] != -1)
                printf("%d ", frames[j]);
            else
                printf("- ");
        }

        if (flag1 == 1)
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

    LRU(pages, n, framesCount);

    return 0;
}