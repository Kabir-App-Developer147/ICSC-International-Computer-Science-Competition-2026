#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_N 51

void generate_shape(int n, const char* shape, int grid[MAX_N][MAX_N]) {
    int i, j;
    int center = n / 2;
    int is_checker = (strcmp(shape, "checkerboard") == 0); // flag to avoid repeated strcmp

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            int di = i - center < 0 ? center - i : i - center; // manual abs for C99
            int dj = j - center < 0 ? center - j : j - center; // manual abs for C99
            grid[i][j] = is_checker ? (i + j) % 2 : (di + dj <= center); // single expression for both shapes
        }
    }
}

int main() {
    int i, j, n;
    char shape[20];
    int grid[MAX_N][MAX_N] = {0};

    printf("Enter 'n' and shape  (diamond/checkerboard): "); // prompt user for input 
    
    if (scanf("%d", &n) != 1) {
        fprintf(stderr, "Error: Failed to read grid size\n");
        return 1;
    }
    if (scanf("%s", shape) != 1) {
        fprintf(stderr, "Error: Failed to read shape\n");
        return 1;
    }

    generate_shape(n, shape, grid);

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (j > 0) printf(" ");
            printf("%d", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}