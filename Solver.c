#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// ============================================================================
// FUNCTION DECLARATIONS
// ============================================================================
void gaussElimination(double **a, double *x, int n);
void printResults(double *x, int n);

// Individual case solvers
void type1(double **a, double *x, int n, double T0, double Tl);
void type2(double **a, double *x, int n, double T0, double Tl, double qv, double K, double L);
void type3(double **a, double *x, int n, double T0, double Tl);
void type4(double **a, double *x, int n, double q, double Tl, double K, double L);
void type5(double **a, double *x, int n, double T0, double Tl, double K, double L, double h);

// ============================================================================
// MAIN PROGRAM (with command-line arguments)
// ============================================================================
int main(int argc, char *argv[])
{
    if (argc < 3) {
        printf("Usage:\n");
        printf("Case 1: ./Solver 1 T0 Tl n\n");
        printf("Case 2: ./Solver 2 T0 Tl qv K L n\n");
        printf("Case 3: ./Solver 3 T0 Tl n\n");
        printf("Case 4: ./Solver 4 q Tl K L n\n");
        printf("Case 5: ./Solver 5 Tinf Tl K L h n\n");
        return 1;
    }

    int index = atoi(argv[1]);
    int n;
    double T0 = 0, Tl = 0, qv = 0, K = 0, L = 0, q = 0, h = 0;

    switch (index) {
        case 1:
            if (argc != 5) { printf("Usage: ./Solver 1 T0 Tl n\n"); return 1; }
            T0 = atof(argv[2]); Tl = atof(argv[3]); n = atoi(argv[4]);
            break;
        case 2:
            if (argc != 8) { printf("Usage: ./Solver 2 T0 Tl qv K L n\n"); return 1; }
            T0 = atof(argv[2]); Tl = atof(argv[3]); qv = atof(argv[4]);
            K = atof(argv[5]); L = atof(argv[6]); n = atoi(argv[7]);
            break;
        case 3:
            if (argc != 5) { printf("Usage: ./Solver 3 T0 Tl n\n"); return 1; }
            T0 = atof(argv[2]); Tl = atof(argv[3]); n = atoi(argv[4]);
            break;
        case 4:
            if (argc != 7) { printf("Usage: ./Solver 4 q Tl K L n\n"); return 1; }
            q = atof(argv[2]); Tl = atof(argv[3]); K = atof(argv[4]); L = atof(argv[5]); n = atoi(argv[6]);
            break;
        case 5:
            if (argc != 8) { printf("Usage: ./Solver 5 Tinf Tl K L h n\n"); return 1; }
            T0 = atof(argv[2]); Tl = atof(argv[3]); K = atof(argv[4]); L = atof(argv[5]); h = atof(argv[6]); n = atoi(argv[7]);
            break;
        default:
            printf("Invalid case selection.\n");
            return 1;
    }

    if (n < 2) {
        printf("❌ Number of points must be greater than 1.\n");
        return 1;
    }

    // Dynamic allocation
    double **a = (double **)malloc(n * sizeof(double *));
    double *x = (double *)calloc(n, sizeof(double));
    for (int i = 0; i < n; i++)
        a[i] = (double *)calloc(n + 1, sizeof(double)); // +1 for augmented matrix

    if (!a || !x) {
        printf("❌ Memory allocation failed!\n");
        return 1;
    }

    // Run selected case
    switch (index) {
        case 1: type1(a, x, n, T0, Tl); break;
        case 2: type2(a, x, n, T0, Tl, qv, K, L); break;
        case 3: type3(a, x, n, T0, Tl); break;
        case 4: type4(a, x, n, q, Tl, K, L); break;
        case 5: type5(a, x, n, T0, Tl, K, L, h); break;
    }

    // Free memory
    for (int i = 0; i < n; i++) free(a[i]);
    free(a);
    free(x);

    return 0;
}

// ============================================================================
// FUNCTION: gaussElimination()
// ============================================================================
void gaussElimination(double **a, double *x, int n)
{
    for (int k = 0; k < n - 1; k++) {
        for (int i = k + 1; i < n; i++) {
            double p = a[i][k] / a[k][k];
            for (int j = k; j <= n; j++)
                a[i][j] -= p * a[k][j];
        }
    }

    x[n - 1] = a[n - 1][n] / a[n - 1][n - 1];
    for (int i = n - 2; i >= 0; i--) {
        double s = 0;
        for (int j = i + 1; j < n; j++)
            s += a[i][j] * x[j];
        x[i] = (a[i][n] - s) / a[i][i];
    }
}

// ============================================================================
// FUNCTION: printResults()
// ============================================================================
void printResults(double *x, int n)
{
    printf("\n--- Computed Temperature Distribution ---\n");
    for (int i = 0; i < n; i++)
        printf("T[%d] = %.4f °C\n", i + 1, x[i]);
}

// ============================================================================
// CASE 1: No Heat Generation, Fixed Temperature
// ============================================================================
void type1(double **a, double *x, int n, double T0, double Tl)
{
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) a[i][j] = 0;
        if (i == 0) { a[i][0] = -2; a[i][1] = 1; a[i][n] = -T0; }
        else if (i == n - 1) { a[i][n - 2] = 1; a[i][n - 1] = -2; a[i][n] = -Tl; }
        else { a[i][i - 1] = 1; a[i][i] = -2; a[i][i + 1] = 1; }
    }
    gaussElimination(a, x, n);
    printResults(x, n);
}

// ============================================================================
// CASE 2: With Heat Generation
// ============================================================================
void type2(double **a, double *x, int n, double T0, double Tl, double qv, double K, double L)
{
    double dx = L / n;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) a[i][j] = 0;
        if (i == 0) { a[i][0] = -2; a[i][1] = 1; a[i][n] = -T0 - (qv * dx * dx / K); }
        else if (i == n - 1) { a[i][n - 2] = 1; a[i][n - 1] = -2; a[i][n] = -Tl - (qv * dx * dx / K); }
        else { a[i][i - 1] = 1; a[i][i] = -2; a[i][i + 1] = 1; a[i][n] = -(qv * dx * dx / K); }
    }
    gaussElimination(a, x, n);
    printResults(x, n);
}

// ============================================================================
// CASE 3: Insulated End
// ============================================================================
void type3(double **a, double *x, int n, double T0, double Tl)
{
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) a[i][j] = 0;
        if (i == 0) { a[i][0] = -2; a[i][1] = 1; a[i][n] = -T0; }
        else if (i == n - 1) { a[i][n - 2] = 1; a[i][n - 1] = -2; a[i][n] = -Tl; }
        else { a[i][i - 1] = 1; a[i][i] = -2; a[i][i + 1] = 1; }
    }
    gaussElimination(a, x, n);
    printResults(x, n);
}

// ============================================================================
// CASE 4: Constant Heat Flux
// ============================================================================
void type4(double **a, double *x, int n, double q, double Tl, double K, double L)
{
    double dx = L / n;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) a[i][j] = 0;
        if (i == 0) { a[i][0] = 1; a[i][1] = -1; a[i][n] = dx * q / K; }
        else if (i == n - 1) { a[i][n - 2] = 1; a[i][n - 1] = -2; a[i][n] = -Tl; }
        else { a[i][i - 1] = 1; a[i][i] = -2; a[i][i + 1] = 1; }
    }
    gaussElimination(a, x, n);
    printResults(x, n);
}

// ============================================================================
// CASE 5: Convection Boundary
// ============================================================================
void type5(double **a, double *x, int n, double T0, double Tl, double K, double L, double h)
{
    double dx = L / n;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) a[i][j] = 0;
        if (i == 0) { a[i][0] = -(dx * h / K) - 1; a[i][1] = 1; a[i][n] = -dx * h * T0 / K; }
        else if (i == n - 1) { a[i][n - 2] = 1; a[i][n - 1] = -2; a[i][n] = -Tl; }
        else { a[i][i - 1] = 1; a[i][i] = -2; a[i][i + 1] = 1; }
    }
    gaussElimination(a, x, n);
    printResults(x, n);
}
