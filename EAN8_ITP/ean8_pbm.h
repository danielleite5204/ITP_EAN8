#ifndef EAN8_PBM_H
#define EAN8_PBM_H

#include <stddef.h>

#define EAN8_DIGITOS 8
#define EAN8_AREAS_TOTAL 67   /* 3 (inicio) + 28 (esq) + 5 (centro) + 28 (dir) + 3 (fim) */
#define EAN8_BITS_DIGITO 7

/* Valores padrao para geracao da imagem */
#define PADRAO_MARGEM 4
#define PADRAO_LARGURA_AREA 3
#define PADRAO_ALTURA_CODIGO 50
#define PADRAO_ARQUIVO_SAIDA "ean8.pbm"

/* Parametros visuais dos digitos desenhados abaixo do codigo */
#define ESCALA_FONTE_DIGITO 2
#define LARGURA_FONTE_BASE 5
#define ALTURA_FONTE_BASE 7
#define ESPACO_BARRA_DIGITOS 4

/* Formatos PBM suportados */
#define PBM_FORMATO_P1 1
#define PBM_FORMATO_P4 4

typedef struct {
    int largura;
    int altura;
    unsigned char **pixels; /* matriz [altura][largura] com valores 0 (branco) ou 1 (preto) */
} ImagemPBM;

/* Validacao e calculo do digito verificador */
int validar_formato_identificador(const char *str);
int calcular_digito_verificador(const char *sete_digitos);
int validar_identificador_ean8(const char *codigo);

/* Codificacao EAN-8 (gera string de 67 caracteres '0' e '1') */
int codificar_ean8(const char *codigo8, char *bits_saida);

/* Gerenciamento de memoria e arquivos PBM (P1 ASCII e P4 Binario) */
ImagemPBM *criar_imagem_pbm(int largura, int altura);
void destruir_imagem_pbm(ImagemPBM *img);
int salvar_imagem_pbm_formato(const ImagemPBM *img, const char *caminho, int formato);
int salvar_imagem_pbm(const ImagemPBM *img, const char *caminho);
ImagemPBM *carregar_imagem_pbm(const char *caminho);

/* Altura total considerando barras e numeros abaixo */
int calcular_altura_total_pbm(int margem, int altura_codigo);

/* Desenha os 8 digitos abaixo do codigo de barras */
void desenhar_digitos_ean8(ImagemPBM *img, const char *codigo8, int margem, int px_area, int altura_codigo);

/* Decodificacao EAN-8 a partir de uma imagem PBM */
int extrair_ean8_da_imagem(const ImagemPBM *img, char *codigo_saida);

#endif