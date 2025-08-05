/*
Projeto de simulação de RGB

Funcionamento:
- Processa imagens RGB com até 12 linhas e 80 colunas (MAX=12)
- Trabalha com 5 cores pré-definidas:
  * Preto (0,0,0)
  * Vermelho (255,0,0)
  * Verde (0,255,0)
  * Azul (0,0,255)
  * Amarelo (255,255,0)
- Operações realizadas:
  1. Lê uma imagem RGB
  2. Conta ocorrências de cada cor por linha
  3. Identifica cores predominantes na imagem
  4. Gera nova imagem destacando as cores predominantes
*/

#include <stdio.h>

#define CORES 5 // Número máximo de cores pré-definidas
#define MAX 12   // Número máximo de linhas na imagem

int main() {
    // Variáveis de entrada
    char arq1;       // Parte do nome do arquivo (não utilizado no processamento)
    int arq2;        // Parte numérica do nome do arquivo (não utilizado)
    int p1, p2;      // Dimensões da imagem (linhas, colunas)
    int intens;      // Intensidade (não utilizado no código atual)
    
    // Leitura dos parâmetros iniciais
    scanf("%c%d %d %d %d", &arq1, &arq2, &p1, &p2, &intens);
    
    // Preparação da matriz de imagem RGB
    int col = p2 * 3;  // Cada pixel tem 3 componentes (R, G, B)
    int m1[MAX][80];    // Matriz para armazenar a imagem original
    
    // Leitura da imagem
    for (int l = 0; l < p1; l++) {
        for (int c = 0; c < col; c++) {
            scanf("%d", &m1[l][c]);
        }
    }

    // Cores pré-definidas para comparação
    int cores[5][3] = {
        {0, 0, 0},      // Preto
        {255, 0, 0},    // Vermelho
        {0, 255, 0},    // Verde
        {0, 0, 255},    // Azul
        {255, 255, 0}   // Amarelo
    };

    // Matriz para contagem de cores por linha (comprimida)
    int m3[MAX][5] = {{0}};
    
    // Contagem de ocorrências de cada cor por linha
    for (int l = 0; l < p1; l++) {
        for (int c = 0; c < col; c += 3) {
            for (int i = 0; i < 5; i++) {
                // Compara o pixel atual com cada cor pré-definida
                if (m1[l][c] == cores[i][0] && 
                    m1[l][c+1] == cores[i][1] && 
                    m1[l][c+2] == cores[i][2]) {
                    m3[l][i]++;  // Incrementa contador para esta cor
                }
            }
        }
    }

    // Exibe a matriz comprimida (contagem por linha)
    for (int l = 0; l < p1; l++) {
        for (int c = 0; c < 5; c++) {
            printf("%d ", m3[l][c]);
        }
        printf("\n");
    }

    // Contagem total de cada cor na imagem inteira
    int contagem_cores[5] = {0};
    for (int c = 0; c < 5; c++) {
        for (int l = 0; l < p1; l++) {
            contagem_cores[c] += m3[l][c];
        }
    }

    // Identificação da(s) cor(es) predominante(s)
    int cores_predominantes[5] = {0};
    int indice_maior = 0;
    int num_predominantes = 0;
    
    // Encontra a cor com maior contagem
    for (int i = 1; i < 5; i++) {
        if (contagem_cores[i] > contagem_cores[indice_maior]) {
            indice_maior = i;
        }
    }
    
    // Verifica se há empate entre cores predominantes
    for (int i = 0; i < 5; i++) {
        if (contagem_cores[i] == contagem_cores[indice_maior]) {
            cores_predominantes[num_predominantes] = i;
            num_predominantes++;
        }
    }

    // Matriz para a imagem processada
    int imagem_processada[MAX][80] = {{0}};

    // Caso 1: Todas as cores têm a mesma contagem (empate total)
    if (num_predominantes == 5) {
        // Mantém a imagem original
        for (int l = 0; l < p1; l++) {
            for (int c = 0; c < col; c++) {
                imagem_processada[l][c] = m1[l][c];
            }
        }
    }
    // Caso 2: Há múltiplas cores predominantes (2-4 cores)
    else if (num_predominantes > 1 && num_predominantes < 5) {
        for (int l = 0; l < p1; l++) {
            for (int c = 0; c < col; c += 3) {
                int eh_predominante = 0;
                
                // Verifica se o pixel atual é uma das cores predominantes
                for (int i = 0; i < num_predominantes; i++) {
                    int cor = cores_predominantes[i];
                    if (m1[l][c] == cores[cor][0] && 
                        m1[l][c+1] == cores[cor][1] && 
                        m1[l][c+2] == cores[cor][2]) {
                        eh_predominante = 1;
                        break;
                    }
                }
                
                // Se for predominante, mantém; senão, coloca branco
                if (eh_predominante) {
                    printf("%d %d %d ", m1[l][c], m1[l][c+1], m1[l][c+2]);
                } else {
                    printf("255 255 255 ");
                }
            }
            printf("\n");
        }
        return 0;
    }
    // Caso 3: Apenas uma cor predominante
    else if (num_predominantes == 1) {
        for (int l = 0; l < p1; l++) {
            for (int c = 0; c < col; c += 3) {
                // Se for a cor predominante, coloca preto; senão, coloca branco
                if (m1[l][c] == cores[indice_maior][0] && 
                    m1[l][c+1] == cores[indice_maior][1] && 
                    m1[l][c+2] == cores[indice_maior][2]) {
                    imagem_processada[l][c] = 0;
                    imagem_processada[l][c+1] = 0;
                    imagem_processada[l][c+2] = 0;
                } else {
                    imagem_processada[l][c] = 255;
                    imagem_processada[l][c+1] = 255;
                    imagem_processada[l][c+2] = 255;
                }
            }
        }
        
        // Exibe a imagem processada
        for (int l = 0; l < p1; l++) {
            for (int c = 0; c < col; c++) {
                printf("%d ", imagem_processada[l][c]);
            }
            printf("\n");
        }
    }

    return 0;
}