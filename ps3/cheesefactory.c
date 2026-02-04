#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846

double volume_of_sphere_segment(double r, double h) {
    return PI * (h - h * h * h / 3.0);
}

int main() {
    int M, S;
    scanf("%d %d", &M, &S);

    double total_volume = 100.0 * 100.0 * 100.0;
    double remaining_volume = total_volume;

    double radii[M];
    double x[M], y[M], z[M];

    for (int i = 0; i < M; i++) {
        scanf("%lf %lf %lf %lf", &radii[i], &x[i], &y[i], &z[i]);
    }

    for (int i = S - 1; i >= 0; i--) {
        double slice_volume = remaining_volume / (S - i);
        double height = slice_volume / (100.0 * 100.0);

        for (int j = 0; j < M; j++) {
            double distance = sqrt(pow(x[j] - 50000.0, 2) + pow(y[j] - 50000.0, 2) + pow(z[j] - i * 100.0, 2));
            if (distance < radii[j]) {
                slice_volume -= volume_of_sphere_segment(radii[j], height);
            }
        }

        printf("%.10f\n", height);
        remaining_volume -= slice_volume;
    }

    return 0;
}
