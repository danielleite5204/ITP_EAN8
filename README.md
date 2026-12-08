# ITP_EAN8
# Gerador e Extrator EAN-8 (PBM)

Projeto em C para gerar e decodificar códigos de barras **EAN-8** no formato de imagem **PBM** (`P1` e `P4`), desenvolvido para a disciplina de Introdução às Técnicas de Programação (ITP).

## Arquivos

- `EAN8_ITP/ean8_pbm.h` — cabeçalho com definições e protótipos.
- `EAN8_ITP/ean8_pbm.c` — validação, codificação, leitura/escrita PBM e extração.
- `EAN8_ITP/gerar.c` — programa para gerar a imagem `.pbm`.
- `EAN8_ITP/extrair.c` — programa para ler a imagem `.pbm` e exibir o código.

## Compilação

Dentro da pasta `EAN8_ITP`:

```powershell
gcc -Wall -Wextra -std=c11 -c ean8_pbm.c -o ean8_pbm.o
gcc -Wall -Wextra -std=c11 -c gerar.c -o gerar.o
gcc -Wall -Wextra -std=c11 -c extrair.c -o extrair.o

gcc gerar.o ean8_pbm.o -o gerar_ean8.exe
gcc extrair.o ean8_pbm.o -o extrair_ean8.exe