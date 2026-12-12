#ifndef EAN8_PBM_H
#define EAN8_PBM_H

#include <stddef.h>

#define EAN8_DIGITOS 8
#define EAN8_MODULOS 67

#define MARGEM_PADRAO 20
#define LARGURA_MODULO_PADRAO 4
#define ALTURA_BARRAS_PADRAO 80
#define ARQUIVO_SAIDA_PADRAO "ean8.pbm"
#define FORMATO_PADRAO "P1"

typedef struct {
    int largura;
    int altura;
    unsigned char **pixels; /* 0 = branco, 1 = preto */
} ImagemPBM;

/* Validacao e calculo do codigo EAN-8 */
int validar_formato_identificador(const char *codigo);
int calcular_digito_verificador(const char *codigo);
int validar_identificador_ean8(const char *codigo);

/* Codificacao em 67 modulos (101 + 4xL + 01010 + 4xR + 101) */
int codificar_ean8(const char *codigo, char modulos[EAN8_MODULOS + 1]);

/* Gerenciamento de memoria da imagem PBM */
ImagemPBM *criar_imagem_pbm(int largura, int altura);
void destruir_imagem_pbm(ImagemPBM *img);

/* Desenho do codigo de barras e dos digitos */
void desenhar_codigo_barras(ImagemPBM *img, const char modulos[EAN8_MODULOS + 1],
                            int margem_x, int margem_y, int largura_modulo, int altura_barras);
void desenhar_digitos_ean8(ImagemPBM *img, const char codigo[EAN8_DIGITOS + 1],
                           int margem_x, int y_topo_digitos, int largura_modulo, int altura_digitos);

/* Leitura e escrita em PBM (P1 = ASCII, P4 = binario) */
int salvar_imagem_pbm_formato(const ImagemPBM *img, const char *caminho, const char *formato);
ImagemPBM *carregar_imagem_pbm(const char *caminho);

/* Extracao e decodificacao a partir da imagem PBM */
int extrair_ean8_da_imagem(const ImagemPBM *img, char saida[EAN8_DIGITOS + 1]);

#endif