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
    struct alumno mayor, menor;
    int total;
    int aprobados;
    int reprobados;
    float sumaTotal;
    float sumaReprobados;
    float promedio;
    float promedioReprobados;
    float porcentajeAprobados;
    int primero;

    total = 0;
    aprobados = 0;
    reprobados = 0;
    sumaTotal = 0;
    sumaReprobados = 0;
    promedio = 0;
    promedioReprobados = 0;
    porcentajeAprobados = 0;
    primero = 1;

    arch = fopen("alumnos.dat", "rb");
    if (arch == NULL)
    {
        printf("Error al abrir el archivo. Verifique que exista alumnos.dat\n");
        getch();
        return 1;
    }

    printf("\n");
    printf("%-12s %-20s %-20s %-6s\n", "DNI", "Apellido", "Nombre", "Nota");
    printf("------------------------------------------------------------\n");

    while (fread(&al, sizeof(al), 1, arch) == 1)
    {
        printf("%-12d %-20s %-20s %-6.2f\n", al.dni, al.apellido, al.nombre, al.nota);

        total++;
        sumaTotal += al.nota;

        if (al.nota >= 6)
        {
            aprobados++;
        }
        else
        {
            reprobados++;
            sumaReprobados += al.nota;
        }

        if (primero)
        {
            mayor = al;
            menor = al;
            primero = 0;
        }
        else
        {
            if (al.nota > mayor.nota)
                mayor = al;
            if (al.nota < menor.nota)
                menor = al;
        }
    }

    fclose(arch);

    if (total == 0)
    {
        printf("El archivo no contiene registros.\n");
        getch();
        return 0;
    }

    promedio = sumaTotal / total;
    porcentajeAprobados = (float)aprobados / total * 100;

    if (reprobados > 0)
        promedioReprobados = sumaReprobados / reprobados;

    printf("------------------------------------------------------------\n");
    printf("\nTotal de Alumnos: %d\n", total);
    printf("Alumno con la nota mas alta: %s, %s (%.2f)\n", mayor.apellido, mayor.nombre, mayor.nota);
    printf("Alumno con la nota mas baja: %s, %s (%.2f)\n", menor.apellido, menor.nombre, menor.nota);
    printf("Promedio general de los alumnos: %.2f\n", promedio);
    printf("Cantidad de alumnos con nota >= 6: %d\n", aprobados);
    printf("Cantidad de alumnos con nota < 6:  %d\n", reprobados);
    printf("Porcentaje de alumnos con nota >= 6: %.2f%%\n", porcentajeAprobados);

    if (reprobados > 0)
        printf("Promedio de alumnos con nota < 6: %.2f\n", promedioReprobados);
    else
        printf("Promedio de alumnos con nota < 6: N/A (no hay reprobados)\n");

    getch();
    return 0;
}
