#include "ean8_pbm.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ALTURA_FONTE_BASE 7
#define LARGURA_FONTE_BASE 5

static const char *const L_CODE[10] = {
    "0001101", "0011001", "0010011", "0111101", "0100011",
    "0110001", "0101111", "0111011", "0110111", "0001011"
};

static const char *const R_CODE[10] = {
    "1110010", "1100110", "1101100", "1000010", "1011100",
    "1001110", "1010000", "1000100", "1001000", "1110100"
};

static const char *const FONTE_5X7[10][ALTURA_FONTE_BASE] = {
    { " ### ", "#   #", "#  ##", "# # #", "##  #", "#   #", " ### " }, /* 0 */
    { "  #  ", " ##  ", "  #  ", "  #  ", "  #  ", "  #  ", "#####" }, /* 1 */
    { " ### ", "#   #", "    #", "  ## ", " #   ", "#    ", "#####" }, /* 2 */
    { "#### ", "    #", "    #", " ### ", "    #", "    #", "#### " }, /* 3 */
    { "   # ", "  ## ", " # # ", "#  # ", "#####", "   # ", "   # " }, /* 4 */
    { "#####", "#    ", "#### ", "    #", "    #", "#   #", " ### " }, /* 5 */
    { " ### ", "#    ", "#    ", "#### ", "#   #", "#   #", " ### " }, /* 6 */
    { "#####", "    #", "   # ", "  #  ", "  #  ", "  #  ", "  #  " }, /* 7 */
    { " ### ", "#   #", "#   #", " ### ", "#   #", "#   #", " ### " }, /* 8 */
    { " ### ", "#   #", "#   #", " ####", "    #", "    #", " ### " }  /* 9 */
};

int validar_formato_identificador(const char *codigo) {
    if (codigo == NULL) {
        return 0;
    }
    if (strlen(codigo) != EAN8_DIGITOS) {
        return 0;
    }
    for (size_t i = 0; i < EAN8_DIGITOS; i++) {
        if (!isdigit((unsigned char)codigo[i])) {
            return 0;
        }
    }
    return 1;
}

int calcular_digito_verificador(const char *codigo) {
    int soma = 0;
    if (codigo == NULL) {
        return -1;
    }
    for (int i = 0; i < EAN8_DIGITOS - 1; i++) {
        if (!isdigit((unsigned char)codigo[i])) {
            return -1;
        }
        int dig = codigo[i] - '0';
        int peso = (i % 2 == 0) ? 3 : 1;
        soma += dig * peso;
    }
    return (10 - (soma % 10)) % 10;
}

int validar_identificador_ean8(const char *codigo) {
    if (!validar_formato_identificador(codigo)) {
        return 0;
    }
    int dv_calculado = calcular_digito_verificador(codigo);
    int dv_informado = codigo[EAN8_DIGITOS - 1] - '0';
    return dv_calculado == dv_informado;
}

int codificar_ean8(const char *codigo, char modulos[EAN8_MODULOS + 1]) {
    if (!validar_identificador_ean8(codigo) || modulos == NULL) {
        return 0;
    }

    int pos = 0;

    /* Guarda inicial: 101 */
    modulos[pos++] = '1';
    modulos[pos++] = '0';
    modulos[pos++] = '1';

    /* 4 digitos a esquerda (L_CODE) */
    for (int i = 0; i < 4; i++) {
        int d = codigo[i] - '0';
        memcpy(&modulos[pos], L_CODE[d], 7);
        pos += 7;
    }

    /* Marcador central: 01010 */
    memcpy(&modulos[pos], "01010", 5);
    pos += 5;

    /* 4 digitos a direita (R_CODE) */
    for (int i = 4; i < 8; i++) {
        int d = codigo[i] - '0';
        memcpy(&modulos[pos], R_CODE[d], 7);
        pos += 7;
    }

    /* Guarda final: 101 */
    modulos[pos++] = '1';
    modulos[pos++] = '0';
    modulos[pos++] = '1';

    modulos[EAN8_MODULOS] = '\0';
    return 1;
}

ImagemPBM *criar_imagem_pbm(int largura, int altura) {
    if (largura <= 0 || altura <= 0) {
        return NULL;
    }

    ImagemPBM *img = (ImagemPBM *)malloc(sizeof(ImagemPBM));
    if (img == NULL) {
        return NULL;
    }

    img->largura = largura;
    img->altura = altura;
    img->pixels = (unsigned char **)calloc((size_t)altura, sizeof(unsigned char *));
    if (img->pixels == NULL) {
        free(img);
        return NULL;
    }

    for (int y = 0; y < altura; y++) {
        img->pixels[y] = (unsigned char *)calloc((size_t)largura, sizeof(unsigned char));
        if (img->pixels[y] == NULL) {
            destruir_imagem_pbm(img);
            return NULL;
        }
    }

    return img;
}

void destruir_imagem_pbm(ImagemPBM *img) {
    if (img == NULL) {
        return;
    }
    if (img->pixels != NULL) {
        for (int y = 0; y < img->altura; y++) {
            free(img->pixels[y]);
        }
        free(img->pixels);
    }
    free(img);
}

void desenhar_codigo_barras(ImagemPBM *img, const char modulos[EAN8_MODULOS + 1],
                            int margem_x, int margem_y, int largura_modulo, int altura_barras) {
    if (img == NULL || modulos == NULL || largura_modulo <= 0 || altura_barras <= 0) {
        return;
    }

    for (int m = 0; m < EAN8_MODULOS; m++) {
        unsigned char cor = (modulos[m] == '1') ? 1 : 0;
        int x_inicio = margem_x + m * largura_modulo;

        for (int dy = 0; dy < altura_barras; dy++) {
            int y = margem_y + dy;
            if (y < 0 || y >= img->altura) {
                continue;
            }
            for (int dx = 0; dx < largura_modulo; dx++) {
                int x = x_inicio + dx;
                if (x >= 0 && x < img->largura) {
                    img->pixels[y][x] = cor;
                }
            }
        }
    }
}

static void desenhar_caractere_escalado(ImagemPBM *img, char digito, int x_esq, int y_topo,
                                        int escala_x, int escala_y) {
    if (digito < '0' || digito > '9' || escala_x <= 0 || escala_y <= 0) {
        return;
    }
    int idx = digito - '0';

    for (int ly = 0; ly < ALTURA_FONTE_BASE; ly++) {
        for (int lx = 0; lx < LARGURA_FONTE_BASE; lx++) {
            if (FONTE_5X7[idx][ly][lx] == '#') {
                for (int sy = 0; sy < escala_y; sy++) {
                    int py = y_topo + ly * escala_y + sy;
                    if (py < 0 || py >= img->altura) {
                        continue;
                    }
                    for (int sx = 0; sx < escala_x; sx++) {
                        int px = x_esq + lx * escala_x + sx;
                        if (px >= 0 && px < img->largura) {
                            img->pixels[py][px] = 1;
                        }
                    }
                }
            }
        }
    }
}

void desenhar_digitos_ean8(ImagemPBM *img, const char codigo[EAN8_DIGITOS + 1],
                           int margem_x, int y_topo_digitos, int largura_modulo, int altura_digitos) {
    if (img == NULL || codigo == NULL || largura_modulo <= 0 || altura_digitos <= 0) {
        return;
    }

    int escala_y = altura_digitos / ALTURA_FONTE_BASE;
    if (escala_y < 1) {
        escala_y = 1;
    }

    int escala_x = largura_modulo;
    if (escala_x < 1) {
        escala_x = 1;
    }

    int largura_char = LARGURA_FONTE_BASE * escala_x;
    int espaco_entre_digitos = largura_modulo;

    /* Bloco esquerdo (indices 0..3) comeca apos guarda inicial (3 modulos) */
    int bloco_esq_inicio = margem_x + 3 * largura_modulo;
    int bloco_esq_largura = 28 * largura_modulo;
    int total_4_digitos = 4 * largura_char + 3 * espaco_entre_digitos;
    int x_esq = bloco_esq_inicio + (bloco_esq_largura - total_4_digitos) / 2;

    for (int i = 0; i < 4; i++) {
        desenhar_caractere_escalado(img, codigo[i], x_esq, y_topo_digitos, escala_x, escala_y);
        x_esq += largura_char + espaco_entre_digitos;
    }

    /* Bloco direito (indices 4..7) comeca apos 3 + 28 + 5 = 36 modulos */
    int bloco_dir_inicio = margem_x + 36 * largura_modulo;
    int bloco_dir_largura = 28 * largura_modulo;
    int x_dir = bloco_dir_inicio + (bloco_dir_largura - total_4_digitos) / 2;

    for (int i = 4; i < 8; i++) {
        desenhar_caractere_escalado(img, codigo[i], x_dir, y_topo_digitos, escala_x, escala_y);
        x_dir += largura_char + espaco_entre_digitos;
    }
}

int salvar_imagem_pbm_formato(const ImagemPBM *img, const char *caminho, const char *formato) {
    if (img == NULL || caminho == NULL || formato == NULL || img->pixels == NULL) {
        return 0;
    }

    int eh_p1 = (strcmp(formato, "P1") == 0 || strcmp(formato, "p1") == 0);
    int eh_p4 = (strcmp(formato, "P4") == 0 || strcmp(formato, "p4") == 0);
    if (!eh_p1 && !eh_p4) {
        return 0;
    }

    FILE *fp = fopen(caminho, eh_p4 ? "wb" : "w");
    if (fp == NULL) {
        return 0;
    }

    if (eh_p1) {
        fprintf(fp, "P1\n%d %d\n", img->largura, img->altura);
        for (int y = 0; y < img->altura; y++) {
            for (int x = 0; x < img->largura; x++) {
                fputc(img->pixels[y][x] ? '1' : '0', fp);
                if (x + 1 < img->largura) {
                    fputc(' ', fp);
                }
            }
            fputc('\n', fp);
        }
    } else {
        fprintf(fp, "P4\n%d %d\n", img->largura, img->altura);
        int bytes_por_linha = (img->largura + 7) / 8;
        unsigned char *linha_bytes = (unsigned char *)calloc((size_t)bytes_por_linha, sizeof(unsigned char));
        if (linha_bytes == NULL) {
            fclose(fp);
            return 0;
        }

        for (int y = 0; y < img->altura; y++) {
            memset(linha_bytes, 0, (size_t)bytes_por_linha);
            for (int x = 0; x < img->largura; x++) {
                if (img->pixels[y][x]) {
                    linha_bytes[x / 8] |= (unsigned char)(1u << (7 - (x % 8)));
                }
            }
            if (fwrite(linha_bytes, 1, (size_t)bytes_por_linha, fp) != (size_t)bytes_por_linha) {
                free(linha_bytes);
                fclose(fp);
                return 0;
            }
        }
        free(linha_bytes);
    }

    fclose(fp);
    return 1;
}

static int ler_inteiro_pbm(FILE *fp, int *valor) {
    int c;
    while ((c = fgetc(fp)) != EOF) {
        if (c == '#') {
            while ((c = fgetc(fp)) != EOF && c != '\n') {
            }
        } else if (!isspace((unsigned char)c)) {
            ungetc(c, fp);
            break;
        }
    }
    if (c == EOF) {
        return 0;
    }
    if (fscanf(fp, "%d", valor) != 1) {
        return 0;
    }
    return 1;
}

static int ler_bit_p1(FILE *fp, int *bit) {
    int c;
    while ((c = fgetc(fp)) != EOF) {
        if (c == '#') {
            while ((c = fgetc(fp)) != EOF && c != '\n') {
            }
        } else if (!isspace((unsigned char)c)) {
            if (c == '0') {
                *bit = 0;
                return 1;
            }
            if (c == '1') {
                *bit = 1;
                return 1;
            }
            return 0;
        }
    }
    return 0;
}

static int ler_numero_magico_pbm(FILE *fp, char magia[3]) {
    int c;
    int idx = 0;
    while ((c = fgetc(fp)) != EOF) {
        if (c == '#') {
            while ((c = fgetc(fp)) != EOF && c != '\n') {
            }
        } else if (!isspace((unsigned char)c)) {
            magia[idx++] = (char)c;
            if (idx == 2) {
                magia[2] = '\0';
                return 1;
            }
        }
    }
    return 0;
}

ImagemPBM *carregar_imagem_pbm(const char *caminho) {
    if (caminho == NULL) {
        return NULL;
    }

    FILE *fp = fopen(caminho, "rb");
    if (fp == NULL) {
        return NULL;
    }

    char magia[3] = {0};
    int largura = 0;
    int altura = 0;

    if (!ler_numero_magico_pbm(fp, magia) ||
        !ler_inteiro_pbm(fp, &largura) ||
        !ler_inteiro_pbm(fp, &altura)) {
        fclose(fp);
        return NULL;
    }

    ImagemPBM *img = criar_imagem_pbm(largura, altura);
    if (img == NULL) {
        fclose(fp);
        return NULL;
    }

    if (strcmp(magia, "P1") == 0) {
        for (int y = 0; y < altura; y++) {
            for (int x = 0; x < largura; x++) {
                int val = 0;
                if (!ler_bit_p1(fp, &val)) {
                    destruir_imagem_pbm(img);
                    fclose(fp);
                    return NULL;
                }
                img->pixels[y][x] = (unsigned char)val;
            }
        }
    } else if (strcmp(magia, "P4") == 0) {
        /* Consome exatamente um caractere de espaco/quebra de linha apos altura */
        int sep = fgetc(fp);
        if (sep == '\r') {
            int next = fgetc(fp);
            if (next != '\n' && next != EOF) {
                ungetc(next, fp);
            }
        } else if (sep != '\n' && sep != EOF && !isspace((unsigned char)sep)) {
            ungetc(sep, fp);
        }

        int bytes_por_linha = (largura + 7) / 8;
        unsigned char *linha_bytes = (unsigned char *)malloc((size_t)bytes_por_linha);
        if (linha_bytes == NULL) {
            destruir_imagem_pbm(img);
            fclose(fp);
            return NULL;
        }

        for (int y = 0; y < altura; y++) {
            if (fread(linha_bytes, 1, (size_t)bytes_por_linha, fp) != (size_t)bytes_por_linha) {
                free(linha_bytes);
                destruir_imagem_pbm(img);
                fclose(fp);
                return NULL;
            }
            for (int x = 0; x < largura; x++) {
                unsigned char bit = (linha_bytes[x / 8] >> (7 - (x % 8))) & 1u;
                img->pixels[y][x] = bit;
            }
        }
        free(linha_bytes);
    } else {
        destruir_imagem_pbm(img);
        fclose(fp);
        return NULL;
    }

    fclose(fp);
    return img;
}

static int decodificar_bloco(const char *bits7, const char *const tabela[10]) {
    for (int d = 0; d < 10; d++) {
        if (strncmp(bits7, tabela[d], 7) == 0) {
            return d;
        }
    }
    return -1;
}

int extrair_ean8_da_imagem(const ImagemPBM *img, char saida[EAN8_DIGITOS + 1]) {
    if (img == NULL || saida == NULL || img->pixels == NULL || img->largura < EAN8_MODULOS || img->altura <= 0) {
        return 0;
    }

    /* Procura uma linha com maior quantidade de pixels pretos (regiao das barras) */
    int melhor_y = -1;
    int max_pretos = 0;

    for (int y = 0; y < img->altura; y++) {
        int pretos = 0;
        for (int x = 0; x < img->largura; x++) {
            if (img->pixels[y][x]) {
                pretos++;
            }
        }
        if (pretos > max_pretos) {
            max_pretos = pretos;
            melhor_y = y;
        }
    }

    if (melhor_y < 0 || max_pretos == 0) {
        return 0;
    }

    int x_inicio = -1;
    int x_fim = -1;
    for (int x = 0; x < img->largura; x++) {
        if (img->pixels[melhor_y][x]) {
            if (x_inicio < 0) {
                x_inicio = x;
            }
            x_fim = x;
        }
    }

    int largura_total_barras = x_fim - x_inicio + 1;
    if (largura_total_barras < EAN8_MODULOS) {
        return 0;
    }

    double passo = (double)largura_total_barras / (double)EAN8_MODULOS;
    char bits[EAN8_MODULOS + 1];

    for (int m = 0; m < EAN8_MODULOS; m++) {
        int cx = x_inicio + (int)((m + 0.5) * passo);
        if (cx >= img->largura) {
            cx = img->largura - 1;
        }
        bits[m] = img->pixels[melhor_y][cx] ? '1' : '0';
    }
    bits[EAN8_MODULOS] = '\0';

    /* Verifica guardas: inicio 101, centro 01010, fim 101 */
    if (strncmp(&bits[0], "101", 3) != 0 ||
        strncmp(&bits[31], "01010", 5) != 0 ||
        strncmp(&bits[64], "101", 3) != 0) {
        return 0;
    }

    char codigo_cand[EAN8_DIGITOS + 1];

    for (int i = 0; i < 4; i++) {
        int d = decodificar_bloco(&bits[3 + i * 7], L_CODE);
        if (d < 0) {
            return 0;
        }
        codigo_cand[i] = (char)('0' + d);
    }

    for (int i = 0; i < 4; i++) {
        int d = decodificar_bloco(&bits[36 + i * 7], R_CODE);
        if (d < 0) {
            return 0;
        }
        codigo_cand[4 + i] = (char)('0' + d);
    }

    codigo_cand[EAN8_DIGITOS] = '\0';

    if (!validar_identificador_ean8(codigo_cand)) {
        return 0;
    }

    strcpy(saida, codigo_cand);
    return 1;
}