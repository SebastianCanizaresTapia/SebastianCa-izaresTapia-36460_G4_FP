// Autor: Jhostyn Adriano Paca Pérez, Samanta Simba, Sebastian Canizares
// NRC: 36460
// fecha: 07/12/2026
// Taller revisado ESTRUCTURAS Y FUNCIONES PARA ARCHIVOS.docx
#include <stdio.h>  // para usar scanf, printf, fopen, fclose, fgets, fprintf, sscanf, remove, rename
#include <string.h>
#include <ctype.h>  // para saber si el/los caracteres son numeros
#include <direct.h>

#define CARPETA "ESTUDIANTE_CRUD"
#define ARCHIVO "ESTUDIANTE_CRUD/ESTUDIANTE CRUD.txt"
#define ARCHIVO_TEMP "ESTUDIANTE_CRUD/temp.txt"

typedef struct
{
    char id[10];
    char apellidos[50];
    char nombres[50];
    char correo[80];
    float notaP1;
    float notaP2;
    float notaP3;
    float promedio;
    char estado[15];
} Estudiante;

void crearCarpeta(void);
void limpiarBuffer(void);
int validarID(char id[]);
int validarCorreo(char correo[]);
float ingresarNota(char mensaje[]);
void calcularPromedio(Estudiante *e);
int parsearLinea(const char *linea, Estudiante *e);
void guardarEstudianteLinea(FILE *archivo, const Estudiante *e);
int compararTextoSinMayus(const char *a, const char *b);
int existeID(const char *idBuscado);
int existeCorreo(const char *correoBuscado);
int existeNombreCompleto(const char *nombres, const char *apellidos);
void solicitarIDValido(const char *prompt, char destino[]);
void registrarEstudiante(void);
void listarEstudiantes(void);
void editarIDEstudiante(void);
void borrarEstudiante(void);
int mostrarMenu(void);

int main(void)
{
    int opcion;
    crearCarpeta();

    do
    {
        opcion = mostrarMenu();
        switch (opcion)
        {
        case 1:
            registrarEstudiante();
            break;
        case 2:
            listarEstudiantes();
            break;
        case 3:
            editarIDEstudiante();
            break;
        case 4:
            borrarEstudiante();
            break;
        case 5:
            printf("\nFin del programa.\n");
            break;
        default:
            printf("\nERROR: Opcion no valida. Intente de nuevo.\n");
            break;
        }
    } while (opcion != 5);

    return 0;
}

void crearCarpeta(void)
{
    _mkdir(CARPETA);
}

void limpiarBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}

int validarID(char id[])
{
    int i;
    if (strlen(id) != 9)
        return 0;
    if (id[0] != 'L' && id[0] != 'l')
        return 0;
    for (i = 1; i < 9; i++)
    {
        if (!isdigit((unsigned char)id[i]))
            return 0;
    }
    id[0] = 'L';
    return 1;
}

int validarCorreo(char correo[])
{
    char dominio[] = "@espe.edu.ec";
    int lc = strlen(correo);
    int ld = strlen(dominio);
    if (lc <= ld)
        return 0;
    return strcmp(correo + lc - ld, dominio) == 0;
}

float ingresarNota(char mensaje[])
{
    float nota;
    do
    {
        printf("%s", mensaje);
        if (scanf("%f", &nota) != 1)
        {
            limpiarBuffer();
            printf("ERROR: Ingrese un numero valido entre 0 y 20.\n");
            nota = -1;
            continue;
        }
        limpiarBuffer();
        if (nota < 0 || nota > 20)
            printf("ERROR: La nota debe estar entre 0 y 20.\n");
    } while (nota < 0 || nota > 20);
    return nota;
}

void calcularPromedio(Estudiante *e)
{
    e->promedio = (e->notaP1 + e->notaP2 + e->notaP3) / 3.0f;
    if (e->promedio >= 14.0f)
        strcpy(e->estado, "APROBADO");
    else
        strcpy(e->estado, "NO APROBADO");
}

int parsearLinea(const char *linea, Estudiante *e)
{
    int campos = sscanf(
        linea,
        "%9[^|]|%49[^|]|%49[^|]|%79[^|]|%f|%f|%f|%f|%14[^\n]",
        e->id,
        e->apellidos,
        e->nombres,
        e->correo,
        &e->notaP1,
        &e->notaP2,
        &e->notaP3,
        &e->promedio,
        e->estado);
    return campos == 9;
}

void guardarEstudianteLinea(FILE *archivo, const Estudiante *e)
{
    fprintf(
        archivo,
        "%s|%s|%s|%s|%.2f|%.2f|%.2f|%.2f|%s\n",
        e->id,
        e->apellidos,
        e->nombres,
        e->correo,
        e->notaP1,
        e->notaP2,
        e->notaP3,
        e->promedio,
        e->estado);
}

int compararTextoSinMayus(const char *a, const char *b)
{
    while (*a && *b)
    {
        unsigned char ca = (unsigned char)tolower((unsigned char)*a);
        unsigned char cb = (unsigned char)tolower((unsigned char)*b);
        if (ca != cb)
            return (int)ca - (int)cb;
        a++;
        b++;
    }
    return (int)(unsigned char)tolower((unsigned char)*a) -
           (int)(unsigned char)tolower((unsigned char)*b);
}

int existeID(const char *idBuscado)
{
    FILE *archivo = fopen(ARCHIVO, "r");
    char linea[512];
    Estudiante e;

    if (archivo == NULL)
        return 0;

    while (fgets(linea, sizeof(linea), archivo) != NULL)
    {
        if (parsearLinea(linea, &e) && strcmp(e.id, idBuscado) == 0)
        {
            fclose(archivo);
            return 1;
        }
    }

    fclose(archivo);
    return 0;
}

int existeCorreo(const char *correoBuscado)
{
    FILE *archivo = fopen(ARCHIVO, "r");
    char linea[512];
    Estudiante e;

    if (archivo == NULL)
        return 0;

    while (fgets(linea, sizeof(linea), archivo) != NULL)
    {
        if (parsearLinea(linea, &e) && compararTextoSinMayus(e.correo, correoBuscado) == 0)
        {
            fclose(archivo);
            return 1;
        }
    }

    fclose(archivo);
    return 0;
}

int existeNombreCompleto(const char *nombres, const char *apellidos)
{
    FILE *archivo = fopen(ARCHIVO, "r");
    char linea[512];
    Estudiante e;

    if (archivo == NULL)
        return 0;

    while (fgets(linea, sizeof(linea), archivo) != NULL)
    {
        if (parsearLinea(linea, &e) &&
            compararTextoSinMayus(e.nombres, nombres) == 0 &&
            compararTextoSinMayus(e.apellidos, apellidos) == 0)
        {
            fclose(archivo);
            return 1;
        }
    }

    fclose(archivo);
    return 0;
}

void solicitarIDValido(const char *prompt, char destino[])
{
    char texto[100];
    do
    {
        printf("%s", prompt);
        scanf("%99s", texto);
        limpiarBuffer();
        if (!validarID(texto))
            printf("ERROR: Formato de ID incorrecto (Ej. L00007077).\n");
    } while (!validarID(texto));
    strcpy(destino, texto);
}

int mostrarMenu(void)
{
    int opcion;
    printf("\n========================================\n");
    printf("   SISTEMA DE ESTUDIANTES ESPE (CRUD)\n");
    printf("========================================\n");
    printf("1. Registrar estudiante\n");
    printf("2. Ver lista de usuarios\n");
    printf("3. Editar ID de un usuario\n");
    printf("4. Borrar ID de usuario\n");
    printf("5. Salir\n");
    printf("Seleccione una opcion: ");

    if (scanf("%d", &opcion) != 1)
    {
        limpiarBuffer();
        return -1;
    }
    limpiarBuffer();
    return opcion;
}

void registrarEstudiante(void)
{
    FILE *archivo;
    Estudiante e;
    char continuar;

    do
    {
        printf("\n========================================\n");
        printf(" REGISTRO DE ESTUDIANTE ESPE\n");
        printf("========================================\n");

        do
        {
            solicitarIDValido("Ingrese ID (Ej. L00007077): ", e.id);
            if (existeID(e.id))
                printf("ERROR: Ya existe un estudiante registrado con el ID %s.\n", e.id);
        } while (existeID(e.id));

        do
        {
            printf("Ingrese apellidos: ");
            scanf(" %49[^\n]", e.apellidos);
            limpiarBuffer();

            printf("Ingrese nombres: ");
            scanf(" %49[^\n]", e.nombres);
            limpiarBuffer();

            if (existeNombreCompleto(e.nombres, e.apellidos))
                printf("ERROR: Ya existe un estudiante registrado con el nombre '%s %s'.\n", e.nombres, e.apellidos);
        } while (existeNombreCompleto(e.nombres, e.apellidos));

        do
        {
            printf("Ingrese correo institucional: ");
            scanf(" %79[^\n]", e.correo);
            limpiarBuffer();
            if (!validarCorreo(e.correo))
                printf("ERROR: El correo debe terminar en @espe.edu.ec\n");
            else if (existeCorreo(e.correo))
                printf("ERROR: El correo '%s' ya esta registrado.\n", e.correo);
        } while (!validarCorreo(e.correo) || existeCorreo(e.correo));

        e.notaP1 = ingresarNota("Ingrese Nota P1: ");
        e.notaP2 = ingresarNota("Ingrese Nota P2: ");
        e.notaP3 = ingresarNota("Ingrese Nota P3: ");

        calcularPromedio(&e);
        printf("\nPromedio: %.2f\n", e.promedio);
        printf("Estado  : %s\n", e.estado);

        archivo = fopen(ARCHIVO, "a");
        if (archivo == NULL)
        {
            printf("ERROR: No se pudo abrir el archivo.\n");
            return;
        }

        guardarEstudianteLinea(archivo, &e);
        fclose(archivo);
        printf("Registro guardado correctamente.\n");

        printf("\nDesea registrar otro estudiante? (S/N): ");
        scanf(" %c", &continuar);
        limpiarBuffer();
    } while (continuar == 'S' || continuar == 's');
}

void listarEstudiantes(void)
{
    FILE *archivo = fopen(ARCHIVO, "r");
    char linea[512];
    Estudiante e;
    int contador = 0;

    printf("\n========================================\n");
    printf("        LISTA DE USUARIOS REGISTRADOS\n");
    printf("========================================\n");

    if (archivo == NULL)
    {
        printf("No hay registros disponibles todavia.\n");
        return;
    }

    while (fgets(linea, sizeof(linea), archivo) != NULL)
    {
        if (parsearLinea(linea, &e))
        {
            contador++;
            printf("\n[%d] ID      : %s\n", contador, e.id);
            printf("    Nombre  : %s %s\n", e.nombres, e.apellidos);
            printf("    Correo  : %s\n", e.correo);
            printf("    Notas   : P1=%.2f | P2=%.2f | P3=%.2f\n", e.notaP1, e.notaP2, e.notaP3);
            printf("    Promedio: %.2f (%s)\n", e.promedio, e.estado);
        }
    }

    fclose(archivo);

    if (contador == 0)
    {
        printf("El archivo existe pero no contiene registros validos.\n");
    }
    else
    {
        printf("\nTotal de usuarios: %d\n", contador);
    }
}

void editarIDEstudiante(void)
{
    char idActual[10];
    char nuevoID[10];
    FILE *origen, *destino;
    char linea[512];
    Estudiante e;
    int encontrado = 0;

    printf("\n========================================\n");
    printf("        EDITAR ID DE UN USUARIO\n");
    printf("========================================\n");

    origen = fopen(ARCHIVO, "r");
    if (origen == NULL)
    {
        printf("No existe el archivo de registros para editar.\n");
        return;
    }

    solicitarIDValido("Ingrese el ID actual a editar (Ej. L00007077): ", idActual);

    if (!existeID(idActual))
    {
        printf("No se encontro ningun usuario con el ID %s.\n", idActual);
        fclose(origen);
        return;
    }

    do
    {
        solicitarIDValido("Ingrese el nuevo ID (Ej. L00008888): ", nuevoID);
        if (strcmp(idActual, nuevoID) == 0)
        {
            printf("El nuevo ID es igual al ID actual. Ingrese uno diferente.\n");
        }
        else if (existeID(nuevoID))
        {
            printf("ERROR: Ya existe otro usuario con el ID %s.\n", nuevoID);
        }
        else
        {
            break;
        }
    } while (1);

    destino = fopen(ARCHIVO_TEMP, "w");
    if (destino == NULL)
    {
        printf("ERROR: No se pudo crear el archivo temporal.\n");
        fclose(origen);
        return;
    }

    while (fgets(linea, sizeof(linea), origen) != NULL)
    {
        if (parsearLinea(linea, &e))
        {
            if (strcmp(e.id, idActual) == 0)
            {
                strcpy(e.id, nuevoID);
                encontrado = 1;
            }
            guardarEstudianteLinea(destino, &e);
        }
    }

    fclose(origen);
    fclose(destino);

    if (encontrado)
    {
        if (remove(ARCHIVO) != 0 || rename(ARCHIVO_TEMP, ARCHIVO) != 0)
        {
            printf("ERROR: No se pudo actualizar el archivo original.\n");
            return;
        }
        printf("ID actualizado correctamente de %s a %s.\n", idActual, nuevoID);
    }
    else
    {
        remove(ARCHIVO_TEMP);
        printf("No se realizaron cambios.\n");
    }
}

void borrarEstudiante(void)
{
    char idBorrar[10];
    FILE *origen, *destino;
    char linea[512];
    Estudiante e;
    int encontrado = 0;
    char confirmar;

    printf("\n========================================\n");
    printf("        BORRAR ID DE USUARIO\n");
    printf("========================================\n");

    origen = fopen(ARCHIVO, "r");
    if (origen == NULL)
    {
        printf("No existe el archivo de registros para borrar.\n");
        return;
    }

    solicitarIDValido("Ingrese el ID del usuario a borrar (Ej. L00007077): ", idBorrar);

    while (fgets(linea, sizeof(linea), origen) != NULL)
    {
        if (parsearLinea(linea, &e) && strcmp(e.id, idBorrar) == 0)
        {
            encontrado = 1;
            printf("\nUsuario encontrado:\n");
            printf("ID      : %s\n", e.id);
            printf("Nombre  : %s %s\n", e.nombres, e.apellidos);
            printf("Correo  : %s\n", e.correo);
            break;
        }
    }

    if (!encontrado)
    {
        printf("No se encontro ningun usuario con el ID %s.\n", idBorrar);
        fclose(origen);
        return;
    }

    printf("\nEsta seguro de borrar este registro? (S/N): ");
    scanf(" %c", &confirmar);
    limpiarBuffer();

    if (confirmar != 'S' && confirmar != 's')
    {
        printf("Operacion cancelada.\n");
        fclose(origen);
        return;
    }

    rewind(origen);
    destino = fopen(ARCHIVO_TEMP, "w");
    if (destino == NULL)
    {
        printf("ERROR: No se pudo crear el archivo temporal.\n");
        fclose(origen);
        return;
    }

    while (fgets(linea, sizeof(linea), origen) != NULL)
    {
        if (parsearLinea(linea, &e))
        {
            if (strcmp(e.id, idBorrar) != 0)
            {
                guardarEstudianteLinea(destino, &e);
            }
        }
    }

    fclose(origen);
    fclose(destino);

    if (remove(ARCHIVO) != 0 || rename(ARCHIVO_TEMP, ARCHIVO) != 0)
    {
        printf("ERROR: No se pudo actualizar el archivo original.\n");
        return;
    }

    printf("Usuario con ID %s borrado correctamente.\n", idBorrar);
}
