#include "adalloc.h"

int main() {
    int *a = adalloc(25 * sizeof(int));
    int *b = adalloc(50 * sizeof(int));
    for (int i = 0; i < 25; i++) {
        a[i] = i;
    }
    for (int i = 0; i < 50; i++) {
        b[i] = 100 + i;
    }

    adfree(a);

    int *c = adalloc(25 * sizeof(int));
    for (int i = 0; i < 25; i++) {
        c[i] = i * i;
    }

    int *d = adalloc(10 * sizeof(int));
    for (int i = 0; i < 10; i++) {
        d[i] = 5;
    }
    adfree(d);

    int *e = acalloc(10, sizeof(int));

    int *f = adalloc(4 * sizeof(int));
    for (int i = 0; i < 4; i++) {
        f[i] = i + 1;
    }

    int *g = radelloc(f, 50 * sizeof(int));
    g[49] = 50;

    int *h = radelloc(g, 10 * sizeof(int));

    int *n = radelloc(NULL, sizeof(int));
    *n = 1;

    adfree(e);
    adfree(h);
    adfree(n);

    return 0;
}
