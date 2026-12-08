#include "ean8_pbm.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int arquivo_existe(const char *caminho) {
    FILE *fp = fopen(caminho, "rb");
    if (fp != NULL) {
        fclose(fp);
        return 1;
    }
    return 0;
}

static int confirmar_sobrescrita(const char *caminho) {
    char resposta[32];
    printf("O arquivo '%s' ja existe. Deseja sobrescreve-lo? (s/n): ", caminho);
    fflush(stdout);

    if (fgets(resposta, sizeof(resposta), stdin) == NULL) {
        return 0;
    }

    resposta[strcspn(resposta, "\r\n")] = '\0';

    if (strcmp(resposta, "s") == 0 || strcmp(resposta, "S") == 0 ||
        strcmp(resposta, "sim") == 0 || strcmp(resposta, "SIM") == 0) {
        return 1;
    }
    return 0;
}

static int parse_inteiro_positivo(const char *arg, int *valor) {
    if (arg == NULL || *arg == '\0') {
        return 0;
    }
    char *endptr = NULL;
    long v = strtol(arg, &endptr, 10);
    if (*endptr != '\0' || v <= 0 || v > 10000) {
        return 0;
    }
    *valor = (int)v;
    return 1;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Uso: %s <identificador_8_digitos> [margem_px] [px_por_area] [altura_px] [arquivo.pbm] [P1|P4]\n", argv[0]);
        return 1;
    }

    const char *codigo = argv[1];

    if (!validar_formato_identificador(codigo)) {
        fprintf(stderr, "Erro: identificador invalido. Deve conter exatamente 8 digitos numericos.\n");
        return 1;
    }

    if (!validar_identificador_ean8(codigo)) {
        fprintf(stderr, "Erro: digito verificador invalido para o identificador '%s'.\n", codigo);
        return 1;
    }

    int margem = PADRAO_MARGEM;
    int px_area = PADRAO_LARGURA_AREA;
    int altura_codigo = PADRAO_ALTURA_CODIGO;
    const char *arquivo_saida = PADRAO_ARQUIVO_SAIDA;
    int formato = PBM_FORMATO_P4; /* Modo binario P4 por padrao */

    if (argc >= 3 && !parse_inteiro_positivo(argv[2], &margem)) {
        fprintf(stderr, "Erro: margem lateral invalida.\n");
        return 1;
    }
    if (argc >= 4 && !parse_inteiro_positivo(argv[3], &px_area)) {
        fprintf(stderr, "Erro: quantidade de pixels por area invalida.\n");
        return 1;
    }
    if (argc >= 5 && !parse_inteiro_positivo(argv[4], &altura_codigo)) {
        fprintf(stderr, "Erro: altura do codigo invalida.\n");
        return 1;
    }
    if (argc >= 6) {
        arquivo_saida = argv[5];
    }
    if (argc >= 7) {
        if (strcmp(argv[6], "P1") == 0 || strcmp(argv[6], "p1") == 0) {
            formato = PBM_FORMATO_P1;
        } else if (strcmp(argv[6], "P4") == 0 || strcmp(argv[6], "p4") == 0) {
            formato = PBM_FORMATO_P4;
        } else {
            fprintf(stderr, "Erro: formato PBM invalido (use P1 ou P4).\n");
            return 1;
        }
    }

    if (arquivo_existe(arquivo_saida)) {
        if (!confirmar_sobrescrita(arquivo_saida)) {
            fprintf(stderr, "arquivo resultante ja existe\n");
            return 1;
        }
    }

    char bits_codigo[EAN8_AREAS_TOTAL + 1];
    if (!codificar_ean8(codigo, bits_codigo)) {
        fprintf(stderr, "Erro ao codificar o identificador EAN-8.\n");
        return 1;
    }

    int largura_barra = EAN8_AREAS_TOTAL * px_area;
    int largura_img = largura_barra + 2 * margem;
    int altura_img = calcular_altura_total_pbm(margem, altura_codigo);

    ImagemPBM *img = criar_imagem_pbm(largura_img, altura_img);
    if (img == NULL) {
        fprintf(stderr, "Erro ao alocar memoria para a imagem PBM.\n");
        return 1;
    }

    for (int y = margem; y < margem + altura_codigo; y++) {
        for (int a = 0; a < EAN8_AREAS_TOTAL; a++) {
            unsigned char cor = (bits_codigo[a] == '1') ? 1 : 0;
            int x_base = margem + a * px_area;
            for (int dx = 0; dx < px_area; dx++) {
                img->pixels[y][x_base + dx] = cor;
            }
        }
    }

    desenhar_digitos_ean8(img, codigo, margem, px_area, altura_codigo);

    if (!salvar_imagem_pbm_formato(img, arquivo_saida, formato)) {
        fprintf(stderr, "Erro ao salvar o arquivo PBM '%s'.\n", arquivo_saida);
        destruir_imagem_pbm(img);
        return 1;
    }

    destruir_imagem_pbm(img);
    printf("Imagem PBM (P%d) '%s' gerada com sucesso para o codigo %s.\n", formato, arquivo_saida, codigo);
    return 0;
}