#include <stdio.h>

#include <string.h>

#include <stdlib.h> // Para a função exit (embora não seja estritamente necessário neste caso)



// ============== Definições e Estrutura ==============

#define LIMITE_PRODUTOS 100



// Definição da Estrutura (Struct)

typedef struct {

  char nome[50];

  float preco;

  int quantidade;

  float descontoPercentual;

  float valorDesconto;

  float totalFinal;

} Produto;



// Protótipos das Funções

void limparBuffer();

void exibirMenu();

int adicionarProduto(Produto produtos[], int *count);

void calcularTotalAplicarDesconto(Produto *p);

void emitirNotaFiscal(const Produto produtos[], int count);



// ============== Implementação das Funções Auxiliares ==============



// Função utilitária para limpar o buffer de entrada (crucial para ambientes interativos)

void limparBuffer() {

  int c;

  while ((c = getchar()) != '\n' && c != EOF);

}



// Função para exibir o menu interativo

void exibirMenu() {

  printf("\n===================================\n");

  printf("   SISTEMA DE GESTAO DE ESTOQUE\n");

  printf("===================================\n");

  printf("1. Cadastrar Novo Produto\n");

  printf("2. Emitir Nota Fiscal (Resumo)\n");

  printf("0. Sair\n");

  printf("-----------------------------------\n");

  printf("Escolha uma opcao: ");

}



// Função auxiliar que lida com a lógica de desconto

static void aplicarDesconto(Produto *p) {

  char pergunta[4];

  

  // O buffer deve ser limpo antes de ler a string 'sim/nao' após números

  limparBuffer();



  printf("O item '%s' possui desconto? (sim/nao): ", p->nome);

  // Tenta ler até 3 caracteres (sim/nao)

  if (scanf("%3s", pergunta) != 1) return;



  if (strcmp(pergunta, "sim") == 0 || strcmp(pergunta, "SIM") == 0) {

    printf("Digite o valor do desconto (%%): ");

    if (scanf("%f", &p->descontoPercentual) == 1) {

      if (p->descontoPercentual < 0) p->descontoPercentual = 0;

      

      float subtotal = p->preco * p->quantidade;

      

      p->valorDesconto = subtotal * (p->descontoPercentual / 100.0);

      p->totalFinal = subtotal - p->valorDesconto;

    }

  } else {

    p->descontoPercentual = 0.0;

    p->valorDesconto = 0.0;

    // O total final será ajustado em calcularTotalAplicarDesconto

  }

}





// ============== Implementação das Funções Principais (Módulo) ==============



// Função para calcular o subtotal e aplicar o desconto

void calcularTotalAplicarDesconto(Produto *p) {

  float subtotal = p->preco * p->quantidade;

  

  // Chama a função interna para interagir e aplicar o desconto.

  aplicarDesconto(p);

  

  // Se não houve desconto, o total final é o subtotal

  if (p->descontoPercentual == 0.0) {

    p->totalFinal = subtotal;

  }

}



// Função para adicionar um novo produto

int adicionarProduto(Produto produtos[], int *count) {

  if (*count >= LIMITE_PRODUTOS) {

    printf("ERRO: Limite máximo de produtos atingido (%d).\n", LIMITE_PRODUTOS);

    return 0;

  }



  Produto *novo = &produtos[*count];



  printf("\n--- Cadastro de Produto #%d ---\n", *count + 1);



  // Leitura dos dados básicos

  printf("Nome do produto: ");

  scanf("%49s", novo->nome);



  printf("Preço unitário: ");

  scanf("%f", &novo->preco);



  printf("Quantidade: ");

  scanf("%d", &novo->quantidade);



  // Inicializa e processa o cálculo e desconto

  novo->descontoPercentual = 0.0;

  novo->valorDesconto = 0.0;

  

  // Chamada de função modularizada

  calcularTotalAplicarDesconto(novo);

  

  printf("\nProduto Cadastrado com Sucesso:\n");

  printf(" Subtotal: %.2f\n", novo->preco * novo->quantidade);

  printf(" Desconto Aplicado: %.2f%%\n", novo->descontoPercentual);

  printf(" Total Final: %.2f\n", novo->totalFinal);



  (*count)++;

  return 1;

}



// Função para imprimir a nota fiscal

void emitirNotaFiscal(const Produto produtos[], int count) {

  if (count == 0) {

    printf("\nNenhum produto cadastrado para emitir a nota fiscal.\n");

    return;

  }



  float totalGeral = 0.0;



  printf("\n======================================================\n");

  printf("      NOTA FISCAL - RESUMO DE COMPRA      \n");

  printf("======================================================\n");

  printf("| N. | Produto    | Preço | Qtd | Desc. | Total |\n");

  printf("|----|-----------------|--------|-----|-------|-------|\n");



  for (int i = 0; i < count; i++) {

    totalGeral += produtos[i].totalFinal;

    printf("| %-2d | %-15s | %6.2f | %3d | %5.1f | %6.2f |\n",

        i + 1,

        produtos[i].nome,

        produtos[i].preco,

        produtos[i].quantidade,

        produtos[i].descontoPercentual,

        produtos[i].totalFinal);

  }

  

  printf("|----|-----------------|--------|-----|-------|-------|\n");

  printf("|                 TOTAL GERAL: %7.2f |\n", totalGeral);

  printf("======================================================\n");

}



// ============== Função Principal (main) ==============

int main() {

  Produto inventario[LIMITE_PRODUTOS];

  int contador_produtos = 0;

  int opcao;



  printf("Iniciando Sistema de Estoque...\n");



  do {

    exibirMenu();

    

    // Tenta ler a opção

    if (scanf("%d", &opcao) != 1) {

      // Se a leitura falhar (ex: usuário digitou letra), define opção inválida

      opcao = -1;

      limparBuffer(); // Limpa o buffer de entrada

    } else {

       // Limpa o buffer após a leitura bem-sucedida (o '\n' que sobrou)

       limparBuffer();

    }



    switch (opcao) {

      case 1:

        adicionarProduto(inventario, &contador_produtos);

        break;



      case 2:

        emitirNotaFiscal(inventario, contador_produtos);

        break;



      case 0:

        printf("\nEncerrando o programa. Obrigado!\n");

        break;



      default:

        printf("\nOpcao invalida. Por favor, tente novamente.\n");

        break;

    }

  } while (opcao != 0);



  return 0;

}