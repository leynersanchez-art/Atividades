#include <stdio.h>
#include <string.h>
#include <locale.h>

int comparacoes_sel;
int trocas_sel;
int comparacoes_bub;
int trocas_bub;

void imprimir_vetor(int v[], int n);
void reset_vetor(int *vA, int *vB, int n);
void selectionSortInstrumentado(int v[], int n);
void bubbleSortEarlyInstrumentado(int v[], int n);
void selectionSortDirecionado(int v[], int n, int ordem);

void imprimir_vetor(int v[], int n) {
    if (n == 0) { 
        printf("[ Vazio ]\n"); 
        return; 
    }
    for(int i = 0; i < n - 1; i++) {
        printf("%d, ", v[i]);
    }
    printf("%d.\n", v[n - 1]);
}

void reset_vetor(int *vA, int *vB, int n) {
    for(int i = 0; i < n; i++) {
        vA[i] = vB[i];
    }
}

void selectionSortInstrumentado(int v[], int n) {
    int i, j, minIndex, temp;
    
    comparacoes_sel = 0;
    trocas_sel = 0;
    
    for(i = 0; i < n - 1; i++) {
        minIndex = i;
        for(j = i + 1; j < n; j++) {
            comparacoes_sel++;
            if(v[j] < v[minIndex]) {
                minIndex = j;
            }
        }
        if(minIndex != i) {
            temp = v[i];
            v[i] = v[minIndex];
            v[minIndex] = temp;
            trocas_sel++;
        }
    }
}

void bubbleSortEarlyInstrumentado(int v[], int n) {
    int i, j, temp;
    int houve_trocas;
    
    comparacoes_bub = 0;
    trocas_bub = 0;
    
    for(i = 0; i < n - 1; i++) {
        houve_trocas = 0;
        for(j = 0; j < n - i - 1; j++) {
            comparacoes_bub++;
            if(v[j] > v[j + 1]) {
                temp = v[j];
                v[j] = v[j + 1];
                v[j + 1] = temp;
                trocas_bub++;
                houve_trocas = 1;
            }
        }
        if (houve_trocas == 0) {
            break;
        }
    }
}

void selectionSortDirecionado(int v[], int n, int ordem) {
    if (n <= 1) {
        printf("\n[Aviso] Vetor com %d elemento(s). Nenhuma ordenacao necessaria.\n", n);
        return; 
    }
    int i, j, idx, temp;
    for(i = 0; i < n - 1; i++) {
        idx = i;
        for(j = i + 1; j < n; j++) {
            if((ordem == 1 && v[j] < v[idx]) || (ordem == -1 && v[j] > v[idx])) {
                idx = j;
            }
        }
        if(idx != i) {
            temp = v[i];
            v[i] = v[idx];
            v[idx] = temp;
        }
    }
}

void realizar_comparacao(char* nome, int vSel[], int vBub[], int n) {
    selectionSortInstrumentado(vSel, n);
    bubbleSortEarlyInstrumentado(vBub, n);
    printf("%-12s | %-15d | %-8d | %-15d | %-8d\n", nome, comparacoes_sel, trocas_sel, comparacoes_bub, trocas_bub);
}

int main() {
    setlocale(LC_ALL, "portuguese");
    
    int v_vazio[1]; 
    int v_um[] = {7};
    int v_ord[] = {1, 2, 3, 4, 5};
    int v_inv[] = {5, 4, 3, 2, 1};
    int v_rep[] = {3, 1, 3, 2, 3};
    
    int b_vazio[1], b_um[1], b_ord[5], b_inv[5], b_rep[5];
    int funcao;

    do {
        reset_vetor(b_ord, v_ord, 5);
        reset_vetor(b_inv, v_inv, 5);
        reset_vetor(b_rep, v_rep, 5);
        b_um[0] = v_um[0];
        
        printf("\n----------- Funcões -----------\n");
        printf("| Selection Sort (Casos)      = 1 |\n");
        printf("| Comparar Selection x Bubble = 2 |\n");
        printf("| Selection Direcionado       = 3 |\n");
        printf("| Sair =                        0 |\n");
        printf("...............................................");
        printf("\nEscolha uma função: ");
        scanf("%d", &funcao);

        switch(funcao) {
            case 0:
                break;
            case 1:
                printf("\n--- Testando Casos de Borda (Selection Sort) ---\n");
                
                printf("Vetor Vazio: ");
                selectionSortInstrumentado(v_vazio, 0);
                imprimir_vetor(v_vazio, 0);
                
                printf("Vetor 1 Elemento: ");
                selectionSortInstrumentado(b_um, 1);
                imprimir_vetor(b_um, 1);
                
                printf("Vetor Ja Ordenado: ");
                selectionSortInstrumentado(b_ord, 5);
                imprimir_vetor(b_ord, 5);
                
                printf("Vetor Inverso: ");
                selectionSortInstrumentado(b_inv, 5);
                imprimir_vetor(b_inv, 5);
                
                printf("Vetor Repetidos: ");
                selectionSortInstrumentado(b_rep, 5);
                imprimir_vetor(b_rep, 5);
                printf("\n...............................................\n");
                break;
            case 2:
                printf("\n--- Comparacao de Desempenho ---\n");
                printf("%-12s | %-15s | %-8s | %-15s | %-8s\n", "Caso", "Comp. Selection", "Trocas S", "Comp. Bubble E.", "Trocas B");
                printf("----------------------------------------------------------------------\n");
                
                realizar_comparacao("Ja Ordenado", b_ord, v_ord, 5);
                realizar_comparacao("Inverso", b_inv, v_inv, 5);
                realizar_comparacao("Repetidos", b_rep, v_rep, 5);
                
                printf("\n--- Analise ---\n");
                printf("- Qual faz menos trocas? O Selection Sort faz consideravelmente menos trocas em casos gerais, pois troca no maximo 1 vez por iteracao.\n");
                printf("- Qual faz mais comparacoes? O Selection Sort faz mais comparacoes, pois ele sempre verifica todo o restante do vetor, sem a possibilidade de parada antecipada.\n");
                printf("- Em quais casos isso fica evidente? Fica evidente no vetor 'Inverso' (onde o Bubble faz muitas trocas) e no vetor 'Ja Ordenado' (onde o Bubble Early Stop brilha com o minimo de comparacoes e nenhuma troca, enquanto o Selection continua verificando ate o final).\n");
                printf("...............................................\n");
                break;
            case 3:
                printf("\n--- Selection Sort Direcionado ---\n");
                
                printf("Vetor Inverso sendo ordenado Crescente (ordem = 1):\nAntes: ");
                imprimir_vetor(b_inv, 5);
                selectionSortDirecionado(b_inv, 5, 1);
                printf("Depois: ");
                imprimir_vetor(b_inv, 5);
                
                printf("\nVetor Ordenado sendo ordenado Decrescente (ordem = -1):\nAntes: ");
                imprimir_vetor(b_ord, 5);
                selectionSortDirecionado(b_ord, 5, -1);
                printf("Depois: ");
                imprimir_vetor(b_ord, 5);
                
                printf("\n...............................................\n");
                break;
            default:
                printf("Erro: Função não encontrada.\n");
        }
    } while(funcao != 0);
    
    return 0;
}