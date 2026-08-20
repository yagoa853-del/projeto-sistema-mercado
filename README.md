# 🛒 Sistema de Gestão de Estoque e Emissão de Nota Fiscal em C

Um sistema simples e interativo em linha de comando (CLI) desenvolvido em linguagem C para gerenciamento de estoque, cálculo de descontos e emissão de notas fiscais/resumo de compras.

---

## 📌 Funcionalidades

- **Cadastro de Produtos:**
  - Nome do produto (até 49 caracteres).
  - Preço unitário.
  - Quantidade em estoque.
  - Cálculo automático de subtotal.
- **Gestão de Descontos:**
  - Pergunta interativa se o item possui desconto.
  - Aplicação de desconto percentual (%) sobre o subtotal.
  - Validação para evitar descontos negativos.
- **Emissão de Nota Fiscal / Resumo:**
  - Exibição de tabela formatada com todos os produtos cadastrados.
  - Detalhamento de preço, quantidade, % de desconto e total final por item.
  - Cálculo e exibição do **Total Geral** do inventário/compra.
- **Tratamento de Buffer e Entradas:**
  - Limpeza de buffer de entrada (`stdin`) para evitar bugs de leitura interativa com `scanf`.
  - Controle de limite máximo de produtos suportados (padrão: 100 itens).

---

## 🛠️ Estrutura do Código

O código está organizado em torno da estrutura `Produto`:

```c
typedef struct {
  char nome[50];
  float preco;
  int quantidade;
  float descontoPercentual;
  float valorDesconto;
  float totalFinal;
} Produto;
```

### Principais Funções:
- `exibirMenu()`: Exibe o menu principal de navegação.
- `adicionarProduto()`: Realiza o fluxo de leitura dos dados e cadastro.
- `aplicarDesconto()` / `calcularTotalAplicarDesconto()`: Módulo responsável pelos cálculos de descontos e totais finais.
- `emitirNotaFiscal()`: Imprime a tabela relacional e o valor total acumulado.
- `limparBuffer()`: Auxiliar para esvaziar o buffer do teclado e garantir robustez na leitura de dados.

---

## 🚀 Como Compilar e Executar

### Pré-requisitos
Você precisará de um compilador C instalado em seu sistema (como `gcc`, `clang` ou `MSVC`).

### No Linux / macOS:
1. Abre o terminal e navegue até a pasta do arquivo.
2. Compile o código:
   ```bash
   gcc -o sistema_estoque main.c
   ```
3. Execute o programa:
   ```bash
   ./sistema_estoque
   ```

### No Windows (MinGW / GCC):
1. Abra o Prompt de Comando ou PowerShell.
2. Compile o código:
   ```cmd
   gcc -o sistema_estoque.exe main.c
   ```
3. Execute o programa:
   ```cmd
   sistema_estoque.exe
   ```

---

## 🖥️ Exemplo de Uso

```text
===================================
   SISTEMA DE GESTAO DE ESTOQUE
===================================
1. Cadastrar Novo Produto
2. Emitir Nota Fiscal (Resumo)
0. Sair
-----------------------------------
Escolha uma opcao: 1

--- Cadastro de Produto #1 ---
Nome do produto: Notebook
Preço unitário: 2500.00
Quantidade: 2
O item 'Notebook' possui desconto? (sim/nao): sim
Digite o valor do desconto (%): 10

Produto Cadastrado com Sucesso:
 Subtotal: 5000.00
 Desconto Aplicado: 10.00%
 Total Final: 4500.00
```

### Exemplo de Nota Fiscal Gerada:
```text
======================================================
        NOTA FISCAL - RESUMO DE COMPRA      
======================================================
| N. | Produto        | Preço | Qtd | Desc. | Total |
|----|----------------|--------|-----|-------|-------|
| 1  | Notebook       | 2500.00|   2 |  10.0 |4500.00|
|----|----------------|--------|-----|-------|-------|
|                TOTAL GERAL: 4500.00 |
======================================================
```

---

## ⚙️ Configurações

Para alterar o limite máximo de produtos no estoque, modifique a constante `#define LIMITE_PRODUTOS` no início do código:

```c
#define LIMITE_PRODUTOS 100 // Altere este valor conforme necessário
```

---

## 📝 Licença

Este projeto é de uso livre para fins acadêmicos e de aprendizado.
