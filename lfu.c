#include <stdio.h>

int findLFU(int freq[], int time[], int n) {
    int i, minFreq = freq[0], pos = 0;
    for (i = 1; i < n; i++) {
        if (freq[i] < minFreq) {
            minFreq = freq[i];
            pos = i;
        }
        // If same frequency, choose least recently used
        else if (freq[i] == minFreq && time[i] < time[pos]) {
            pos = i;
        }
    }
    return pos;
}

void LFU(int pages[], int n, int framesCount) {
    int frames[10], freq[10], time[10];
    int counter = 0, i, j, pos, flag1, flag2, hit = 0, fault = 0;

    // Initialize frames and frequency arrays
    for (i = 0; i < framesCount; i++) {
        frames[i] = -1;
        freq[i] = 0;
        time[i] = 0;
    }

    printf("\nPage\tFrames\t\t\tStatus\n");

    for (i = 0; i < n; i++) {
        flag1 = flag2 = 0;

        // Check for hit
        for (j = 0; j < framesCount; j++) {
            if (frames[j] == pages[i]) {
                freq[j]++;
                counter++;
                time[j] = counter;
                hit++;
                flag1 = flag2 = 1;
                break;
            }
        }

        // If page not found, check for empty frame
        if (flag1 == 0) {
            for (j = 0; j < framesCount; j++) {
                if (frames[j] == -1) {
                    frames[j] = pages[i];
                    freq[j] = 1;
                    counter++;
                    time[j] = counter;
                    fault++;
                    flag2 = 1;
                    break;
                }
            }
        }

        // If all frames full, replace least frequently used
        if (flag2 == 0) {
            pos = findLFU(freq, time, framesCount);
            frames[pos] = pages[i];
            freq[pos] = 1;       // reset frequency
            counter++;
            time[pos] = counter; // mark as recently used
            fault++;
        }

        // Print current status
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

    LFU(pages, n, framesCount);

    return 0;
}