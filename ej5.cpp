#include <iostream>
#include <vector>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <omp.h>
using namespace std;

int main(int argc, char** argv) {
    int N = (argc>1)? stoi(argv[1]) : 10;
    const double g = 9.81;
    vector<double> h(N), t(N);

    srand(static_cast<unsigned>(time(nullptr)));
    for (int i=0; i<N; ++i) {
        h[i] = 10.0 + (static_cast<double>(rand())/RAND_MAX) * (1000.0 - 10.0);
    }

    double t0 = omp_get_wtime();
    #pragma omp parallel for schedule(static)
    for (int i=0; i<N; ++i) t[i] = sqrt(2.0*h[i]/g);
    double t1 = omp_get_wtime();

    cout << "Tiempo computo: " << fixed << setprecision(6) << (t1 - t0) << " s\n";
    for (int i=0; i<N; ++i)
        cout << "Objeto " << i << " | h=" << h[i] << " m -> t=" << t[i] << " s\n";
    return 0;
}
