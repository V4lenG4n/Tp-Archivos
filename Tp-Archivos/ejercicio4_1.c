#include <stdio.h>
#include <conio.h>

int main()
{
    FILE *arch;
    char nombres[5][30];
    char buffer[200];
    char nombre[30];
    int i, j;

    /* Cargar 5 nombres y guardarlos separados por punto */
    arch = fopen("nombres.txt", "w");
    if (arch == NULL)
    {
        printf("Error al abrir el archivo\n");
        getch();
        return 1;
    }

    for (i = 0; i < 5; i++)
    {
        printf("Ingrese nombre %d: ", i + 1);
        scanf("%s", nombres[i]);
        if (i < 4)
            fprintf(arch, "%s.", nombres[i]);
        else
            fprintf(arch, "%s", nombres[i]);
    }
    fclose(arch);

    /* Leer el archivo y mostrar un nombre por linea */
    arch = fopen("nombres.txt", "r");
    if (arch == NULL)
    {
        printf("Error al leer el archivo\n");
        getch();
        return 1;
    }

    fgets(buffer, sizeof(buffer), arch);
    fclose(arch);

    printf("\nContenido del archivo:\n");
    j = 0;
    for (i = 0; buffer[i] != '\0'; i++)
    {
        if (buffer[i] == '.')
        {
            nombre[j] = '\0';
            printf("%s\n", nombre);
            j = 0;
        }
        else
        {
            nombre[j++] = buffer[i];
        }
    }
    /* Ultimo nombre (sin punto al final) */
    if (j > 0)
    {
        nombre[j] = '\0';
        printf("%s\n", nombre);
    }

    getch();
    return 0;
}
