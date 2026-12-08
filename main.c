/*
 * Perceptron multicapa (solo propagacion hacia delante / inferencia).
 *
 * Fichero "configuracion" (valores separados por espacios o saltos de linea):
 *   numCapas
 *   numEntradas
 *   para cada capa i:
 *     numNeuronas_i
 *     matriz de pesos (nEntradas_i x numNeuronas_i), por filas:
 *         w[0][0] .. w[0][n-1]  w[1][0] .. w[1][n-1] ...
 *     vector de umbrales (numNeuronas_i valores)
 *
 *   donde nEntradas_0 = numEntradas y nEntradas_i = numNeuronas_(i-1).
 *
 * Fichero "entrada": una fila de numEntradas valores por cada ejemplo.
 *
 * Para cada neurona k de la capa:  salida[k] = f( sum_j w[j][k] * x[j] - umbral[k] )
 * con f(x) = 1 / (1 + e^(-PENDIENTE * x)).
 */

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define FICHERO_CONFIGURACION "configuracion"
#define FICHERO_ENTRADA "entrada"

/* Pendiente de la sigmoide: un valor alto la aproxima a una funcion escalon. */
#define PENDIENTE 20.0f

typedef struct {
    int numEntradas;  /* entradas de esta capa (= neuronas de la capa anterior) */
    int numNeuronas;
    float *pesos;     /* numEntradas x numNeuronas, por filas */
    float *umbrales;  /* numNeuronas */
    float *salida;    /* numNeuronas */
} Capa;

typedef struct {
    int numCapas;
    int numEntradas;
    Capa *capas;
} Perceptron;

static float sigmoide(float x)
{
    /* Se calcula en double para conservar precision; el resultado se guarda en float. */
    return (float)(1.0 / (1.0 + exp(-(double)PENDIENTE * x)));
}

static void error(const char *mensaje)
{
    fprintf(stderr, "**Error: %s\n", mensaje);
    exit(EXIT_FAILURE);
}

static void *reservar(size_t n, size_t tam)
{
    void *p = calloc(n, tam);
    if (p == NULL)
        error("no hay memoria suficiente");
    return p;
}

static int leerEnteroPositivo(FILE *f, const char *que)
{
    int valor;
    if (fscanf(f, "%d", &valor) != 1 || valor <= 0) {
        fprintf(stderr, "**Error: valor no valido para %s en la configuracion\n", que);
        exit(EXIT_FAILURE);
    }
    return valor;
}

static void leerFloats(FILE *f, float *v, int n, const char *que)
{
    for (int i = 0; i < n; i++) {
        if (fscanf(f, "%f", &v[i]) != 1) {
            fprintf(stderr, "**Error: faltan valores en %s de la configuracion\n", que);
            exit(EXIT_FAILURE);
        }
    }
}

static void cargarConfiguracion(Perceptron *p, const char *ruta)
{
    FILE *f = fopen(ruta, "r");
    if (f == NULL)
        error("no se pudo abrir el fichero de configuracion");

    p->numCapas = leerEnteroPositivo(f, "el numero de capas");
    p->numEntradas = leerEnteroPositivo(f, "el numero de entradas");
    p->capas = reservar(p->numCapas, sizeof(Capa));

    int entradasCapa = p->numEntradas;
    for (int i = 0; i < p->numCapas; i++) {
        Capa *c = &p->capas[i];
        c->numEntradas = entradasCapa;
        c->numNeuronas = leerEnteroPositivo(f, "el numero de neuronas");
        c->pesos = reservar((size_t)c->numEntradas * c->numNeuronas, sizeof(float));
        c->umbrales = reservar(c->numNeuronas, sizeof(float));
        c->salida = reservar(c->numNeuronas, sizeof(float));

        leerFloats(f, c->pesos, c->numEntradas * c->numNeuronas, "la matriz de pesos");
        leerFloats(f, c->umbrales, c->numNeuronas, "el vector de umbrales");

        entradasCapa = c->numNeuronas;
    }

    fclose(f);
}

static void liberar(Perceptron *p)
{
    for (int i = 0; i < p->numCapas; i++) {
        free(p->capas[i].pesos);
        free(p->capas[i].umbrales);
        free(p->capas[i].salida);
    }
    free(p->capas);
}

static void imprimirVector(const char *formato, const float *v, int n)
{
    printf("(");
    for (int i = 0; i < n; i++) {
        if (i > 0)
            printf(", ");
        printf(formato, v[i]);
    }
    printf(")");
}

static void mostrarConfiguracion(const Perceptron *p)
{
    printf("\nCarga del Perceptron\n====================\n");
    printf("Numero de Capas: %d\n", p->numCapas);
    printf("Numero de Entradas: %d\n", p->numEntradas);

    for (int i = 0; i < p->numCapas; i++) {
        const Capa *c = &p->capas[i];
        printf("\nCapa %d\n", i);
        printf(" Numero de entradas: %d\n", c->numEntradas);
        printf(" Numero de neuronas: %d\n", c->numNeuronas);
        for (int j = 0; j < c->numEntradas; j++)
            for (int k = 0; k < c->numNeuronas; k++)
                printf("w[%d][%d]=%f\n", j, k, c->pesos[j * c->numNeuronas + k]);
        printf("Umbrales\n");
        for (int k = 0; k < c->numNeuronas; k++)
            printf("umbral[%d]=%f\n", k, c->umbrales[k]);
    }
}

/* Propaga la entrada x por una capa y deja el resultado en c->salida. */
static void propagarCapa(Capa *c, const float *x)
{
    for (int k = 0; k < c->numNeuronas; k++) {
        float suma = 0.0f;
        for (int j = 0; j < c->numEntradas; j++)
            suma += c->pesos[j * c->numNeuronas + k] * x[j];
        c->salida[k] = sigmoide(suma - c->umbrales[k]);
    }
}

/* Propaga la entrada por toda la red y devuelve la salida de la ultima capa. */
static const float *propagar(Perceptron *p, const float *entrada)
{
    const float *x = entrada;
    for (int i = 0; i < p->numCapas; i++) {
        propagarCapa(&p->capas[i], x);
        x = p->capas[i].salida;
    }
    return x;
}

int main(void)
{
    Perceptron per;

    printf("\n\t\t\t\t::PERCEPTRON MULTICAPA::\n");
    cargarConfiguracion(&per, FICHERO_CONFIGURACION);
    mostrarConfiguracion(&per);

    FILE *fEntrada = fopen(FICHERO_ENTRADA, "r");
    if (fEntrada == NULL) {
        liberar(&per);
        error("no se pudo abrir el fichero de entrada");
    }

    printf("\nEjecucion del Perceptron\n========================\n");

    float *entrada = reservar(per.numEntradas, sizeof(float));
    const Capa *ultima = &per.capas[per.numCapas - 1];
    int estado = EXIT_SUCCESS;

    for (;;) {
        int leidos = 0;
        while (leidos < per.numEntradas && fscanf(fEntrada, "%f", &entrada[leidos]) == 1)
            leidos++;

        if (leidos == 0) {
            if (!feof(fEntrada)) {
                fprintf(stderr, "**Error: valor no numerico en el fichero de entrada\n");
                estado = EXIT_FAILURE;
            }
            break;
        }
        if (leidos < per.numEntradas) {
            fprintf(stderr, "**Error: la ultima fila de entrada esta incompleta (%d de %d valores)\n",
                    leidos, per.numEntradas);
            estado = EXIT_FAILURE;
            break;
        }

        const float *salida = propagar(&per, entrada);

        printf("Entrada: ");
        imprimirVector("%.2f", entrada, per.numEntradas);
        printf("    ->    Salida: ");
        imprimirVector("%f", salida, ultima->numNeuronas);
        printf("\n");
    }

    if (estado == EXIT_SUCCESS)
        printf("\nEjecucion para todas las entradas terminada con exito.\n");

    fclose(fEntrada);
    free(entrada);
    liberar(&per);
    return estado;
}
