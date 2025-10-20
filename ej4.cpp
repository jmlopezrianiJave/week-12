#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <omp.h>
using namespace std;

int main(int argc, char** argv) {
    const int M = atoi(argv[1]);
    const int X = atoi(argv[2]);

    const int L = 1000;
    const int MAXVAL = 100;

    srand(static_cast<unsigned int>(time(nullptr)));

    vector<vector<int>> V(M, vector<int>(L));
    for (int i = 0; i < M; ++i) {
        for (int j = 0; j < L; ++j) {
            V[i][j] = rand() % (MAXVAL + 1);
        }
    }

    vector<int> pos(M, -1);

    double t0 = omp_get_wtime();
    #pragma omp parallel for schedule(dynamic)
    for (int i = 0; i < M; ++i) {
        int found = -1;
        for (int j = 0; j < L; ++j) {
            if (V[i][j] == X) { found = j; break; }
        }
        pos[i] = found;
    }
    double t1 = omp_get_wtime();

    for (int i = 0; i < M; ++i)
        cout << "Vector " << i << ": posicion = " << pos[i] << "\n";

    cout << "Tiempo: " << (t1 - t0) << " s\n";
    return 0;
}