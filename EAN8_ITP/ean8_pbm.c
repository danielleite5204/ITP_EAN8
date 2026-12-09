#include "ean8_pbm.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Mapa 5x7 de cada digito ('#' = pixel preto, '.' = branco) */
static const char *FONTE_5X7[10][ALTURA_FONTE_BASE] = {
    { ".###.", "#...#", "#..##", "#.#.#", "##..#", "#...#", ".###." }, /* 0 */
    { "..#..", ".##..", "..#..", "..#..", "..#..", "..#..", ".###." }, /* 1 */
    { ".###.", "#...#", "....#", "..##.", ".#...", "#....", "#####" }, /* 2 */
    { "####.", "....#", "....#", ".###.", "....#", "....#", "####." }, /* 3 */
    { "...#.", "..##.", ".#.#.", "#..#.", "#####", "...#.", "...#." }, /* 4 */
    { "#####", "#....", "####.", "....#", "....#", "#...#", ".###." }, /* 5 */
    { ".###.", "#....", "####.", "#...#", "#...#", "#...#", ".###." }, /* 6 */
    { "#####", "....#", "...#.", "..#..", ".#...", ".#...", ".#..." }, /* 7 */
    { ".###.", "#...#", "#...#", ".###.", "#...#", "#...#", ".###." }, /* 8 */
    { ".###.", "#...#", "#...#", ".####", "....#", "....#", ".###." }  /* 9 */
};

int validar_formato_identificador(const char *str) {
    if (str == NULL) {
        return 0;
    }
    size_t len = strlen(str);
    if (len != EAN8_DIGITOS) {
        return 0;
    }
    for (size_t i = 0; i < len; i++) {
        if (!isdigit((unsigned char)str[i])) {
            return 0;
        }
    }
    return 1;
}

int calcular_digito_verificador(const char *sete_digitos) {
    int soma = 0;
    for (int i = 0; i < 7; i++) {
        int dig = sete_digitos[i] - '0';
        int peso = (i % 2 == 0) ? 3 : 1;
        soma += dig * peso;
    }
    int resto = soma % 10;
    return (resto == 0) ? 0 : (10 - resto);
}

int validar_identificador_ean8(const char *codigo) {
    if (!validar_formato_identificador(codigo)) {
        return 0;
    }
    int esperado = calcular_digito_verificador(codigo);
    int informado = codigo[7] - '0';
    return (esperado == informado) ? 1 : 0;
}

static const char *L_CODE[10] = {
    "0001101", /* 0 */
    "0011001", /* 1 */
    "0010011", /* 2 */
    "0111101", /* 3 */
    "0100011", /* 4 */
    "0110001", /* 5 */
    "0101111", /* 6 */
    "0111011", /* 7 */
    "0110111", /* 8 */
    "0001011"  /* 9 */
};

static const char *R_CODE[10] = {
    "1110010", /* 0 */
    "1100110", /* 1 */
    "1101100", /* 2 */
    "1000010", /* 3 */
    "1011100", /* 4 */
    "1001110", /* 5 */
    "1010000", /* 6 */
    "1000100", /* 7 */
    "1001000", /* 8 */
    "1110100"  /* 9 */
};

int codificar_ean8(const char *codigo8, char *bits_saida) {
    if (!validar_identificador_ean8(codigo8) || bits_saida == NULL) {
        return 0;
    }

    int pos = 0;
    memcpy(&bits_saida[pos], "101", 3);
    pos += 3;

    for (int i = 0; i < 4; i++) {
        int d = codigo8[i] - '0';
        memcpy(&bits_saida[pos], L_CODE[d], EAN8_BITS_DIGITO);
        pos += EAN8_BITS_DIGITO;
    }

    memcpy(&bits_saida[pos], "01010", 5);
    pos += 5;

    for (int i = 4; i < 8; i++) {
        int d = codigo8[i] - '0';
        memcpy(&bits_saida[pos], R_CODE[d], EAN8_BITS_DIGITO);
        pos += EAN8_BITS_DIGITO;
    }

    memcpy(&bits_saida[pos], "101", 3);
    pos += 3;

    bits_saida[pos] = '\0';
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
            for (int k = 0; k < y; k++) {
                free(img->pixels[k]);
            }
            free(img->pixels);
            free(img);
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

int salvar_imagem_pbm_formato(const ImagemPBM *img, const char *caminho, int formato) {
    if (img == NULL || img->pixels == NULL || caminho == NULL) {
        return 0;
    }
    if (formato != PBM_FORMATO_P1 && formato != PBM_FORMATO_P4) {
        return 0;
    }

    FILE *fp = fopen(caminho, "wb");
    if (fp == NULL) {
        return 0;
    }

    if (formato == PBM_FORMATO_P1) {
        fprintf(fp, "P1\n%d %d\n", img->largura, img->altura);
        for (int y = 0; y < img->altura; y++) {
            for (int x = 0; x < img->largura; x++) {
                fputc(img->pixels[y][x] ? '1' : '0', fp);
                if (x < img->largura - 1) {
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
                    int byte_idx = x / 8;
                    int bit_pos = 7 - (x % 8);
                    linha_bytes[byte_idx] |= (unsigned char)(1u << bit_pos);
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

int salvar_imagem_pbm(const ImagemPBM *img, const char *caminho) {
    return salvar_imagem_pbm_formato(img, caminho, PBM_FORMATO_P4);
}

static int ler_token_pbm(FILE *fp, char *buf, size_t tam_buf) {
    int c;
    while ((c = fgetc(fp)) != EOF) {
        if (isspace(c)) {
            continue;
        }
        if (c == '#') {
            while ((c = fgetc(fp)) != EOF && c != '\n') {
            }
            continue;
        }
        size_t i = 0;
        buf[i++] = (char)c;
        while (i + 1 < tam_buf && (c = fgetc(fp)) != EOF && !isspace(c) && c != '#') {
            buf[i++] = (char)c;
        }
        buf[i] = '\0';
        if (c == '#') {
            while ((c = fgetc(fp)) != EOF && c != '\n') {
            }
        }
        return 1;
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

    char token[64];
    if (!ler_token_pbm(fp, token, sizeof(token))) {
        fclose(fp);
        return NULL;
    }

    int formato = 0;
    if (strcmp(token, "P1") == 0) {
        formato = PBM_FORMATO_P1;
    } else if (strcmp(token, "P4") == 0) {
        formato = PBM_FORMATO_P4;
    } else {
        fclose(fp);
        return NULL;
    }

    if (!ler_token_pbm(fp, token, sizeof(token))) {
        fclose(fp);
        return NULL;
    }
    char *endptr = NULL;
    long largura = strtol(token, &endptr, 10);
    if (*endptr != '\0' || largura <= 0 || largura > 100000) {
        fclose(fp);
        return NULL;
    }

    if (!ler_token_pbm(fp, token, sizeof(token))) {
        fclose(fp);
        return NULL;
    }
    long altura = strtol(token, &endptr, 10);
    if (*endptr != '\0' || altura <= 0 || altura > 100000) {
        fclose(fp);
        return NULL;
    }

    ImagemPBM *img = criar_imagem_pbm((int)largura, (int)altura);
    if (img == NULL) {
        fclose(fp);
        return NULL;
    }

    if (formato == PBM_FORMATO_P1) {
        long total_pixels = largura * altura;
        for (long idx = 0; idx < total_pixels; idx++) {
            int c;
            int pixel_val = -1;
            while ((c = fgetc(fp)) != EOF) {
                if (isspace(c)) {
                    continue;
                }
                if (c == '#') {
                    while ((c = fgetc(fp)) != EOF && c != '\n') {
                    }
                    continue;
                }
                if (c == '0') {
                    pixel_val = 0;
                } else if (c == '1') {
                    pixel_val = 1;
                } else {
                    destruir_imagem_pbm(img);
                    fclose(fp);
                    return NULL;
                }
                break;
            }

            if (pixel_val == -1) {
                destruir_imagem_pbm(img);
                fclose(fp);
                return NULL;
            }

            int y = (int)(idx / largura);
            int x = (int)(idx % largura);
            img->pixels[y][x] = (unsigned char)pixel_val;
        }
    } else {
        int bytes_por_linha = ((int)largura + 7) / 8;
        unsigned char *linha_bytes = (unsigned char *)malloc((size_t)bytes_por_linha);
        if (linha_bytes == NULL) {
            destruir_imagem_pbm(img);
            fclose(fp);
            return NULL;
        }

        for (int y = 0; y < (int)altura; y++) {
            if (fread(linha_bytes, 1, (size_t)bytes_por_linha, fp) != (size_t)bytes_por_linha) {
                free(linha_bytes);
                destruir_imagem_pbm(img);
                fclose(fp);
                return NULL;
            }
            for (int x = 0; x < (int)largura; x++) {
                int byte_idx = x / 8;
                int bit_pos = 7 - (x % 8);
                img->pixels[y][x] = (unsigned char)((linha_bytes[byte_idx] >> bit_pos) & 1u);
            }
        }
        free(linha_bytes);
    }

    fclose(fp);
    return img;
}

int calcular_altura_total_pbm(int margem, int altura_codigo) {
    int altura_texto = ALTURA_FONTE_BASE * ESCALA_FONTE_DIGITO;
    return altura_codigo + ESPACO_BARRA_DIGITOS + altura_texto + (2 * margem);
}

static void desenhar_caractere_escalado(ImagemPBM *img, char digito, int x_ini, int y_ini, int escala) {
    if (digito < '0' || digito > '9') {
        return;
    }
    int idx = digito - '0';

    for (int ly = 0; ly < ALTURA_FONTE_BASE; ly++) {
        for (int lx = 0; lx < LARGURA_FONTE_BASE; lx++) {
            if (FONTE_5X7[idx][ly][lx] == '#') {
                for (int dy = 0; dy < escala; dy++) {
                    for (int dx = 0; dx < escala; dx++) {
                        int px = x_ini + lx * escala + dx;
                        int py = y_ini + ly * escala + dy;
                        if (px >= 0 && px < img->largura && py >= 0 && py < img->altura) {
                            img->pixels[py][px] = 1;
                        }
                    }
                }
            }
        }
    }
}

void desenhar_digitos_ean8(ImagemPBM *img, const char *codigo8, int margem, int px_area, int altura_codigo) {
    if (img == NULL || img->pixels == NULL || codigo8 == NULL) {
        return;
    }

    int y_base_texto = margem + altura_codigo + ESPACO_BARRA_DIGITOS;
    int largura_glifo = LARGURA_FONTE_BASE * ESCALA_FONTE_DIGITO;

    int inicio_esq_px = margem + 3 * px_area;
    int largura_esq_px = (4 * EAN8_BITS_DIGITO) * px_area;
    int passo_esq = largura_esq_px / 4;

    for (int i = 0; i < 4; i++) {
        int centro_x = inicio_esq_px + i * passo_esq + passo_esq / 2;
        int x_glifo = centro_x - largura_glifo / 2;
        desenhar_caractere_escalado(img, codigo8[i], x_glifo, y_base_texto, ESCALA_FONTE_DIGITO);
    }

    int inicio_dir_px = margem + 36 * px_area;
    int largura_dir_px = (4 * EAN8_BITS_DIGITO) * px_area;
    int passo_dir = largura_dir_px / 4;

    for (int i = 0; i < 4; i++) {
        int centro_x = inicio_dir_px + i * passo_dir + passo_dir / 2;
        int x_glifo = centro_x - largura_glifo / 2;
        desenhar_caractere_escalado(img, codigo8[4 + i], x_glifo, y_base_texto, ESCALA_FONTE_DIGITO);
    }
}

static int contar_linhas_com_preto(const ImagemPBM *img) {
    int count = 0;
    for (int y = 0; y < img->altura; y++) {
        for (int x = 0; x < img->largura; x++) {
            if (img->pixels[y][x] == 1) {
                count++;
                break;
            }
        }
    }
    return count;
}

static int escolher_linha_codigo(const ImagemPBM *img) {
    int melhor_y = -1;
    int maior_transicoes = -1;

    for (int y = 0; y < img->altura; y++) {
        int pretos = 0;
        int transicoes = 0;
        for (int x = 0; x < img->largura; x++) {
            if (img->pixels[y][x] == 1) {
                pretos++;
            }
            if (x > 0 && img->pixels[y][x] != img->pixels[y][x - 1]) {
                transicoes++;
            }
        }
        if (pretos >= EAN8_AREAS_TOTAL && transicoes > maior_transicoes) {
            maior_transicoes = transicoes;
            melhor_y = y;
        }
    }
    return melhor_y;
}

static int casar_padrao_em_areas(const char *areas, int inicio, const char *padrao) {
    size_t len = strlen(padrao);
    if (inicio < 0 || inicio + (int)len > EAN8_AREAS_TOTAL) {
        return 0;
    }
    for (size_t i = 0; i < len; i++) {
        if (areas[inicio + (int)i] != padrao[i]) {
            return 0;
        }
    }
    return 1;
}

static int decodificar_l(const char *sete_bits) {
    for (int d = 0; d < 10; d++) {
        if (strncmp(sete_bits, L_CODE[d], EAN8_BITS_DIGITO) == 0) {
            return d;
        }
    }
    return -1;
}

static int decodificar_r(const char *sete_bits) {
    for (int d = 0; d < 10; d++) {
        if (strncmp(sete_bits, R_CODE[d], EAN8_BITS_DIGITO) == 0) {
            return d;
        }
    }
    return -1;
}

int extrair_ean8_da_imagem(const ImagemPBM *img, char *codigo_saida) {
    if (img == NULL || img->pixels == NULL || codigo_saida == NULL) {
        return 0;
    }

    if (contar_linhas_com_preto(img) == 0) {
        return 0;
    }

    int y = escolher_linha_codigo(img);
    if (y < 0) {
        return 0;
    }

    int primeiro_preto = -1;
    int ultimo_preto = -1;
    for (int x = 0; x < img->largura; x++) {
        if (img->pixels[y][x] == 1) {
            if (primeiro_preto == -1) {
                primeiro_preto = x;
            }
            ultimo_preto = x;
        }
    }

    if (primeiro_preto == -1 || ultimo_preto <= primeiro_preto) {
        return 0;
    }

    int largura_total_codigo = ultimo_preto - primeiro_preto + 1;
    if (largura_total_codigo < EAN8_AREAS_TOTAL || largura_total_codigo % EAN8_AREAS_TOTAL != 0) {
        return 0;
    }

    int px_por_area = largura_total_codigo / EAN8_AREAS_TOTAL;

    char areas[EAN8_AREAS_TOTAL + 1];
    for (int a = 0; a < EAN8_AREAS_TOTAL; a++) {
        int inicio_x = primeiro_preto + a * px_por_area;
        int pretos_na_area = 0;
        for (int dx = 0; dx < px_por_area; dx++) {
            if (img->pixels[y][inicio_x + dx] == 1) {
                pretos_na_area++;
            }
        }
        areas[a] = (pretos_na_area * 2 >= px_por_area) ? '1' : '0';
    }
    areas[EAN8_AREAS_TOTAL] = '\0';

    if (!casar_padrao_em_areas(areas, 0, "101") ||
        !casar_padrao_em_areas(areas, 31, "01010") ||
        !casar_padrao_em_areas(areas, 64, "101")) {
        return 0;
    }

    char candidato[EAN8_DIGITOS + 1];

    for (int i = 0; i < 4; i++) {
        int dig = decodificar_l(&areas[3 + i * EAN8_BITS_DIGITO]);
        if (dig < 0) {
            return 0;
        }
        candidato[i] = (char)('0' + dig);
    }

    for (int i = 0; i < 4; i++) {
        int dig = decodificar_r(&areas[36 + i * EAN8_BITS_DIGITO]);
        if (dig < 0) {
            return 0;
        }
        candidato[4 + i] = (char)('0' + dig);
    }

    candidato[EAN8_DIGITOS] = '\0';

    if (!validar_identificador_ean8(candidato)) {
        return 0;
    }

    strcpy(codigo_saida, candidato);
    return 1;
}