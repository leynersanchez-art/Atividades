#include <stdio.h>
#include <string.h>
#include <locale.h>

typedef struct {
    long comparacoes;
    long movimentacoes;
} Metrics;

void imprimir_vetor(int v[], int n);
void imprimir_vetor_junto(int v[], int n);
void reset_vetor(int *vA, int *vB, int n);
void insertionSort(int *V, int n);
void insertionSortPassoAPasso(int *V, int n);
void insertionSortMetrics(int *V, int n, Metrics *m);
void insertionSortDecrescente(int *V, int n);

void imprimir_vetor(int v[], int n) {
    for(int i = 0; i < n - 1; i++) {
        printf("%d, ", v[i]);
    }
    printf("%d.\n", v[n - 1]);
}

void imprimir_vetor_junto(int v[], int n) {
    for(int i = 0; i < n; i++) {
        printf("%d", v[i]);
    }
    printf("\n");
}

void reset_vetor(int *vA, int *vB, int n) {
    for(int i = 0; i < n; i++) {
        vA[i] = vB[i];
    }
}

void insertionSort(int *V, int n) {
    int i, j, chave;
    for(i = 1; i < n; i++) {
        chave = V[i];
        j = i;
        while(j > 0 && V[j - 1] > chave) {
            V[j] = V[j - 1];
            j--;
        }
        V[j] = chave;
    }
}

void insertionSortPassoAPasso(int *V, int n) {
    int i, j, chave;
    for(i = 1; i < n; i++) {
        chave = V[i];
        printf("i=%d, chave=%d | antes: ", i, chave);
        imprimir_vetor_junto(V, n);
        
        j = i;
        while(j > 0 && V[j - 1] > chave) {
            V[j] = V[j - 1];
            j--;
        }
        V[j] = chave;
        
        printf("i=%d, chave=%d | depois: ", i, chave);
        imprimir_vetor_junto(V, n);
    }
}

void insertionSortMetrics(int *V, int n, Metrics *m) {
    int i, j, chave;
    m->comparacoes = 0;
    m->movimentacoes = 0;
    
    for(i = 1; i < n; i++) {
        chave = V[i];
        j = i;
        while(j > 0) {
            m->comparacoes++;
            if(V[j - 1] > chave) {
                V[j] = V[j - 1];
                m->movimentacoes++;
                j--;
            } else {
                break;
            }
        }
        V[j] = chave;
        m->movimentacoes++;
    }
}

void insertionSortDecrescente(int *V, int n) {
    int i, j, chave;
    for(i = 1; i < n; i++) {
        chave = V[i];
        j = i;
        while(j > 0 && V[j - 1] < chave) {
            V[j] = V[j - 1];
            j--;
        }
        V[j] = chave;
    }
}

int main() {
    setlocale(LC_ALL, "portuguese");
    
    int A[6] = {5, 2, 4, 6, 1, 3};
    int B[6] = {1, 2, 3, 4, 5, 6};
    int C[6] = {6, 5, 4, 3, 2, 1};
    
    int A_bkp[6] = {5, 2, 4, 6, 1, 3};
    int B_bkp[6] = {1, 2, 3, 4, 5, 6};
    int C_bkp[6] = {6, 5, 4, 3, 2, 1};
    
    int funcao;
    Metrics m;
    
    do {
        printf("\n----------- Funcões -----------\n");
        printf("| Parte 1: Implementação Base = 1 |\n");
        printf("| Parte 2: Passo a Passo      = 2 |\n");
        printf("| Parte 3: Desempenho         = 3 |\n");
        printf("| Parte 4: Desafio (Decresc.) = 4 |\n");
        printf("| Sair =                        0 |\n");
        printf("...............................................");
        printf("\nEscolha uma função: ");
        scanf("%d", &funcao);

        switch(funcao) {
            case 0:
                break;
            case 1:
                printf("\nVetor A Original: ");
                imprimir_vetor(A, 6);
                insertionSort(A, 6);
                printf("Vetor A Ordenado: ");
                imprimir_vetor(A, 6);
                
                printf("\nVetor B Original: ");
                imprimir_vetor(B, 6);
                insertionSort(B, 6);
                printf("Vetor B Ordenado: ");
                imprimir_vetor(B, 6);
                
                printf("\nVetor C Original: ");
                imprimir_vetor(C, 6);
                insertionSort(C, 6);
                printf("Vetor C Ordenado: ");
                imprimir_vetor(C, 6);
                
                printf("\n...............................................\n");
                break;
            case 2:
                printf("\n--- Passo a Passo (Vetor A) ---\n");
                insertionSortPassoAPasso(A, 6);
                printf("...............................................\n");
                break;
            case 3:
                printf("\n--- Tabela de Desempenho ---\n");
                
                insertionSortMetrics(A, 6, &m);
                printf("Caso A (aleatório): comparações = %ld, movimentações = %ld\n", m.comparacoes, m.movimentacoes);
                
                insertionSortMetrics(B, 6, &m);
                printf("Caso B (ordenado):  comparações = %ld, movimentações = %ld\n", m.comparacoes, m.movimentacoes);
                
                insertionSortMetrics(C, 6, &m);
                printf("Caso C (invertido): comparações = %ld, movimentações = %ld\n", m.comparacoes, m.movimentacoes);
                
                printf("...............................................\n");
                break;
            case 4:
                printf("\nVetor A Original: ");
                imprimir_vetor(A, 6);
                insertionSortDecrescente(A, 6);
                printf("Vetor A Decrescente: ");
                imprimir_vetor(A, 6);
                printf("\n...............................................\n");
                break;
            default:
                printf("Erro: Função não encontrada.\n");
        }
        
        reset_vetor(A, A_bkp, 6);
        reset_vetor(B, B_bkp, 6);
        reset_vetor(C, C_bkp, 6);
        
    } while(funcao != 0);

    return 0;
}