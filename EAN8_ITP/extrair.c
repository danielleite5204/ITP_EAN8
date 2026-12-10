#include "ean8_pbm.h"

#include <stdio.h>

int main(int argc, char *argv[]) {
    char caminho_buf[260] = {0};
    const char *caminho = NULL;

    if (argc >= 2) {
        caminho = argv[1];
    } else {
        printf("Digite o caminho do arquivo PBM: ");
        if (scanf("%259s", caminho_buf) != 1) {
            fprintf(stderr, "Erro: falha ao ler o caminho do arquivo.\n");
            return 1;
        }
        caminho = caminho_buf;
    }

    ImagemPBM *img = carregar_imagem_pbm(caminho);
    if (img == NULL) {
        fprintf(stderr, "Erro: nao foi possivel carregar a imagem PBM '%s'.\n", caminho);
        return 1;
    }

    char codigo_extraido[EAN8_DIGITOS + 1] = {0};
    if (!extrair_ean8_da_imagem(img, codigo_extraido)) {
        fprintf(stderr, "Erro: nao foi possivel extrair um codigo EAN-8 valido de '%s'.\n", caminho);
        destruir_imagem_pbm(img);
        return 1;
    }

    printf("Codigo EAN-8 extraido: %s\n", codigo_extraido);
    destruir_imagem_pbm(img);
    return 0;
}