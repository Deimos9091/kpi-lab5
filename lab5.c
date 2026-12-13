#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_N 10

void print_matrix(int A[MAX_N][MAX_N], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%5d ", A[i][j]);
        }
        printf("\n");
    }
}

void print_anti_diagonal(int A[MAX_N][MAX_N], int n) {
    for (int k = 0; k < n; k++) {
        printf("%d (A[%d][%d])  ", A[n - 1 - k][k], n - 1 - k, k);
    }
    printf("\n");
}

int main(void) {
    int n, mode;
    int A[MAX_N][MAX_N];

    srand((unsigned int)time(NULL));

    printf("Vvedit rozmir kvadratnoi matrytsi n (7..10, dlia testiv 2..10): ");
    if (scanf("%d", &n) != 1 || n < 2 || n > MAX_N) {
        printf("Pomylka: rozmir n maye buty vid 2 do %d.\n", MAX_N);
        return 1;
    }

    printf("Oberit rezhym zapovnennia matrytsi:\n");
    printf("1 - Vruchnu\n");
    printf("2 - Test 1: pobichna diagonal vzhe vidsortovana za nezmenshennyam\n");
    printf("3 - Test 2: pobichna diagonal nevidsortovana (vypadkovi chysla)\n");
    printf("4 - Test 3: pobichna diagonal oberneno vidsortovana (za spadannyam)\n");
    printf("Vash vybir: ");
    if (scanf("%d", &mode) != 1 || mode < 1 || mode > 4) {
        printf("Pomylka vyboru rezhymu.\n");
        return 1;
    }

    if (mode == 1) {
        printf("Vvedit elementy matrytsi A[%d][%d] (tsili chysla):\n", n, n);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (scanf("%d", &A[i][j]) != 1) {
                    printf("Pomylka vvedennia elementa.\n");
                    return 1;
                }
            }
        }
    } else {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                A[i][j] = 0;
            }
        }

        if (mode == 2) {
            for (int k = 0; k < n; k++) {
                A[n - 1 - k][k] = (k + 1) * 10;
            }
        } else if (mode == 3) {
            for (int k = 0; k < n; k++) {
                A[n - 1 - k][k] = 10 + rand() % 90;
            }
        } else if (mode == 4) {
            for (int k = 0; k < n; k++) {
                A[n - 1 - k][k] = (n - k) * 10;
            }
        }
    }

    printf("\nPochatkova matrytsia A[%d][%d]:\n", n, n);
    print_matrix(A, n);

    printf("\nPobichna diagonal DO sortuvannia (vid nyzhnoho livoho kuta):\n");
    print_anti_diagonal(A, n);

    int bound = n - 1;
    int passes = 0;
    int comparisons = 0;
    int swaps = 0;

    while (bound > 0) {
        passes++;
        int last_swap = 0;

        for (int k = 0; k < bound; k++) {
            comparisons++;
            int r1 = n - 1 - k;
            int c1 = k;
            int r2 = n - 1 - (k + 1);
            int c2 = k + 1;

            if (A[r1][c1] > A[r2][c2]) {
                int temp = A[r1][c1];
                A[r1][c1] = A[r2][c2];
                A[r2][c2] = temp;
                last_swap = k;
                swaps++;
            }
        }

        bound = last_swap;
    }

    printf("\nMatrytsia A[%d][%d] PISLIA sortuvannia pobichnoi diagonali:\n", n, n);
    print_matrix(A, n);

    printf("\nPobichna diagonal PISLIA sortuvannia (za nezmenshennyam):\n");
    print_anti_diagonal(A, n);

    printf("\nStatystyka roboty Algorytmu N3:\n");
    printf("Kilkist prokhodiv (zovnishnikh iteratsiy): %d\n", passes);
    printf("Kilkist porivnian: %d\n", comparisons);
    printf("Kilkist obminiv (perestanovok): %d\n", swaps);

    return 0;
}