#include <stdio.h>
#include <string.h>

#define MAXN 1000005

char seq[MAXN], pat[MAXN], ext[2 * MAXN];
int lps[MAXN];
int res[2 * MAXN];

void buildLPS(const char *p, int m) {
    lps[0] = 0;
    int len = 0;
    for (int i = 1; i < m; ) {
        if (p[i] == p[len]) {
            lps[i++] = ++len;
        } else if (len > 0) {
            len = lps[len - 1];
        } else {
            lps[i++] = 0;
        }
    }
}

int kmpSearch(const char *t, int n, const char *p, int m) {
    int cnt = 0, j = 0;
    for (int i = 0; i < n; i++) {
        while (j > 0 && t[i] != p[j])
            j = lps[j - 1];
        if (t[i] == p[j])
            j++;
        if (j == m) {
            res[cnt++] = i - m + 1;
            j = lps[j - 1];         
        }
    }
    return cnt;
}

void printResult(const char *label, int cnt) {
    printf("%s: ", label);
    if (cnt == 0) {
        printf("Not Found\n");
        return;
    }
    for (int i = 0; i < cnt; i++)
        printf("%d%c", res[i], i == cnt - 1 ? '\n' : ' ');
}

int main(void) {
    FILE *fp = fopen("input.txt", "r");
    if (!fp) {
        printf("Error: cannot open input file\n");
        return 1;
    }
    if (fscanf(fp, "%1000000s %1000000s", seq, pat) != 2) {
        printf("Error: invalid input\n");
        fclose(fp);
        return 1;
    }
    fclose(fp);

    int n = (int)strlen(seq);
    int m = (int)strlen(pat);

    buildLPS(pat, m);

    int cnt = kmpSearch(seq, n, pat, m);
    printResult("Linear Matching", cnt);

    memcpy(ext, seq, n);
    memcpy(ext + n, seq, m - 1);
    ext[n + m - 1] = '\0';

    cnt = kmpSearch(ext, n + m - 1, pat, m);
    printResult("Circular Matching", cnt);

    return 0;
}
