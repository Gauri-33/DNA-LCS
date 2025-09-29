#include <stdio.h>
#include <string.h>

#define MAX 100

void printDirectionMatrix(int dp[MAX][MAX], char dir[MAX][MAX], int m, int n) {
    printf("\nCost Matrix (with directions):\n");
    for (int i = 0; i <= m; i++) {
        for (int j = 0; j <= n; j++) {
            if (i == 0 || j == 0) {
                printf("%2d   ", dp[i][j]);
            } else {
                printf("%2d%c  ", dp[i][j], dir[i][j]);
            }
        }
        printf("\n");
    }
}

void backtrackLCS(char X[], char Y[], int m, int n, char dir[MAX][MAX], char LCS[]) {
    int i = m, j = n, index = 0;
    char temp[MAX];
    while (i > 0 && j > 0) {
        if (dir[i][j] == 'D') {
            temp[index++] = X[i - 1];
            i--; j--;
        } else if (dir[i][j] == 'U') {
            i--;
        } else {
            j--;
        }
    }
    int k;
    for (k = 0; k < index; k++) {
        LCS[k] = temp[index - k - 1];
    }
    LCS[k] = '\0';
}

int main() {
    char X[] = "AGCCCTAAGGGCTACCTAGCTT";
    char Y[] = "GACAGCCTACAAGCGTTAGCTTG";
    int m = strlen(X);
    int n = strlen(Y);
    int dp[MAX][MAX];
    char dir[MAX][MAX];
    for (int i = 0; i <= m; i++) {
        for (int j = 0; j <= n; j++) {
            if (i == 0 || j == 0) {
                dp[i][j] = 0;
                dir[i][j] = '0';
            } else if (X[i - 1] == Y[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
                dir[i][j] = 'D';
            } else if (dp[i - 1][j] >= dp[i][j - 1]) {
                dp[i][j] = dp[i - 1][j];
                dir[i][j] = 'U';
            } else {
                dp[i][j] = dp[i][j - 1];
                dir[i][j] = 'L';
            }
        }
    }
    printDirectionMatrix(dp, dir, m, n);
    printf("\nFinal Cost of LCS = %d\n", dp[m][n]);
    char LCS[MAX];
    backtrackLCS(X, Y, m, n, dir, LCS);
    printf("LCS = %s\n", LCS);
    return 0;
}

