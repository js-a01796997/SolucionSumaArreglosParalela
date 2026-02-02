#include <iostream>
#include <omp.h>
#include <cstdlib>   // rand, srand
#include <ctime>     // time


#define N 1000
#define mostrar 10

void imprimeArreglo(float* d);

int main()
{
    std::cout << "Sumando Arreglos en Paralelo!\n";

    float a[N], b[N], c[N];
    int i;

    srand(time(NULL));

    // Inicializar arreglos
    for (i = 0; i < N; i++)
    {
        a[i] = rand() % 100;   // números entre 0 y 99
        b[i] = rand() % 100;
    }

    omp_set_num_threads(2);
#pragma omp parallel
    {
#pragma omp single
        {
            std::cout << "Numero de hilos usados: "
                << omp_get_num_threads() << std::endl;
        }
    }


    // Suma paralela
#pragma omp parallel for private(i)
    for (i = 0; i < N; i++)
    {
        c[i] = a[i] + b[i];
    }

    // Imprimir resultados
    std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo a:\n";
    imprimeArreglo(a);

    std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo b:\n";
    imprimeArreglo(b);

    std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo c:\n";
    imprimeArreglo(c);

    return 0;
}

void imprimeArreglo(float* d)
{
    for (int x = 0; x < mostrar; x++)
    {
        std::cout << d[x] << " - ";
    }
    std::cout << std::endl;
}
