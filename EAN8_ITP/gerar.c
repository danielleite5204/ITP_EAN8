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
    char resposta[16] = {0};
    printf("O arquivo '%s' ja existe. Deseja sobrescrever? (s/n): ", caminho);
    if (scanf("%15s", resposta) != 1) {
        return 0;
    }
    return (resposta[0] == 's' || resposta[0] == 'S');
}

int main(int argc, char *argv[]) {
    char codigo_buf[32] = {0};
    const char *codigo = NULL;
    int margem = MARGEM_PADRAO;
    int largura_modulo = LARGURA_MODULO_PADRAO;
    int altura_barras = ALTURA_BARRAS_PADRAO;
    const char *arquivo_saida = ARQUIVO_SAIDA_PADRAO;
    const char *formato = FORMATO_PADRAO;

    if (argc >= 2) {
        codigo = argv[1];
    } else {
        printf("Digite o codigo EAN-8 (8 digitos): ");
        if (scanf("%31s", codigo_buf) != 1) {
            fprintf(stderr, "Erro: falha ao ler o codigo EAN-8.\n");
            return 1;
        }
        codigo = codigo_buf;
    }

    if (argc >= 3) {
        margem = atoi(argv[2]);
    }
    if (argc >= 4) {
        largura_modulo = atoi(argv[3]);
    }
    if (argc >= 5) {
        altura_barras = atoi(argv[4]);
    }
    if (argc >= 6) {
        arquivo_saida = argv[5];
    }
    if (argc >= 7) {
        formato = argv[6];
    }

    if (!validar_identificador_ean8(codigo)) {
        fprintf(stderr, "Erro: codigo EAN-8 invalido ('%s'). Verifique os 8 digitos e o digito verificador.\n", codigo);
        return 1;
    }

    if (margem < 0 || largura_modulo <= 0 || altura_barras <= 0) {
        fprintf(stderr, "Erro: parametros de dimensao invalidos.\n");
        return 1;
    }

    if (strcmp(formato, "P1") != 0 && strcmp(formato, "p1") != 0 &&
        strcmp(formato, "P4") != 0 && strcmp(formato, "p4") != 0) {
        fprintf(stderr, "Erro: formato invalido '%s'. Use P1 ou P4.\n", formato);
        return 1;
    }

    if (arquivo_existe(arquivo_saida) && !confirmar_sobrescrita(arquivo_saida)) {
        fprintf(stderr, "Erro: o arquivo '%s' ja existe e a sobrescrita foi recusada.\n", arquivo_saida);
        return 1;
    }

    char modulos[EAN8_MODULOS + 1];
    if (!codificar_ean8(codigo, modulos)) {
        fprintf(stderr, "Erro: falha ao codificar o identificador EAN-8.\n");
        return 1;
    }

    int altura_digitos = altura_barras / 3;
    if (altura_digitos < 14) {
        altura_digitos = 14;
    }
    int espaco_entre_barras_e_digitos = (margem > 4) ? 6 : 2;
    int largura_total = 2 * margem + EAN8_MODULOS * largura_modulo;
    int altura_total = 2 * margem + altura_barras + espaco_entre_barras_e_digitos + altura_digitos;

    ImagemPBM *img = criar_imagem_pbm(largura_total, altura_total);
    if (img == NULL) {
        fprintf(stderr, "Erro: falha ao alocar memoria para a imagem PBM.\n");
        return 1;
    }

    desenhar_codigo_barras(img, modulos, margem, margem, largura_modulo, altura_barras);
    desenhar_digitos_ean8(img, codigo, margem, margem + altura_barras + espaco_entre_barras_e_digitos,
                          largura_modulo, altura_digitos);

    if (!salvar_imagem_pbm_formato(img, arquivo_saida, formato)) {
        fprintf(stderr, "Erro: falha ao salvar o arquivo '%s'.\n", arquivo_saida);
        destruir_imagem_pbm(img);
        return 1;
    }

    printf("Imagem '%s' gerada com sucesso para o codigo %s.\n", arquivo_saida, codigo);
    destruir_imagem_pbm(img);
    return 0;
}