vector<double> gauss(vector<vector<double>> a) {
    int n = a.size();
    for (int i = 0; i < n; i++) {
        int pivot = i;
        for (int j = i + 1; j < n; j++) {
            if (abs(a[j][i]) > abs(a[pivot][i]))
                pivot = j;
        }
        swap(a[i], a[pivot]);
        double div = a[i][i];
        for (int j = i; j <= n; j++)
            a[i][j] /= div;
        for (int j = i + 1; j < n; j++) {
            double factor = a[j][i];
            for (int k = i; k <= n; k++)
                a[j][k] -= factor * a[i][k];
        }
    }
    vector<double> x(n);
    for (int i = n - 1; i >= 0; i--) {
        x[i] = a[i][n];
        for (int j = i + 1; j < n; j++)
            x[i] -= a[i][j] * x[j];
    }
    return x;
}
