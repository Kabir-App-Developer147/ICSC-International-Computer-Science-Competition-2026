#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EVENTS 1000

/* safe comparison by frame number, avoids integer overflow */
int cmp(const void* a, const void* b) {
    int fa = ((int*)a)[1];
    int fb = ((int*)b)[1];
    return (fa > fb) - (fa < fb);
}

/**
 * @param events     Array of [player, frame, attack_value]
 * @param numEvents  Number of events
 * @param H          Starting HP for both players
 * @param hp1_out    Output: Player 1 HP (clamped to min 0)
 * @param hp2_out    Output: Player 2 HP (clamped to min 0)
 */
void processGame(int events[][3], int numEvents, int H, int* hp1_out, int* hp2_out) {
    int hp[2];
    hp[0] = H; // player 1 starts with full HP
    hp[1] = H; // player 2 starts with full HP

    // sort all events by frame so we can process them in chronological order
    qsort(events, numEvents, sizeof(events[0]), cmp);

    int i = 0;
    while (i < numEvents) {
        int current_frame = events[i][1]; // mark the start of a new frame
        int j = i;

        // advance j until we reach an event on a different frame
        while (j < numEvents && events[j][1] == current_frame)
            j++;

        // apply every hit in this frame before any KO check
        int k;
        for (k = i; k < j; k++) {
            int opponent = events[k][0] == 1 ? 1 : 0; // player 1 damages index 1, player 2 damages index 0
            hp[opponent] -= events[k][2];              // apply damage to the correct player
        }

        // clamp both players once per frame rather than after every hit
        if (hp[0] < 0) hp[0] = 0;
        if (hp[1] < 0) hp[1] = 0;

        // only check for KO once all hits on this frame have been applied
        if (hp[0] <= 0 || hp[1] <= 0)
            break;

        i = j; // move to the next frame batch
    }

    *hp1_out = hp[0]; // write player 1 final HP to output
    *hp2_out = hp[1]; // write player 2 final HP to output
}


/* --- Main execution block. DO NOT MODIFY --- */
int main() {
    int H, n;
    int events[MAX_EVENTS][3];

    printf("Enter starting HP, number of events, then each event as (player frame attack):\n"); // prompt user for input

    if (scanf("%d", &H) != 1) { fprintf(stderr, "Error reading H\n"); return 1; }
    if (scanf("%d", &n) != 1) { fprintf(stderr, "Error reading n\n"); return 1; }

    for (int i = 0; i < n; i++) {
        if (scanf("%d %d %d", &events[i][0], &events[i][1], &events[i][2]) != 3) {
            fprintf(stderr, "Error reading event\n");
            return 1;
        }
    }
    int hp1, hp2;
    processGame(events, n, H, &hp1, &hp2);
    printf("%d %d\n", hp1, hp2);

    return 0;
}