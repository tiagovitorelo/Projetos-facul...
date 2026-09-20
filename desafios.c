#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LINHAS 5
#define COLUNAS 5
#define MAX_CARTELAS 10

typedef enum
{
    B = 0,
    I,
    N,
    G,
    O
} Coluna;

typedef struct
{
    int numeros[LINHAS][COLUNAS];
} Cartela;

int gerarNumero(int minimo, int maximo)
{
    return minimo + rand() % (maximo - minimo + 1);
}

int numeroExiste(Cartela cartela, int coluna, int numero)
{
    int i;

    for (i = 0; i < LINHAS; i++)
    {
        if (cartela.numeros[i][coluna] == numero)
        {
            return 1;
        }
    }

    return 0;
}

void ordenarColuna(Cartela *cartela, int coluna)
{
    int i, j, temp;

    for (i = 0; i < LINHAS - 1; i++)
    {
        for (j = i + 1; j < LINHAS; j++)
        {
            if (cartela->numeros[i][coluna] > cartela->numeros[j][coluna])
            {
                temp = cartela->numeros[i][coluna];
                cartela->numeros[i][coluna] = cartela->numeros[j][coluna];
                cartela->numeros[j][coluna] = temp;
            }
        }
    }
}

void ordenarColunaN(Cartela *cartela)
{
    int valores[4];
    int posicoes[4] = {0, 1, 3, 4};
    int i, j, temp;

    for (i = 0; i < 4; i++)
    {
        valores[i] = cartela->numeros[posicoes[i]][N];
    }

    for (i = 0; i < 3; i++)
    {
        for (j = i + 1; j < 4; j++)
        {
            if (valores[i] > valores[j])
            {
                temp = valores[i];
                valores[i] = valores[j];
                valores[j] = temp;
            }
        }
    }

    for (i = 0; i < 4; i++)
    {
        cartela->numeros[posicoes[i]][N] = valores[i];
    }

    cartela->numeros[2][N] = 0;
}

void gerarCartela(Cartela *cartela)
{
    int coluna, linha, numero;
    int minimo[COLUNAS] = {1, 16, 31, 46, 61};
    int maximo[COLUNAS] = {15, 30, 45, 60, 75};

    for (coluna = B; coluna <= O; coluna++)
    {
        for (linha = 0; linha < LINHAS; linha++)
        {
            if (linha == 2 && coluna == N)
            {
                cartela->numeros[linha][coluna] = 0;
            }
            else
            {
                do
                {
                    numero = gerarNumero(minimo[coluna], maximo[coluna]);
                } while (numeroExiste(*cartela, coluna, numero));

                cartela->numeros[linha][coluna] = numero;
            }
        }
    }

    ordenarColuna(cartela, B);
    ordenarColuna(cartela, I);
    ordenarColunaN(cartela);
    ordenarColuna(cartela, G);
    ordenarColuna(cartela, O);
}

int cartelasIguais(Cartela c1, Cartela c2)
{
    int i, j;

    for (i = 0; i < LINHAS; i++)
    {
        for (j = 0; j < COLUNAS; j++)
        {
            if (c1.numeros[i][j] != c2.numeros[i][j])
            {
                return 0;
            }
        }
    }

    return 1;
}

int cartelaJaExiste(Cartela cartelas[], int quantidade, Cartela novaCartela)
{
    int i;

    for (i = 0; i < quantidade; i++)
    {
        if (cartelasIguais(cartelas[i], novaCartela))
        {
            return 1;
        }
    }

    return 0;
}

void imprimirCartela(Cartela cartela)
{
    int i, j;

    printf("\n B    I    N    G    O\n\n");

    for (i = 0; i < LINHAS; i++)
    {
        for (j = 0; j < COLUNAS; j++)
        {
            if (cartela.numeros[i][j] == 0)
            {
                printf(" X   ");
            }
            else
            {
                printf("%2d   ", cartela.numeros[i][j]);
            }
        }

        printf("\n");
    }
}

int main()
{
    Cartela cartelas[MAX_CARTELAS];
    Cartela novaCartela;
    int quantidade;
    int i;

    srand(time(NULL));

    printf("Quantas cartelas deseja gerar? ");
    scanf("%d", &quantidade);

    if (quantidade < 1 || quantidade > MAX_CARTELAS)
    {
        printf("Quantidade invalida. Informe um valor entre 1 e %d.\n", MAX_CARTELAS);
        return 1;
    }

    for (i = 0; i < quantidade; i++)
    {
        do
        {
            gerarCartela(&novaCartela);
        } while (cartelaJaExiste(cartelas, i, novaCartela));

        cartelas[i] = novaCartela;
    }

    for (i = 0; i < quantidade; i++)
    {
        printf("\n==============================");
        printf("\n        CARTELA %d", i + 1);
        printf("\n==============================\n");

        imprimirCartela(cartelas[i]);
    }

    return 0;
}