/* ERRORES CORREGIDOS:
   1. "include<stdio.h>" -> "#include<stdio.h>"  (faltaba el #)
   2. "structregistro reg" -> "struct registro reg"  (faltaba espacio)
   3. "scanf("%s",&reg.nombre)" -> "scanf("%s",reg.nombre)"  (& innecesario en arreglo de char)
*/

#include <stdio.h>      /* CORRECCION 1: se agrego el # */
#include <conio.h>
#include <string.h>
#define a "c:\\arch.dat"

struct registro
{
    int cliente;
    char nombre[20];
    float saldo;
};

int main()
{
    FILE *arch;
    struct registro reg;  /* CORRECCION 2: se agrego espacio entre struct y registro */
    char seguir;

    if ((arch = fopen(a, "wb")) == NULL)
        printf("No se pudo abrir el archivo");

    do
    {
        printf("\nIngrese numero de cliente: ");
        scanf("%d", &reg.cliente);
        printf("\nIngrese el nombre: ");
        scanf("%s", reg.nombre);  /* CORRECCION 3: se quito el & (nombre ya es direccion) */
        printf("\nIngrese el saldo: ");
        scanf("%f", &reg.saldo);

        fwrite(&reg, sizeof(reg), 1, arch);

        printf("Desea terminar s/n: ");
        scanf("\n%c", &seguir);
    }
    while (seguir == 'n');

    fclose(arch);
    getch();
    return 0;
}
