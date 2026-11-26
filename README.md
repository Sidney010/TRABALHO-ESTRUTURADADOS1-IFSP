# Análise Comparativa de Algoritmos de Ordenação

**Instituição:** Instituto Federal de Educação, Ciência e Tecnologia de São Paulo (IFSP) — Campus São Paulo  
**Curso:** Bacharelado em Sistemas de Informação (BSI) — 2º Semestre  
**Disciplina:** Estruturas de Dados I  
**Professor:** Evandro  
**Autor:** Sidney Campos Aragão
**Data:** Novembro de 2026

---

## Sobre o Projeto

Este repositório contém a implementação em linguagem **C** de nove algoritmos de ordenação (seis baseados em comparação e três lineares) e um sistema de *benchmark* experimental desenvolvido para responder à seguinte questão de pesquisa:

> *"O algoritmo de ordenação a ser utilizado depende do tamanho dos dados? Baseado no tamanho da minha base de dados a ser ordenada, qual algoritmo de ordenação deve ser utilizado?"*

---

## Algoritmos Implementados

| Categoria | Algoritmo | Complexidade Temporal (Média) | Complexidade Espacial Auxiliar |
| :--- | :--- | :---: | :---: |
| **Comparação** | Bubble Sort | $O(n^2)$ | $O(1)$ (*in-place*) |
| **Comparação** | Selection Sort | $O(n^2)$ | $O(1)$ (*in-place*) |
| **Comparação** | Insertion Sort | $O(n^2)$ | $O(1)$ (*in-place*) |
| **Comparação** | Merge Sort | $O(n \log n)$ | $O(n)$ |
| **Comparação** | Quick Sort (Hoare) | $O(n \log n)$ | $O(\log n)$ |
| **Comparação** | Heap Sort | $O(n \log n)$ | $O(1)$ (*in-place*) |
| **Linear** | Counting Sort | $O(n + K)$ | $O(K)$ |
| **Linear** | Radix Sort (LSD, base 256) | $O(d(n + b))$ | $O(n)$ |
| **Linear** | Bucket Sort | $O(n)$ | $O(n)$ |

---

## Metodologia Experimental

* **Reprodutibilidade:** Geração de vetores de inteiros aleatórios com semente fixa (`srand(42)`).
* **Clonagem idêntica:** Para cada tamanho $N$, um único vetor base é gerado e clonado via `memcpy` antes de cada execução, garantindo que todos os algoritmos ordenem exatamente a mesma entrada.
* **Isolamento de tempo:** A medição (`QueryPerformanceCounter` no Windows / `CLOCK_MONOTONIC` no Linux) engloba exclusivamente a rotina de ordenação. A alocação do vetor base, cópia e validação (`isSorted()`) ficam fora do cronômetro.
* **Estabilidade estatística:** Múltiplas repetições por tamanho ($100\times$ para $N \le 1.000$; $10\times$ para $N \le 10.000$; $3\times$ para $N > 10.000$) com registro da média aritmética em milissegundos (`ms`)[cite: 46].

---

## Como Compilar e Executar

### Pré-requisitos
* Compilador **GCC** (MinGW-W64 no Windows ou GCC nativo no Linux/macOS)[cite: 46].

### Compilação
No terminal, dentro da pasta do projeto, execute:

```bash
gcc Projeto.c -o Projeto

# Windows
Projeto.exe

# Linux / macOS
./Projeto
