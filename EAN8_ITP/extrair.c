#include "ean8_pbm.h"
#include <stdio.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Uso: %s <arquivo.pbm>\n", argv[0]);
        return 1;
    }

    const char *caminho_pbm = argv[1];
    ImagemPBM *img = carregar_imagem_pbm(caminho_pbm);
    if (img == NULL) {
        fprintf(stderr, "Erro: arquivo PBM invalido ou inexistente ('%s').\n", caminho_pbm);
        return 1;
    }

    char codigo_extraido[EAN8_DIGITOS + 1];
    if (!extrair_ean8_da_imagem(img, codigo_extraido)) {
        fprintf(stderr, "Erro: codigo de barras EAN-8 nao encontrado na imagem.\n");
        destruir_imagem_pbm(img);
        return 1;
    }

    destruir_imagem_pbm(img);
    printf("%s\n", codigo_extraido);
    return 0;
}