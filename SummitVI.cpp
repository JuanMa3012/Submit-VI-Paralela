#include <iostream>
#include <vector>
#include <omp.h>
#include <cmath>

int minmax() {
    int N = 8;
    std::vector<int> vec = {3, 4, 5, 6, 3, 1, 2, 4};

    int max_val = vec[0];
    int min_val = vec[0];

    // Reducción paralela: cada hilo calcula su propio max y min, y compara luego con el resto
    // Cada hilo compara su porción del vector localmente.
    #pragma omp parallel for reduction(max:max_val) reduction(min:min_val)
    for (int i = 0; i < N; ++i) {
        if (vec[i] > max_val) max_val = vec[i];
        if (vec[i] < min_val) min_val = vec[i];
    }

    std::cout << "Máximo: " << max_val << std::endl;
    std::cout << "Mínimo: " << min_val << std::endl;

    return 0;
}
// Arbol de Segmentos Modificado
int prefij() {
    int N = 8;
    std::vector<int> A = {2, 4, 1, 7, 3, 0, 4, 2};
    std::vector<int> P(N, 0);

    // Copia inicial
    P = A;
    int d;

    // se acumulan las sumas parciales de izquierda a derecha
    for (d = 0; d < std::log2(N); ++d) {
        int step = 1 << (d + 1);
        #pragma omp parallel for
        for (int i = step - 1; i < N; i += step) {
            P[i] += P[i - (1 << d)];
        }
    }

    // Establece la raíz en 0
    P[N - 1] = 0;

    // se distribuyen los resultados hacia abajo del árbol
    for (d = std::log2(N) - 1; d >= 0; --d) {
        int step = 1 << (d + 1);
        #pragma omp parallel for
        for (int i = step - 1; i < N; i += step) {
            int t = P[i - (1 << d)];
            P[i - (1 << d)] = P[i];
            P[i] += t;
        }
    }

    // ---- Mostrar resultado ----
    std::cout << "Suma prefijo paralela:\n";
    for (int v : P) std::cout << v << " ";
    std::cout << std::endl;

    return 0;
}

int main(){
    int punto1 = prefij(); 
    int punto2 = minmax();

    return 0;
}