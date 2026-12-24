#include <stdio.h>
#include <math.h>

#define N 15
#define K 3
#define MAX_ITER 100

int main(void) {
    double x[N] = {1.0, 1.5, 2.0, 1.2, 2.2,
                   8.0, 8.5, 9.0, 7.8, 9.2,
                   1.5, 2.0, 2.5, 1.8, 2.3};
    double y[N] = {1.5, 2.0, 1.0, 2.5, 1.8,
                   8.5, 9.0, 8.0, 8.8, 8.6,
                   8.5, 9.0, 8.0, 7.8, 8.7};

    double cx[K] = {1.0, 8.0, 1.5};
    double cy[K] = {1.5, 8.5, 8.5};
    int cluster[N] = {0};

    int iter = 0;
    for (iter = 0; iter < MAX_ITER; iter++) {
        int changed = 0;

        for (int i = 0; i < N; i++) {
            double min_dist = sqrt((x[i]-cx[0])*(x[i]-cx[0]) + (y[i]-cy[0])*(y[i]-cy[0]));
            int best = 0;
            for (int j = 1; j < K; j++) {
                double d = sqrt((x[i]-cx[j])*(x[i]-cx[j]) + (y[i]-cy[j])*(y[i]-cy[j]));
                if (d < min_dist) {
                    min_dist = d;
                    best = j;
                }
            }
            if (cluster[i] != best) {
                cluster[i] = best;
                changed = 1;
            }
        }

        double sum_x[K] = {0}, sum_y[K] = {0};
        int count[K] = {0};
        for (int i = 0; i < N; i++) {
            int c = cluster[i];
            sum_x[c] += x[i];
            sum_y[c] += y[i];
            count[c]++;
        }
        for (int j = 0; j < K; j++) {
            if (count[j] > 0) {
                cx[j] = sum_x[j] / count[j];
                cy[j] = sum_y[j] / count[j];
            }
        }
        if (!changed) break;
    }

    double sse = 0.0;
    for (int i = 0; i < N; i++) {
        int c = cluster[i];
        sse += (x[i]-cx[c])*(x[i]-cx[c]) + (y[i]-cy[c])*(y[i]-cy[c]);
    }

    printf("Iterations: %d\n", iter + 1);
    for (int j = 0; j < K; j++)
        printf("Cluster %d centroid: (%.2f, %.2f)\n", j + 1, cx[j], cy[j]);
    printf("SSE = %.4f\n", sse);
    return 0;
}

