#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NOME_ARQUIVO "contas.dat"

// Definição da situação da conta
typedef enum {
    CONTA_ENCERRADA,
    CONTA_ATIVA
} SituacaoConta;

// Definição da estrutura da conta
typedef struct {
    long numero;
    char titular[100];
    char cpf[15];
    double saldo;
    SituacaoConta situacao;
} Conta;

// Assinaturas das funções
void exibirMenu(void);
void cadastrarConta(void);
void consultarConta(void);
void realizarDeposito(void);
void realizarSaque(void);
void realizarTransferencia(void);
void listarContas(void);
void encerrarContaMenu(void);

int buscarConta(FILE *arquivo, long numeroConta, Conta *conta);
int atualizarConta(FILE *arquivo, const Conta *conta);
int depositar(long numeroConta, double valor);
int sacar(long numeroConta, double valor);
int transferir(long contaOrigem, long contaDestino, double valor);
int encerrarConta(long numeroConta);

int main() {
    int opcao;

    do {
        exibirMenu();
        if (scanf("%d", &opcao) != 1) {
            printf("Entrada inválida. Tente novamente.\n");
            while (getchar() != '\n'); // Limpa o buffer do teclado
            continue;
        }
        while (getchar() != '\n'); // Limpa o buffer

        switch (opcao) {
            case 1:
                cadastrarConta();
                break;
            case 2:
                consultarConta();
                break;
            case 3:
                realizarDeposito();
                break;
            case 4:
                realizarSaque();
                break;
            case 5:
                realizarTransferencia();
                break;
            case 6:
                listarContas();
                break;
            case 7:
                encerrarContaMenu();
                break;
            case 0:
                printf("\nSaindo do sistema. Até logo!\n");
                break;
            default:
                printf("\nOpção inválida! Escolha uma opção do menu.\n");
        }
        
        if (opcao != 0) {
            printf("\nPressione ENTER para continuar...");
            getchar();
        }
    } while (opcao != 0);

    return 0;
}

void exibirMenu(void) {
    system("clear || cls"); // Limpa a tela (compatível com Linux/Windows)
    printf("========================================\n");
    printf("        SISTEMA DE CAIXA ELETRÔNICO     \n");
    printf("========================================\n");
    printf(" 1 – Cadastrar conta\n");
    printf(" 2 – Consultar conta\n");
    printf(" 3 – Realizar depósito\n");
    printf(" 4 – Realizar saque\n");
    printf(" 5 – Realizar transferência\n");
    printf(" 6 – Listar contas\n");
    printf(" 7 – Encerrar conta\n");
    printf(" 0 – Sair\n");
    printf("========================================\n");
    printf("Escolha uma opção: ");
}

// Busca uma conta no arquivo binário pelo número
int buscarConta(FILE *arquivo, long numeroConta, Conta *conta) {
    rewind(arquivo);
    while (fread(conta, sizeof(Conta), 1, arquivo) == 1) {
        if (conta->numero == numeroConta) {
            return 1; // Encontrada
        }
    }
    return 0; // Não encontrada
}

// Atualiza uma conta existente no arquivo utilizando fseek
int atualizarConta(FILE *arquivo, const Conta *conta) {
    Conta temp;
    rewind(arquivo);
    while (fread(&temp, sizeof(Conta), 1, arquivo) == 1) {
        if (temp.numero == conta->numero) {
            // Recua o ponteiro do arquivo pelo tamanho de uma Conta para sobrescrever
            fseek(arquivo, -sizeof(Conta), SEEK_CUR);
            fwrite(conta, sizeof(Conta), 1, arquivo);
            fflush(arquivo);
            return 1; // Atualizado com sucesso
        }
    }
    return 0; // Conta não encontrada para atualização
}

void cadastrarConta(void) {
    Conta novaConta, contaExistente;
    FILE *arquivo = fopen(NOME_ARQUIVO, "r+b");

    if (arquivo == NULL) {
        // Se o arquivo não existir, tenta criá-lo em modo leitura/escrita binária
        arquivo = fopen(NOME_ARQUIVO, "w+b");
        if (arquivo == NULL) {
            printf("\nErro ao abrir/criar o arquivo de contas.\n");
            return;
        }
    }

    printf("\n--- CADASTRO DE NOVA CONTA ---\n");
    printf("Número da conta: ");
    if (scanf("%ld", &novaConta.numero) != 1) {
        printf("Número inválido.\n");
        fclose(arquivo);
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    // Valida se a conta já existe
    if (buscarConta(arquivo, novaConta.numero, &contaExistente)) {
        printf("\nErro: Já existe uma conta cadastrada com o número %ld!\n", novaConta.numero);
        fclose(arquivo);
        return;
    }

    printf("Nome do titular: ");
    fgets(novaConta.titular, sizeof(novaConta.titular), stdin);
    novaConta.titular[strcspn(novaConta.titular, "\n")] = '\0'; // Remove o \n

    printf("CPF: ");
    fgets(novaConta.cpf, sizeof(novaConta.cpf), stdin);
    novaConta.cpf[strcspn(novaConta.cpf, "\n")] = '\0';

    novaConta.saldo = 0.0;
    novaConta.situacao = CONTA_ATIVA;

    // Posiciona no fim do arquivo para gravar a nova conta
    fseek(arquivo, 0, SEEK_END);
    fwrite(&novaConta, sizeof(Conta), 1, arquivo);
    fclose(arquivo);

    printf("\nConta cadastrada com sucesso!\n");
}

void consultarConta(void) {
    long num;
    Conta c;
    FILE *arquivo = fopen(NOME_ARQUIVO, "rb");

    if (arquivo == NULL) {
        printf("\nNenhuma conta cadastrada até o momento.\n");
        return;
    }

    printf("\n--- CONSULTA DE CONTA ---\n");
    printf("Informe o número da conta: ");
    scanf("%ld", &num);
    while (getchar() != '\n');

    if (buscarConta(arquivo, num, &c)) {
        printf("\n----------------------------------------\n");
        printf("Número da conta: %ld\n", c.numero);
        printf("Titular:         %s\n", c.titular);
        printf("CPF:             %s\n", c.cpf);
        printf("Saldo atual:     R$ %.2f\n", c.saldo);
        printf("Situação:        %s\n", (c.situacao == CONTA_ATIVA) ? "ATIVA" : "ENCERRADA");
        printf("----------------------------------------\n");
    } else {
        printf("\nConta número %ld não encontrada.\n", num);
    }

    fclose(arquivo);
}

int depositar(long numeroConta, double valor) {
    if (valor <= 0) return 0;

    FILE *arquivo = fopen(NOME_ARQUIVO, "r+b");
    if (arquivo == NULL) return 0;

    Conta c;
    if (buscarConta(arquivo, numeroConta, &c)) {
        if (c.situacao != CONTA_ATIVA) {
            fclose(arquivo);
            return 0; // Conta encerrada
        }

        c.saldo += valor;
        if (atualizarConta(arquivo, &c)) {
            fclose(arquivo);
            return 1; // Sucesso
        }
    }

    fclose(arquivo);
    return 0;
}

void realizarDeposito(void) {
    long num;
    double valor;

    printf("\n--- REALIZAR DEPÓSITO ---\n");
    printf("Número da conta: ");
    scanf("%ld", &num);
    printf("Valor do depósito: R$ ");
    scanf("%lf", &valor);
    while (getchar() != '\n');

    if (valor <= 0) {
        printf("\nErro: O valor do depósito deve ser maior que zero.\n");
        return;
    }

    if (depositar(num, valor)) {
        printf("\nDepósito realizado com sucesso!\n");
    } else {
        printf("\nErro ao realizar depósito. Verifique se a conta existe e está ativa.\n");
    }
}

int sacar(long numeroConta, double valor) {
    if (valor <= 0) return 0;

    FILE *arquivo = fopen(NOME_ARQUIVO, "r+b");
    if (arquivo == NULL) return 0;

    Conta c;
    if (buscarConta(arquivo, numeroConta, &c)) {
        if (c.situacao != CONTA_ATIVA || c.saldo < valor) {
            fclose(arquivo);
            return 0; // Conta encerrada ou saldo insuficiente
        }

        c.saldo -= valor;
        if (atualizarConta(arquivo, &c)) {
            fclose(arquivo);
            return 1; // Sucesso
        }
    }

    fclose(arquivo);
    return 0;
}

void realizarSaque(void) {
    long num;
    double valor;

    printf("\n--- REALIZAR SAQUE ---\n");
    printf("Número da conta: ");
    scanf("%ld", &num);
    printf("Valor do saque: R$ ");
    scanf("%lf", &valor);
    while (getchar() != '\n');

    if (valor <= 0) {
        printf("\nErro: O valor do saque deve ser maior que zero.\n");
        return;
    }

    FILE *arquivoTemp = fopen(NOME_ARQUIVO, "rb");
    Conta testC;
    if (arquivoTemp && buscarConta(arquivoTemp, num, &testC)) {
        if (testC.saldo < valor) {
            printf("\nErro: Saldo insuficiente para realizar o saque.\n");
            fclose(arquivoTemp);
            return;
        }
        fclose(arquivoTemp);
    }

    if (sacar(num, valor)) {
        printf("\nSaque realizado com sucesso!\n");
    } else {
        printf("\nErro ao realizar saque. Verifique se a conta existe, está ativa e possui saldo.\n");
    }
}

int transferir(long contaOrigem, long contaDestino, double valor) {
    if (contaOrigem == contaDestino || valor <= 0) return 0;

    FILE *arquivo = fopen(NOME_ARQUIVO, "r+b");
    if (arquivo == NULL) return 0;

    Conta origem, destino;
    // Verifica se ambas existem antes de modificar qualquer dado
    if (buscarConta(arquivo, contaOrigem, &origem) && buscarConta(arquivo, contaDestino, &destino)) {
        // Valida se ambas estão ativas e se há saldo na origem
        if (origem.situacao != CONTA_ATIVA || destino.situacao != CONTA_ATIVA || origem.saldo < valor) {
            fclose(arquivo);
            return 0;
        }

        // Executa a lógica conceitual: Saque na origem + Depósito no destino
        origem.saldo -= valor;
        destino.saldo += valor;

        // Atualiza ambas no arquivo
        if (atualizarConta(arquivo, &origem) && atualizarConta(arquivo, &destino)) {
            fclose(arquivo);
            return 1; // Sucesso
        }
    }

    fclose(arquivo);
    return 0;
}

void realizarTransferencia(void) {
    long origem, destino;
    double valor;

    printf("\n--- REALIZAR TRANSFERÊNCIA ---\n");
    printf("Número da conta de origem: ");
    scanf("%ld", &origem);
    printf("Número da conta de destino: ");
    scanf("%ld", &destino);
    printf("Valor da transferência: R$ ");
    scanf("%lf", &valor);
    while (getchar() != '\n');

    if (origem == destino) {
        printf("\nErro: A conta de origem e destino não podem ser iguais.\n");
        return;
    }

    if (valor <= 0) {
        printf("\nErro: O valor da transferência deve ser maior que zero.\n");
        return;
    }

    if (transferir(origem, destino, valor)) {
        printf("\nTransferência realizada com sucesso!\n");
    } else {
        printf("\nErro na transferência. Verifique contas, situações, saldos e se são distintas.\n");
    }
}

void listarContas(void) {
    FILE *arquivo = fopen(NOME_ARQUIVO, "rb");
    if (arquivo == NULL) {
        printf("\nNenhuma conta cadastrada.\n");
        return;
    }

    Conta c;
    int filtro;
    printf("\n--- LISTAGEM DE CONTAS ---\n");
    printf("1 - Todas as contas\n");
    printf("2 - Somente contas ativas\n");
    printf("3 - Somente contas encerradas\n");
    printf("Escolha o filtro: ");
    scanf("%d", &filtro);
    while (getchar() != '\n');

    printf("\n%-10s | %-25s | %-15s | %-12s | %-10s\n", "NÚMERO", "TITULAR", "CPF", "SALDO", "SITUAÇÃO");
    printf("--------------------------------------------------------------------------------\n");

    int encontradas = 0;
    while (fread(&c, sizeof(Conta), 1, arquivo) == 1) {
        int exibir = 0;
        if (filtro == 1) exibir = 1;
        else if (filtro == 2 && c.situacao == CONTA_ATIVA) exibir = 1;
        else if (filtro == 3 && c.situacao == CONTA_ENCERRADA) exibir = 1;

        if (exibir) {
            printf("%-10ld | %-25s | %-15s | R$ %-9.2f | %-10s\n", 
                   c.numero, c.titular, c.cpf, c.saldo, 
                   (c.situacao == CONTA_ATIVA) ? "ATIVA" : "ENCERRADA");
            encontradas++;
        }
    }

    if (encontradas == 0) {
        printf("Nenhuma conta encontrada com o filtro selecionado.\n");
    }

    fclose(arquivo);
}

int encerrarConta(long numeroConta) {
    FILE *arquivo = fopen(NOME_ARQUIVO, "r+b");
    if (arquivo == NULL) return 0;

    Conta c;
    if (buscarConta(arquivo, numeroConta, &c)) {
        // Regra: Encerramento permitido apenas se o saldo for igual a zero
        if (c.saldo != 0.0 || c.situacao == CONTA_ENCERRADA) {
            fclose(arquivo);
            return 0;
        }

        c.situacao = CONTA_ENCERRADA;
        if (atualizarConta(arquivo, &c)) {
            fclose(arquivo);
            return 1; // Sucesso
        }
    }

    fclose(arquivo);
    return 0;
}

void encerrarContaMenu(void) {
    long num;
    printf("\n--- ENCERRAMENTO DE CONTA ---\n");
    printf("Informe o número da conta a ser encerrada: ");
    scanf("%ld", &num);
    while (getchar() != '\n');

    // Validação prévia para dar feedback claro ao usuário
    FILE *arquivo = fopen(NOME_ARQUIVO, "rb");
    Conta c;
    if (arquivo && buscarConta(arquivo, num, &c)) {
        if (c.saldo != 0.0) {
            printf("\nErro: A conta possui saldo de R$ %.2f. O saldo deve ser zero para o encerramento.\n", c.saldo);
            fclose(arquivo);
            return;
        }
        fclose(arquivo);
    }

    if (encerrarConta(num)) {
        printf("\nConta encerrada com sucesso! O registro foi mantido para histórico.\n");
    } else {
        printf("\nErro ao encerrar conta. Verifique se ela existe, está ativa e se o saldo é zero.\n");
    }
}