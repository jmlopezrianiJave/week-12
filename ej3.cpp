#include <iostream>
#include <vector>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <omp.h>
using namespace std;

int main(int argc, char** argv) {
    int M = (argc>1)? stoi(argv[1]) : 12;
    int L = (argc>2)? stoi(argv[2]) : 1000000;

    vector<vector<float>> V(M, vector<float>(L));
    srand(static_cast<unsigned>(time(nullptr)));
    for (int i=0; i<M; ++i) {
        for (int j=0; j<L; ++j) {
            V[i][j] = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
        }
    }

    vector<double> sumas(M, 0.0);
    double t0 = omp_get_wtime();

    #pragma omp parallel for schedule(dynamic)
    for (int i=0; i<M; ++i) {
        double acc = 0.0;
        for (int j=0; j<L; ++j) acc += V[i][j];
        sumas[i] = acc;
    }

    double t1 = omp_get_wtime();
    cout << "Tiempo: " << fixed << setprecision(3) << (t1 - t0) << " s\n";
    for (int i=0; i<min(5, M); ++i)
        cout << "Suma[" << i << "] = " << sumas[i] << "\n";
    return 0;
}