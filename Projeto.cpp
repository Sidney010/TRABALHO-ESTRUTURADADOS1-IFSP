/*
 * Análise Comparativa de Algoritmos de Ordenação
 * Estruturas de Dados I - IFSP São Paulo (BSI)
 * Autor: Sidney Campos Aragão
 *
 * Compilar (gcc/MinGW):  gcc -O2 ordenacao.c -o ordenacao
 * (use SEMPRE a mesma flag de otimização em todos os testes e cite-a no relatório)
 *
 * Algoritmos por comparação : Bubble, Selection, Insertion, Merge, Quick, Heap
 * Algoritmos lineares       : Counting, Radix (LSD, base 256), Bucket
 *
 * Regras do experimento (conforme o enunciado):
 *  - Para cada N é gerado UM vetor base; cada execução ordena uma CÓPIA idêntica.
 *  - O tempo medido envolve SOMENTE a rotina de ordenação (cópia, geração e
 *    verificação ficam de fora). Memória auxiliar alocada DENTRO do algoritmo
 *    (merge, counting, radix, bucket) é contada, pois faz parte do custo dele.
 *  - Cada algoritmo roda várias vezes por N e registra-se a média.
 *  - Todo resultado é verificado com isSorted().
 */

#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <limits.h>

#ifdef _WIN32
#include <windows.h>
#endif

/* ================= CONFIGURAÇÃO ================= */

#define SEED            42        /* mesma semente => resultados reprodutíveis   */
#define RANGE_MIN       0
#define RANGE_MAX       5000000   /* intervalo sugerido no enunciado             */

/* Algoritmos O(n²) só rodam até este N (Bubble pode levar muitos
 * minutos por execução). */
#define MAX_N_QUADRATICO 500000

#define N_AMPLITUDE     100000    /* N fixo do experimento de amplitude (K)      */

static const int TAMANHOS[] = {10, 50, 100, 500, 1000, 5000, 10000,
                               50000, 100000, 500000};
#define NUM_TAMANHOS ((int)(sizeof(TAMANHOS) / sizeof(TAMANHOS[0])))

/* Quantidade de execuções por N (mínimo exigido: 3). Em N pequeno o tempo é
 * minúsculo e ruidoso, então repetimos mais vezes para estabilizar a média. */
static int numExecucoes(int n) {
    if (n <= 1000)  return 100;
    if (n <= 10000) return 10;
    return 3;
}

/* ================= CRONÔMETRO (ms) ================= */

static double agoraMs(void) {
#ifdef _WIN32
    LARGE_INTEGER freq, cnt;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&cnt);
    return (double)cnt.QuadPart * 1000.0 / (double)freq.QuadPart;
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000.0 + ts.tv_nsec / 1e6;
#endif
}

/* ================= GERAÇÃO DE DADOS ================= */

/* rand() no Windows só chega a 32767; combinamos duas chamadas para cobrir
 * intervalos grandes (até ~1 bilhão). */
static int randomNum(int rangeMin, int rangeMax) {
    unsigned long long r = ((unsigned long long)rand() << 15) ^ (unsigned long long)rand();
    return rangeMin + (int)(r % (unsigned long long)(rangeMax - rangeMin + 1));
}

static int *createArray(int qtdItens, int rangeMin, int rangeMax) {
    int *array = (int *)malloc(qtdItens * sizeof(int));
    if (array == NULL) return NULL;
    for (int i = 0; i < qtdItens; i++)
        array[i] = randomNum(rangeMin, rangeMax);
    return array;
}

static int isSorted(const int a[], int n) {
    for (int i = 1; i < n; i++)
        if (a[i - 1] > a[i]) return 0;
    return 1;
}

static void swapInt(int *a, int *b) { int t = *a; *a = *b; *b = t; }

/* ================= COMPARAÇÃO O(n²) ================= */

void bubbleSort(int list[], int size) {
    for (int i = 0; i < size - 1; i++)
        for (int j = 0; j < size - i - 1; j++)
            if (list[j] > list[j + 1])
                swapInt(&list[j], &list[j + 1]);
}

void selectionSort(int list[], int size) {
    for (int i = 0; i < size - 1; i++) {
        int min = i;
        for (int j = i + 1; j < size; j++)
            if (list[j] < list[min]) min = j;
        if (min != i) swapInt(&list[i], &list[min]);
    }
}

void insertionSort(int list[], int size) {
    for (int i = 1; i < size; i++) {
        int key = list[i];
        int j = i - 1;
        while (j >= 0 && list[j] > key) {
            list[j + 1] = list[j];
            j--;
        }
        list[j + 1] = key;
    }
}

/* ================= COMPARAÇÃO O(n log n) ================= */

/* Merge Sort com UM único vetor auxiliar (evita malloc/free a cada merge). */
static void mergeRec(int a[], int tmp[], int lo, int hi) {
    if (lo >= hi) return;
    int mid = lo + (hi - lo) / 2;
    mergeRec(a, tmp, lo, mid);
    mergeRec(a, tmp, mid + 1, hi);

    int i = lo, j = mid + 1, k = lo;
    while (i <= mid && j <= hi)
        tmp[k++] = (a[i] <= a[j]) ? a[i++] : a[j++];
    while (i <= mid) tmp[k++] = a[i++];
    while (j <= hi)  tmp[k++] = a[j++];
    memcpy(a + lo, tmp + lo, (size_t)(hi - lo + 1) * sizeof(int));
}

void mergeSort(int list[], int size) {
    if (size < 2) return;
    int *tmp = (int *)malloc(size * sizeof(int));
    if (!tmp) return;
    mergeRec(list, tmp, 0, size - 1);
    free(tmp);
}

/* Quick Sort: partição de Hoare com pivô central; recursão só na menor
 * metade (profundidade O(log n)) e laço na maior. */
static void quickRec(int a[], int lo, int hi) {
    while (lo < hi) {
        int pivot = a[lo + (hi - lo) / 2];
        int i = lo, j = hi;
        while (i <= j) {
            while (a[i] < pivot) i++;
            while (a[j] > pivot) j--;
            if (i <= j) { swapInt(&a[i], &a[j]); i++; j--; }
        }
        if (j - lo < hi - i) { quickRec(a, lo, j); lo = i; }
        else                 { quickRec(a, i, hi); hi = j; }
    }
}

void quickSort(int list[], int size) {
    quickRec(list, 0, size - 1);
}

static void siftDown(int a[], int root, int n) {
    while (1) {
        int child = 2 * root + 1;
        if (child >= n) break;
        if (child + 1 < n && a[child + 1] > a[child]) child++;
        if (a[root] >= a[child]) break;
        swapInt(&a[root], &a[child]);
        root = child;
    }
}

void heapSort(int list[], int size) {
    for (int i = size / 2 - 1; i >= 0; i--) siftDown(list, i, size);
    for (int end = size - 1; end > 0; end--) {
        swapInt(&list[0], &list[end]);
        siftDown(list, 0, end);
    }
}

/* ================= NÃO BASEADOS EM COMPARAÇÃO ================= */

/* Counting Sort: O(n + K), K = maior valor + 1. Assume valores >= 0. */
void countingSort(int list[], int size) {
    if (size < 2) return;
    int max = list[0];
    for (int i = 1; i < size; i++) if (list[i] > max) max = list[i];

    int *count = (int *)calloc((size_t)max + 1, sizeof(int));
    if (!count) return;
    for (int i = 0; i < size; i++) count[list[i]]++;

    int k = 0;
    for (int v = 0; v <= max; v++)
        for (int c = count[v]; c > 0; c--)
            list[k++] = v;
    free(count);
}

/* Radix Sort LSD, base 256 (8 bits por passada). Assume valores >= 0. */
void radixSort(int list[], int size) {
    if (size < 2) return;
    int max = list[0];
    for (int i = 1; i < size; i++) if (list[i] > max) max = list[i];

    int *out = (int *)malloc(size * sizeof(int));
    if (!out) return;
    int *src = list, *dst = out;

    for (int shift = 0; shift < 31 && (max >> shift) > 0; shift += 8) {
        int count[257] = {0};
        for (int i = 0; i < size; i++) count[((src[i] >> shift) & 255) + 1]++;
        for (int b = 0; b < 256; b++) count[b + 1] += count[b];
        for (int i = 0; i < size; i++) dst[count[(src[i] >> shift) & 255]++] = src[i];
        int *t = src; src = dst; dst = t;
    }
    if (src != list) memcpy(list, src, (size_t)size * sizeof(int));
    free(out);
}

/* Bucket Sort: n baldes de faixas iguais, cada balde ordenado por Insertion.
 * Layout contíguo (contagem + prefixos) em vez de listas encadeadas. */
void bucketSort(int list[], int size) {
    if (size < 2) return;
    int min = list[0], max = list[0];
    for (int i = 1; i < size; i++) {
        if (list[i] < min) min = list[i];
        if (list[i] > max) max = list[i];
    }
    if (min == max) return;

    int B = size;
    long long range = (long long)max - min + 1;

    int *start = (int *)calloc((size_t)B + 1, sizeof(int));
    int *pos   = (int *)malloc((size_t)B * sizeof(int));
    int *out   = (int *)malloc((size_t)size * sizeof(int));
    if (!start || !pos || !out) { free(start); free(pos); free(out); return; }

    for (int i = 0; i < size; i++)
        start[(int)(((long long)(list[i] - min) * B) / range) + 1]++;
    for (int b = 0; b < B; b++) start[b + 1] += start[b];
    memcpy(pos, start, (size_t)B * sizeof(int));

    for (int i = 0; i < size; i++) {
        int b = (int)(((long long)(list[i] - min) * B) / range);
        out[pos[b]++] = list[i];
    }
    for (int b = 0; b < B; b++)
        insertionSort(out + start[b], start[b + 1] - start[b]);

    memcpy(list, out, (size_t)size * sizeof(int));
    free(start); free(pos); free(out);
}

/* ================= TABELA DE ALGORITMOS ================= */

typedef void (*SortFn)(int[], int);

typedef struct {
    const char *nome;
    const char *categoria;
    const char *complexidade;
    SortFn fn;
    int quadratico;
} Algoritmo;

static const Algoritmo ALGOS[] = {
    {"Bubble Sort",    "Comparacao", "O(n^2)",     bubbleSort,    1},
    {"Selection Sort", "Comparacao", "O(n^2)",     selectionSort, 1},
    {"Insertion Sort", "Comparacao", "O(n^2)",     insertionSort, 1},
    {"Merge Sort",     "Comparacao", "O(n log n)", mergeSort,     0},
    {"Quick Sort",     "Comparacao", "O(n log n)", quickSort,     0},
    {"Heap Sort",      "Comparacao", "O(n log n)", heapSort,      0},
    {"Counting Sort",  "Linear",     "O(n + K)",   countingSort,  0},
    {"Radix Sort",     "Linear",     "O(d(n + b))", radixSort,    0},
    {"Bucket Sort",    "Linear",     "O(n) medio", bucketSort,    0},
};
#define NUM_ALGOS ((int)(sizeof(ALGOS) / sizeof(ALGOS[0])))

/* ================= BENCHMARK ================= */

/* Gera UM vetor base de tamanho n, e para cada algoritmo ordena 'reps' cópias
 * idênticas dele, medindo só a ordenação. Resultado: média em ms (ou -1 se o
 * algoritmo foi pulado). */
static int benchmark(int n, int rangeMin, int rangeMax, int reps,
                     int maxQuadratico, double res[]) {
    int *base = createArray(n, rangeMin, rangeMax);
    int *work = (int *)malloc(n * sizeof(int));
    if (!base || !work) {
        printf("[Erro]: falha na alocação de memória (N = %d)\n", n);
        free(base); free(work);
        return 0;
    }

    for (int a = 0; a < NUM_ALGOS; a++) {
        if (ALGOS[a].quadratico && n > maxQuadratico) { res[a] = -1; continue; }

        double total = 0.0;
        for (int r = 0; r < reps; r++) {
            memcpy(work, base, (size_t)n * sizeof(int));   /* clone (fora do tempo) */
            double t0 = agoraMs();
            ALGOS[a].fn(work, n);
            double t1 = agoraMs();
            if (!isSorted(work, n))
                printf("[ERRO] %s NAO ordenou corretamente (N = %d)!\n", ALGOS[a].nome, n);
            total += t1 - t0;
        }
        res[a] = total / reps;
    }
    free(base); free(work);
    return 1;
}

static void imprimirCelula(double v) {
    if (v < 0) printf(" %11s", "N/D");
    else       printf(" %11.4f", v);
}

/* ================= EXPERIMENTOS ================= */

/* Experimento 1: tabela principal (tempo x N) e CSV. */
static void experimentoCompleto(void) {
    static double res[NUM_TAMANHOS][NUM_ALGOS];
    srand(SEED);

    printf("\n Intervalo: [%d, %d] | Semente: %d | O(n^2) ate N = %d\n\n",
           RANGE_MIN, RANGE_MAX, SEED, MAX_N_QUADRATICO);

    for (int s = 0; s < NUM_TAMANHOS; s++) {
        int n = TAMANHOS[s];
        printf(" Rodando N = %d (%d execucoes)...\n", n, numExecucoes(n));
        fflush(stdout);
        if (!benchmark(n, RANGE_MIN, RANGE_MAX, numExecucoes(n),
                       MAX_N_QUADRATICO, res[s])) return;
    }

    printf("\n Tempos medios em milissegundos (ms)\n\n");
    printf(" %-16s", "Algoritmo");
    for (int s = 0; s < NUM_TAMANHOS; s++) printf(" %11d", TAMANHOS[s]);
    printf("\n");
    for (int a = 0; a < NUM_ALGOS; a++) {
        printf(" %-16s", ALGOS[a].nome);
        for (int s = 0; s < NUM_TAMANHOS; s++) imprimirCelula(res[s][a]);
        printf("\n");
    }

    FILE *f = fopen("resultados.csv", "w");
    if (!f) { printf("\n[Erro]: nao foi possivel criar resultados.csv\n"); return; }
    fprintf(f, "algoritmo,categoria,complexidade,N,execucoes,media_ms\n");
    for (int a = 0; a < NUM_ALGOS; a++)
        for (int s = 0; s < NUM_TAMANHOS; s++) {
            fprintf(f, "%s,%s,%s,%d,%d,", ALGOS[a].nome, ALGOS[a].categoria,
                    ALGOS[a].complexidade, TAMANHOS[s], numExecucoes(TAMANHOS[s]));
            if (res[s][a] < 0) fprintf(f, "NA\n");
            else               fprintf(f, "%.6f\n", res[s][a]);
        }
    fclose(f);
    printf("\n Arquivo 'resultados.csv' gerado.\n\n");
}

/* Experimento 2: teste específico escolhido pelo usuário. */
static void testeEspecifico(void) {
    int n, rmin, rmax, reps;
    printf(" Quantidade de itens (N): ");              if (scanf("%d", &n) != 1) return;
    printf(" Menor valor (rangeMin): ");               if (scanf("%d", &rmin) != 1) return;
    printf(" Maior valor (rangeMax): ");               if (scanf("%d", &rmax) != 1) return;
    printf(" Numero de execucoes (media, min. 3): ");  if (scanf("%d", &reps) != 1) return;

    if (rmin > rmax) { printf("\n[Erro]: rangeMin maior que rangeMax!\n"); return; }
    if (rmin < 0)    { printf("\n[Erro]: Counting/Radix exigem valores >= 0.\n"); return; }
    if (n <= 0 || reps <= 0) { printf("\n[Erro]: N e execucoes devem ser > 0.\n"); return; }

    double res[NUM_ALGOS];
    srand(SEED);
    printf("\n Executando, aguarde...\n");
    fflush(stdout);
    if (!benchmark(n, rmin, rmax, reps, INT_MAX, res)) return;

    printf("\n N = %d | intervalo [%d, %d] | %d execucoes\n\n", n, rmin, rmax, reps);
    for (int a = 0; a < NUM_ALGOS; a++)
        printf(" %-16s : %12.4f ms\n", ALGOS[a].nome, res[a]);
    printf("\n");
}

/* Experimento 3: efeito da amplitude K dos valores (N fixo). */
static void experimentoAmplitude(void) {
    static const int AMPS[] = {10, 100, 1000, 10000, 100000, 1000000, 10000000};
    const int NA = (int)(sizeof(AMPS) / sizeof(AMPS[0]));
    double res[7][NUM_ALGOS];
    srand(SEED);

    printf("\n Amplitude K com N = %d (so algoritmos O(n log n) e lineares)\n\n", N_AMPLITUDE);
    for (int k = 0; k < NA; k++) {
        printf(" Rodando valores em [0, %d]...\n", AMPS[k]);
        fflush(stdout);
        if (!benchmark(N_AMPLITUDE, 0, AMPS[k], 3, 0, res[k])) return;
    }

    printf("\n Tempos medios (ms) - colunas = maior valor possivel\n\n");
    printf(" %-16s", "Algoritmo");
    for (int k = 0; k < NA; k++) printf(" %11d", AMPS[k]);
    printf("\n");
    for (int a = 0; a < NUM_ALGOS; a++) {
        if (ALGOS[a].quadratico) continue;
        printf(" %-16s", ALGOS[a].nome);
        for (int k = 0; k < NA; k++) imprimirCelula(res[k][a]);
        printf("\n");
    }

    FILE *f = fopen("amplitude.csv", "w");
    if (!f) { printf("\n[Erro]: nao foi possivel criar amplitude.csv\n"); return; }
    fprintf(f, "algoritmo,N,max_valor,media_ms\n");
    for (int a = 0; a < NUM_ALGOS; a++) {
        if (ALGOS[a].quadratico) continue;
        for (int k = 0; k < NA; k++)
            fprintf(f, "%s,%d,%d,%.6f\n", ALGOS[a].nome, N_AMPLITUDE, AMPS[k], res[k][a]);
    }
    fclose(f);
    printf("\n Arquivo 'amplitude.csv' gerado.\n\n");
}

/* ================= MENU ================= */

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);   /* acentos corretos no terminal do Windows */
#endif
    int opcao;
    do {
        printf("\n Bem-vindo!\n");
        printf(" 1- Experimento completo (tabela principal + resultados.csv)\n");
        printf(" 2- Teste especifico (voce escolhe N e intervalo)\n");
        printf(" 3- Experimento de amplitude K (amplitude.csv)\n");
        printf(" 0- Sair\n Opcao: ");
        if (scanf("%d", &opcao) != 1) break;
        switch (opcao) {
            case 1: experimentoCompleto(); break;
            case 2: testeEspecifico();     break;
            case 3: experimentoAmplitude(); break;
            case 0: break;
            default: printf("\n Opcao invalida!\n");
        }
    } while (opcao != 0);
    return 0;
}