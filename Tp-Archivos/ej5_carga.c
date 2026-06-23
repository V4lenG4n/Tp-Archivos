#include <stdio.h>
#include <conio.h>

struct alumno
{
    int dni;
    char apellido[30];
    char nombre[30];
    float nota;
};

int main()
{
    FILE *arch;
    struct alumno al;
    char seguir;

    arch = fopen("alumnos.dat", "wb");
    if (arch == NULL)
    {
        printf("Error al abrir el archivo\n");
        getch();
        return 1;
    }

    do
    {
        printf("\nIngrese DNI: ");
        scanf("%d", &al.dni);
        printf("Ingrese apellido: ");
        scanf("%s", al.apellido);
        printf("Ingrese nombre: ");
        scanf("%s", al.nombre);
        printf("Ingrese nota (0-10): ");
        scanf("%f", &al.nota);

        fwrite(&al, sizeof(al), 1, arch);

        printf("Desea cargar otro alumno? (s/n): ");
        scanf("\n%c", &seguir);
    }
    while (seguir == 's');

    fclose(arch);
    printf("\nArchivo generado exitosamente.\n");
    getch();
    return 0;
}
