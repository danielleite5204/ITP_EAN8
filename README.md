# ITP_EAN8 — Gerador e Extrator EAN-8 (PBM)

Projeto em **C** para gerar e decodificar códigos de barras **EAN-8** em imagens no formato **PBM** (**`P1`** ASCII como padrão e **`P4`** binário como opção), desenvolvido para a disciplina de **Introdução às Técnicas de Programação (ITP)**.

## Funcionalidades

- **Validação de EAN-8 e dígito verificador:** verifica o formato numérico de 8 dígitos e calcula/valida o dígito verificador.
- **Geração de imagem PBM:**
  - Formato **`P1` (ASCII)** como **padrão**.
  - Formato **`P4` (binário)** disponível como **opção**, empacotando pixels por linha em bits.
  - **Proteção contra sobrescrita:** recusa gravar sobre um arquivo já existente por padrão, exibindo mensagem de erro informando que o arquivo já existe e retornando código de erro (com opção explícita de sobrescrita, caso habilitada).
- **Leitura e extração (`P1` e `P4`):**
  - Leitura **`P1`** compatível com **pixels contíguos** (ex.: `010110...`), separados por espaços/quebras de linha e ignorando comentários (`#`).
  - Extrai o código EAN-8 a partir da imagem PBM e valida sua integridade.
- **Recursos bônus:**
  - Suporte completo a **P4** (escrita e leitura).
  - Renderização dos **dígitos abaixo das barras**.
  - Organização e documentação pronta para publicação no **GitHub**.

## Estrutura do Projeto

- `EAN8_ITP/ean8_pbm.h` — cabeçalho com definições, estruturas de configuração/formato e protótipos das funções.
- `EAN8_ITP/ean8_pbm.c` — validação EAN-8, codificação em barras, renderização dos dígitos, leitura/escrita `P1` e `P4`, verificação de existência de arquivo e extração.
- `EAN8_ITP/gerar.c` — programa de linha de comando para gerar a imagem `.pbm` (padrão `P1`, opção `P4`).
- `EAN8_ITP/extrair.c` — programa de linha de comando para ler a imagem `.pbm` (`P1` ou `P4`) e exibir o código EAN-8 extraído.

## Compilação

Dentro da pasta `EAN8_ITP`:

```powershell
gcc -Wall -Wextra -std=c11 -c ean8_pbm.c -o ean8_pbm.o
gcc -Wall -Wextra -std=c11 -c gerar.c -o gerar.o
gcc -Wall -Wextra -std=c11 -c extrair.c -o extrair.o

gcc gerar.o ean8_pbm.o -o gerar_ean8.exe
gcc extrair.o ean8_pbm.o -o extrair_ean8.exe