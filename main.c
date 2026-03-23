#include <stdio.h>
#include <string.h>
#include <locale.h>

#define Tam 20

int comparacoes;
int trocas;

void bubbleSortInstrumentado(int v[], int n);
void bubbleSortEary(int v[], int n);
void imprimir_vetor(int v[],int n);
void reset_vetor(int *vA, int *vB, int n);

void bubbleSortNotasDecrescente(float v[], int n);
void exibirTop3eMedia(float v[], int n);
void bubbleSortNomes(char v[][50], int n);
void bubbleSortDirecionado(int v[], int n, int ordem);
void imprimirVetorInt(int v[], int n);


void bubbleSortInstrumentado(int v[], int n) {
	int i, j, temp;
	
	comparacoes = 0;
	trocas = 0;
	
	printf("Vetor Original: ");
    imprimir_vetor(v, n);

	for(i =0; i<n-1; i++) {
		for(j=0; j<n-i-1; j++) {
			comparacoes ++;
			if(v[j]>v[j+1]) {
				temp = v[j];
				v[j] = v[j+1];
				v[j+1] = temp;
				trocas ++;
			}
		}
	}
	printf("Vetor Ordenado: ");
	imprimir_vetor(v, n);
	printf("Comparações: %d | Trocas: %d", comparacoes, trocas);
}

void bubbleSortEary(int v[], int n) {
	int i, j, temp;
	int houve_trocas;
	
	comparacoes = 0;
	trocas = 0;
	
	printf("Vetor Original: ");
	imprimir_vetor(v, n);

	for(i =0; i<n-1; i++) {
        houve_trocas = 0;
		for(j=0; j<n-i-1; j++) {
			comparacoes ++;
			if(v[j]>v[j+1]) {
				temp = v[j];
				v[j] = v[j+1];
				v[j+1] = temp;
				trocas ++;
				houve_trocas = 1;
			}
		}
		if (houve_trocas == 0){
            break;
		}
	}
	
	printf("Vetor Ordenado: ");
	imprimir_vetor(v, n);
	printf("Comparações: %d | Trocas: %d", comparacoes, trocas);
}

void imprimir_vetor(int v[],int n) {
	for(int i=0; i<n-1; i ++) {
		printf("%d, ",v[i]);
	}
	printf("%d.\n",v[n-1]);
}

void reset_vetor(int *vA, int *vB, int n) {
	for(int i=0; i<n; i++) {
		vA[i] = vB[i];
	}
}

void bubbleSortNotasDecrescente(float v[], int n) {
    int i, j; float temp;
    for(i = 0; i < n-1; i++) {
        for(j = 0; j < n-i-1; j++) {
            if(v[j] < v[j+1]) { 
                temp = v[j]; v[j] = v[j+1]; v[j+1] = temp;
            }
        }
    }
}

void exibirTop3eMedia(float v[], int n) {
    float soma = 0.0;
    printf("\n--- Top-3 Notas ---\n");
    for(int i = 0; i < n; i++) soma += v[i];
    for(int i = 0; i < 3 && i < n; i++) printf("%dº lugar: %.2f\n", i+1, v[i]);
    printf("Média da turma: %.2f\n", soma / n);
}

void bubbleSortNomes(char v[][50], int n) {
    int i, j; char temp[50];
    for(i = 0; i < n-1; i++) {
        for(j = 0; j < n-i-1; j++) {
            if(strcmp(v[j], v[j+1]) > 0) {
                strcpy(temp, v[j]); strcpy(v[j], v[j+1]); strcpy(v[j+1], temp);
            }
        }
    }
}

void bubbleSortDirecionado(int v[], int n, int ordem) {
    if (n <= 1) {
        printf("\n[Aviso] Vetor com %d elemento(s). Nenhuma ordenação necessária.", n);
        return; 
    }
    int i, j, temp;
    for(i = 0; i < n-1; i++) {
        for(j = 0; j < n-i-1; j++) {
            if((ordem == 1 && v[j] > v[j+1]) || (ordem == -1 && v[j] < v[j+1])) {
                temp = v[j]; v[j] = v[j+1]; v[j+1] = temp;
            }
        }
    }
}

void imprimirVetorInt(int v[], int n) {
    if (n == 0) { printf("[ Vazio ]"); return; }
    for(int i = 0; i < n-1; i++) printf("%d, ", v[i]);
    printf("%d", v[n-1]);
}

int main()
{
    setlocale(LC_ALL,"portuguese");
	int v[Tam]= {20,19,18,17,16,15,14,13,12,11,10,9,8,7,6,5,4,3,2,1};
	int vb[Tam] = {20,19,18,17,16,15,14,13,12,11,10,9,8,7,6,5,4,3,2,1};
	int funcao;

    float notas[] = {7.5, 9.8, 5.4, 10.0, 6.5, 8.2, 9.1};
    char nomes[][50] = {"Maria Silva", "Joao Pedro", "Ana Costa", "Carlos Eduardo", "Ana Costa"};
    int vetorMisto[] = {15, -4, 0, 8, -4, 42, 15, -9};
    int vetorZero[0];
    int vetorUm[] = {77};

	printf("Vetor Original: ");
	imprimir_vetor(v, Tam);

	do {
		printf("\n----------- Funcões -----------\n");
		printf("| BublleSortInstrumentado =     1 |\n");
		printf("| BublleSortEarly =             2 |\n");
		printf("| Ordenar Notas (Top-3) =       3 |\n");
		printf("| Ordenar Nomes (Estável) =     4 |\n");
		printf("| BubbleSort Direcionado =      5 |\n");
		printf("| Sair =                        0 |\n");

		printf("...............................................");
		printf("\nEscolha uma função: ");
		scanf("%d",&funcao);

		switch(funcao) {
	    	case 0:
			    break;
		    case 1:
			    bubbleSortInstrumentado(v, Tam);
	    		printf("\n...............................................\n");
	    	    break;
            case 2:
                bubbleSortEary(v, Tam);
                printf("\n...............................................\n");
                break;
            case 3:
                bubbleSortNotasDecrescente(notas, 7);
                exibirTop3eMedia(notas, 7);
                printf("...............................................\n");
                break;
            case 4:
                bubbleSortNomes(nomes, 5);
                printf("\n--- Nomes Ordenados ---\n");
                for(int i=0; i<5; i++) printf("- %s\n", nomes[i]);
                printf("...............................................\n");
                break;
            case 5:
                printf("\nMisto Crescente: ");
                bubbleSortDirecionado(vetorMisto, 8, 1);
                imprimirVetorInt(vetorMisto, 8);
                
                printf("\nMisto Decrescente: ");
                bubbleSortDirecionado(vetorMisto, 8, -1);
                imprimirVetorInt(vetorMisto, 8);
                
                printf("\n\n--- Casos de Borda ---");
                bubbleSortDirecionado(vetorZero, 0, 1);
                bubbleSortDirecionado(vetorUm, 1, 1); 
                printf("\n...............................................\n");
                break;
            default:
                printf("Erro: Função não encontrada.\n");
		}
		reset_vetor(v, vb, Tam);
    } while(funcao !=0);
    
    return 0;
}