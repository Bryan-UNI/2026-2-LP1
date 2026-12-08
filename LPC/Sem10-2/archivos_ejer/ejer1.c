/*
 * EJERCICIO 1: Bitácora de Notas y Análisis de Caracteres (Modos "w", "a" y "r")
 *
 * Objetivo: Practicar creación, escritura incremental y doble lectura (por línea y
 * carácter por carácter) siguiendo la estructura exacta de la clase.
 *
 * Instrucciones:
 * 1. Crea un archivo llamado "bitacora.txt" en modo escritura ("w"). Valida si
 *    el puntero es NULL. Escribe 3 registros con el formato:
 *       Codigo,Curso,Nota
 *    Por ejemplo:
 *       SW303,Lenguaje C,18
 *       MA201,Estadistica,16
 *       FI101,Fisica I,15
 *    Cierra el archivo.
 *
 * 2. Vuelve a abrir "bitacora.txt", esta vez en modo incremental ("a") para no
 *    borrar los 3 registros anteriores. Valida si es NULL y agrega 2 registros más
 *    con el mismo formato. Cierra el archivo.
 *
 * 3. Abre "bitacora.txt" en modo lectura ("r") y muestra todo su contenido en
 *    consola leyendo línea por línea con fgets() y un buffer char linea[100].
 *    Cierra el archivo.
 *
 * 4. Abre nuevamente "bitacora.txt" en modo lectura ("r") y recórrelo carácter
 *    por carácter usando fgetc() (almacenando en una variable de tipo int hasta EOF)
 *    para contar e imprimir al final:
 *       - Cantidad total de líneas (contando los saltos de línea '\n').
 *       - Cantidad total de comas (',') en el archivo.
 *    Cierra el archivo.
 */

#include <stdio.h>
#include <string.h>
typedef char cadena[101];

void quitar_salto(cadena s){
    size_t len = strlen(s);
    if(len>0 && s[len-1] == '\n'){
        s[len-1] = '\0';
    }
}
int main() {
    FILE *archivo;
    int nota;
    cadena codigo, curso;
    archivo = fopen("bitacora.txt", "w");

    if(archivo == NULL){
        printf("Error al abrir el archivo\n");
        return 1;
    }

    for(int i=0; i<3; i++){
        printf("Ingresa la informacion del curso %d:\n", i+1);

        printf("Codigo: ");
        fgets(codigo, 101, stdin);
        quitar_salto(codigo);
        
        printf("Curso: ");
        fgets(curso, 101, stdin);
        quitar_salto(curso);

        printf("Nota: ");
        scanf("%d", &nota);
        getchar();

        fprintf(archivo, "%s,%s,%d\n", codigo, curso, nota);
    }
    fclose(archivo);


    archivo = fopen("bitacora.txt", "a");
    if(archivo == NULL){
        printf("Error al abrir el archivo\n");
        return 1;
    }

    for(int i=3; i<5; i++){
        printf("Ingresa la informacion del curso %d:\n", i+1);

        printf("Codigo: ");
        fgets(codigo, 101, stdin);
        quitar_salto(codigo);
        
        printf("Curso: ");
        fgets(curso, 101, stdin);
        quitar_salto(curso);

        printf("Nota: ");
        scanf("%d", &nota);
        getchar();

        fprintf(archivo, "%s,%s,%d\n", codigo, curso, nota);
    }

    printf("Informacion adicional agregada correctamente\n\n");

    fclose(archivo);



    archivo = fopen("bitacora.txt", "r");
    cadena linea;

    if(archivo == NULL){
        printf("Error al abrir el archivo\n");
        return 1;
    }

    while(fgets(linea, sizeof(linea), archivo) != NULL){
        printf("%s", linea);
    }

    fclose(archivo);

    

    int cantidad_comas = 0, cantidad_saltos = 0, caracter;
    archivo = fopen("bitacora.txt", "r");
    if(archivo == NULL){
        printf("Error al abrir el archivo\n");
        return 1;
    }

    while(( caracter = fgetc(archivo)) != EOF){
        if(caracter == ','){
            cantidad_comas++;
        }
        if(caracter == '\n'){
            cantidad_saltos++;
        }
    }

    fclose(archivo);

    printf("Cantidad de comas encontradas en el archivo: %d\n", cantidad_comas);
    printf("Cantidad de saltos de linea en el archivo: %d\n", cantidad_saltos);

    return 0;
}