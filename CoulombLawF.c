#include <stdio.h>
#include <math.h>
#include <tgmath.h>
int main() {
    int n = 3;// Tamaño fijo de los arreglos
    int i = 0;
    int j = 0;
    int filas = 3;
    char letra = 'x';
    double q_Main; //Definimos q_Main como la carga puntual
    const double K= 9e10; //Definimos constante de electricidad

        //Definimos 4 arreglos y dos matrices:
    double *rOrigin , * qMagnitudes, *res_aux, *res_F;
    double **rLocations, **result;
        //Origen de carga puntual (rOrigin)
        //Localizaciones de n magnitudes (rLocations)
        //N Magnitudes que afectan q_Main (qMagnitudes)
        //Arreglo que almacenara los resultados (result)

    // Asignar memoria para los arreglos
    rOrigin = (double *)malloc(n * sizeof(double));
    rLocations= (double **)malloc(n * sizeof(double *));
    qMagnitudes= (double *)malloc(n * sizeof(double));
    result= (double **)malloc(n * sizeof(double *));
    res_aux= (double *)malloc(n * sizeof(double));
    res_F= (double *)malloc(n * sizeof(double));

    if (rOrigin == NULL || rLocations == NULL || qMagnitudes == NULL || result == NULL || res_aux == NULL || res_F == NULL) {
        printf("Error al asignar memoria.\n");
        return 1;
    }
    int validarEntrada(double *valor, const char *mensaje) {
    char respuesta;
    while (1) {  // Bucle infinito hasta que se ingrese un valor válido
        printf("%s", mensaje);  // Mostrar el mensaje al usuario
        if (scanf("%lf", valor) != 1) {  // Intentar leer un número
            printf("Error: Entrada no valida. Debe ingresar un numero.\n");
            while (getchar() != '\n');  // Limpiar el buffer de entrada
        } else {
            printf("¿Es correcto el valor %.2lf? (s/n): ", *valor);  // Confirmar el valor
            scanf(" %c", &respuesta);  // Leer la respuesta del usuario
            if (respuesta == 's' || respuesta == 'S') {
                return 1;  // Entrada válida
            } else if (respuesta == 'n' || respuesta == 'N') {
                printf("Por favor, ingrese el valor nuevamente.\n");
            } else {
                printf("Respuesta no valida. Por favor, ingrese 's' o 'n'.\n");
            }
        }
    }
}

    validarEntrada(&q_Main, "Teclea el valor de la carga puntual (expresado en Nanocolumbios): \n");
    //Conversion de unidades
    q_Main =q_Main * 1e-6;
    //Lectura de coordenadas
        for(i=0; i<3; i++){
            char mensaje[100];
            sprintf(mensaje, "Teclea la coordenada >> %c << en el plano tridimensional de la carga puntual: [%c]\n", letra, letra);
        validarEntrada(&rOrigin[i], mensaje);
        letra++;
        }
    //Iteracion regresa a 0
         i=0;
    //Impresion de coordenadas para vista del usuario
        printf("Las coordenadas de la carga puntual son: \n");
       for (letra = 'x'; letra <= 'z'; letra++) {
        printf("%c: ", letra);
        printf("%.0lf", rOrigin[i]);
        printf("\n");
        i++;
        }
//Requisamiento de N magnitudes
printf("¿Cuantas magnitudes afectaran a la carga puntual?: \n");
scanf(" %i", &n);
// Asignar memoria para las columnas de rLocations
for (i = 0; i < 3; i++) {
        rLocations[i] = (double *)malloc(n * sizeof(double));
        if (rLocations[i] == NULL) {
            printf("Error: No se pudo asignar memoria.\n");
            return 1;
        }
    }
    // Asignar memoria para las columnas de result
for (i = 0; i < 3; i++) {
        result[i] = (double *)malloc(n * sizeof(double));
        if (result[i] == NULL) {
            printf("Error: No se pudo asignar memoria.\n");
            return 1;
        }
    }
// Función para validar y almacenar datos en rLocations
void validarEntradaM(double **rLocations, int n, int filas, const char *mensaje) {
    char respuesta;
    letra = 'x';
        for (int j = 0; j < filas; j++) {
            while (1) {  // Bucle infinito hasta que se ingrese un valor válido
                printf("%s Teclea la coordenada >> %c << en el plano tridimensional de la carga >> %d <<: [%c] \n ", mensaje ,letra++, i + 1, letra);
                if (scanf("%lf", &rLocations[i][j]) != 1) {  // Intentar leer un número
                    printf("Error: Entrada no válida. Debe ingresar un número.\n");
                    while (getchar() != '\n');  // Limpiar el buffer de entrada
                } else {
                    printf("¿Es correcto el valor %.2lf? (s/n): ", rLocations[i][j]);  // Confirmar el valor
                    scanf(" %c", &respuesta);  // Leer la respuesta del usuario
                    if (respuesta == 's' || respuesta == 'S') {
                        break;  // Salir del bucle si el valor es correcto
                    } else if (respuesta == 'n' || respuesta == 'N') {
                        printf("Por favor, ingrese el valor nuevamente.\n");
                    } else {
                        printf("Respuesta no válida. Por favor, ingrese 's' o 'n'.\n");
                    }
                }
            }
        }
}

      for(i=0; i<n; i++){
        char mensaje[100];

        sprintf(mensaje, "Teclea el valor de la carga %d (expresado en Nanocolumbios):\n", i+1);
        validarEntrada(&qMagnitudes[i], mensaje);
                sprintf(mensaje, " \n");
                validarEntradaM(rLocations, n, filas, mensaje);

       }
        for(i=0; i<n; i++){
                 printf("Magnitud %d :  %.0lf MC -------> [ ", i+1, qMagnitudes[i]);
            for(j=0; j<3; j++){

                printf("%.0lf ", rLocations[i][j]);

            }
             printf("]\n");
       }
          for(i=0; i<n; i++){
              qMagnitudes[i]*= 1e-7;
                qMagnitudes[i]=(K)* (q_Main)* (qMagnitudes[i]);
           //printf("%.4lf  ", qMagnitudes[i]);
                 printf("[ ");
            for(j=0; j<3; j++){
                 rLocations[i][j]=(rLocations[i][j])-(rOrigin[j]);
                  printf("%.0lf  ", rLocations[i][j]);
                  result[i][j]=rLocations[i][j]*qMagnitudes[i];
            //printf("%.6lf  ", result[i][j]);
                rLocations[i][j]=(rLocations[i][j])*(rLocations[i][j]);
           //printf("%.6lf  ", rLocations[i][j]);
                res_aux[i]+=rLocations[i][j];
            //printf("%.6lf  ", res_aux[i]);
            }
            printf("]\n");
            //printf("f: %.6lf \n  ", res_aux[i]);
            res_aux[i]=sqrt((res_aux[i]));
            //printf("d: %.6lf \n ", res_aux[i]);
             res_aux[i]=(res_aux[i])*(res_aux[i])*(res_aux[i]);
            //printf("e: %.6lf \n ", res_aux[i]);
            for(j=0; j<3; j++){
            //printf("sd: %.6lf \n  ", result[i][j]);
                 result[i][j]=(result[i][j])/(res_aux[i]);
            //printf("re: %.6lf \n  ", result[i][j]);
            }
       }
    for(j=0; j<3; j++){
                i=0;
                 result[i][j]=(result[i][j])+(result[i+1][j]);
            //printf("rsa: %.6lf \n  ", result[i][j]);
          }

                for(j=0; j<3; j++){
                        res_aux[i]=0;
            //printf("rsssa: %.6lf \n  ", result[i][j]);
               res_aux[i]=(result[i][j])*(result[i][j]);
            //printf("rsssasd: %.6lf \n  ", result[i][j]);
                 //res_aux[i]=sqrt((res_aux[i]));
            //printf("rssassa: %.14lf \n  ", res_aux[i]);
                 res_F[i]+=res_aux[i];
            //printf("rssassa: %.14lf \n  ", res_F[i]);
            }
int DigitoNoCero(double numero) {
    if (numero == 0.0) {
        return -1;  // Si el número es cero, no hay dígitos no cero
    }

    int posicion = 0;
    while (fabs(numero) < 1.0) {  // Mientras la parte entera sea cero
        numero *= 10.0;
        posicion++;
    }

    return posicion;  // Retorna la posición del primer dígito no cero
}
 res_F[i]=sqrt((res_F[i]));
char e='e';
double numero = res_F[i];
int posicion = DigitoNoCero(numero);
              printf("\n EL RESULTADO ES: %.15lf Newtons \n  ", res_F[i]);
       for (int i = 0; i < 3; i++) {
        free(rLocations[i]);  // Liberar cada fila
    }
     for (int i = 0; i < 3; i++) {
        free(result[i]);  // Liberar cada fila
    }
    free(rOrigin);
    free(rLocations);
    free(qMagnitudes);
    free(result);
    free(res_aux);
    free(res_F);
    return 0;
}
