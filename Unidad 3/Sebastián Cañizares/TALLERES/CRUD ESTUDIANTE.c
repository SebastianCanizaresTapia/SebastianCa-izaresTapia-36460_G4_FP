// TALLER 1 UNIDAD 3 - CAPETA SCRUD DE ESTUDIANTES
//NOMBRE:Sebastián Cañizares
//NRC: 36460
//ENUNCIADO: Construir paso a paso un programa en C que registre estudiantes de la ESPE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#ifdef _WIN32
    #include <direct.h>
    #define CREAR_DIR(ruta) _mkdir(ruta)
#else
    #include <sys/stat.h>
    #define CREAR_DIR(ruta) mkdir(ruta, 0777)
#endif
#define CARPETA          "ESTUDIANTE_CRUD"
#define ARCHIVO          "ESTUDIANTE_CRUD/ESTUDIANTE CRUD.txt"
#define DOMINIO_ESPE     "@espe.edu.ec"

#define LONGITUD_ID      9
#define TAM_ID           10
#define TAM_NOMBRE       50
#define TAM_CORREO       80
#define TAM_ESTADO       15

#define NOTA_MIN         0.0f
#define NOTA_MAX         20.0f
#define UMBRAL_APROBADO  14.0f

//Requisito Funcional 01: creacion de la Estructura Estudiante//

typedef struct
{
    char id[TAM_ID];
    char apellidos[TAM_NOMBRE];
    char nombres[TAM_NOMBRE];
    char correo[TAM_CORREO];
    float notaP1;
    float notaP2;
    float notaP3;
    float promedio;
    char estado[TAM_ESTADO];
} Estudiante;
void limpiarBuffer(void);
void leerCadenaNoVacia(const char *mensaje, char *destino, size_t tamano);
int crearCarpeta(void);
int validarID(char *id);
int validarCorreo(const char *correo);
float ingresarNota(const char *mensaje);
void calcularPromedio(Estudiante *e);
int guardarEstudiante(const Estudiante *e);
void registrarEstudiante(void);

int main(void)
{
    char continuar;

    // Requisito Funcional 07: se asegurar que la carpeta exista antes de iniciar registros //
    if (!crearCarpeta())
    {
        printf("ERROR CRITICO: No se pudo crear ni acceder a la carpeta '%s'.\n", CARPETA);
        return EXIT_FAILURE;
    }

    do
    {
        registrarEstudiante();

        printf("\nDesea registrar otro estudiante? (S/N): ");
        if (scanf(" %c", &continuar) != 1)
        {
            continuar = 'N';
        }
        limpiarBuffer();

    } while (continuar == 'S' || continuar == 's');

    printf("\nFin del programa.\n");
    return EXIT_SUCCESS;
}

void limpiarBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}

void leerCadenaNoVacia(const char *mensaje, char *destino, size_t tamano)
{
    int valido = 0;

    do
    {
        printf("%s", mensaje);
        if (fgets(destino, (int)tamano, stdin) == NULL)
        {
            destino[0] = '\0';
            continue;
        }

        size_t len = strlen(destino);
        if (len > 0 && destino[len - 1] == '\n')
        {
            destino[len - 1] = '\0';
            len--;
        }
        else
        {
            //limpia lo que sobró en stdin //
            limpiarBuffer();
        }

        if (len == 0)
        {
            printf("ERROR: El campo no puede quedar vacio.\n");
        }
        else
        {
            valido = 1;
        }
    } while (!valido);
}

//Requisito Funcional 07: Crear carpeta ESTUDIANTE_CRUD//

int crearCarpeta(void)
{
    if (CREAR_DIR(CARPETA) == 0)
    {
        return 1; // Condicion de creacion de la carpeta //
    }
    if (errno == EEXIST)
    {
        return 1; // La condicion de que la carpeta ya existía previamente //
    }
    return 0;
}

//RF02: Validar ID (exactamente 9 caracteres: L + 8 dígitos)//

int validarID(char *id)
{
    if (id == NULL || strlen(id) != LONGITUD_ID)
    {
        return 0;
    }

    if (id[0] != 'L' && id[0] != 'l')
    {
        return 0;
    }

    for (int i = 1; i < LONGITUD_ID; i++)
    {
        if (!isdigit((unsigned char)id[i]))
        {
            return 0;
        }
    }

    /* Normaliza la 'l' minúscula a 'L' mayúscula */
    id[0] = 'L';
    return 1;
}

//Requisito Funcional 04: Validacion del correo institucional //
int validarCorreo(const char *correo)
{
    if (correo == NULL)
    {
        return 0;
    }

    //Para la validación un correo válido no debe tener espacios //
    if (strchr(correo, ' ') != NULL)
    {
        return 0;
    }

    size_t lenCorreo = strlen(correo);
    size_t lenDominio = strlen(DOMINIO_ESPE);
    if (lenCorreo <= lenDominio)
    {
        return 0;
    }

    return strcmp(correo + lenCorreo - lenDominio, DOMINIO_ESPE) == 0;
}

//RF05: Ingresar notas P1, P2 y P3 una por una (0 a 20)//
float ingresarNota(const char *mensaje)
{
    float nota = 0.0f;
    int lecturaValida = 0;

    do
    {
        printf("%s", mensaje);
        lecturaValida = (scanf("%f", &nota) == 1);
        limpiarBuffer();

        if (!lecturaValida)
        {
            printf("ERROR: Debe ingresar un valor numerico valido.\n");
        }
        else if (nota < NOTA_MIN || nota > NOTA_MAX)
        {
            printf("ERROR: La nota debe estar entre %.0f y %.0f.\n", NOTA_MIN, NOTA_MAX);
            lecturaValida = 0;
        }
    } while (!lecturaValida);

    return nota;
}

//Requisito Funcional 06: Calcula el promedio y determinar estado//

void calcularPromedio(Estudiante *e)
{
    if (e == NULL)
    {
        return;
    }

    e->promedio = (e->notaP1 + e->notaP2 + e->notaP3) / 3.0f;

    if (e->promedio >= UMBRAL_APROBADO)
    {
        strcpy(e->estado, "APROBADO");
    }
    else
    {
        strcpy(e->estado, "NO APROBADO");
    }
}

//RF07 y RF08: Abrir, crear archivo y adicionar registros sin borrar previos//
int guardarEstudiante(const Estudiante *e)
{
    if (e == NULL)
    {
        return 0;
    }
    FILE *archivo = fopen(ARCHIVO, "a");
    if (archivo == NULL)
    {
        printf("ERROR: No se pudo abrir el archivo '%s'.\n", ARCHIVO);
        return 0;
    }

    int escrito = fprintf(archivo,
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

    fclose(archivo);
    return (escrito > 0);
}

void registrarEstudiante(void)
{
    Estudiante e;
    char bufferID[32]; // Buffer amplio para detectar si el usuario ingresa >9 caracteres //
    int idValido = 0;
    int correoValido = 0;

    printf("\n========================================\n");
    printf("      REGISTRO DE ESTUDIANTE ESPE\n");
    printf("========================================\n");


    do
    {
        leerCadenaNoVacia("Ingrese ID (Ej. L00007077): ", bufferID, sizeof(bufferID));
        idValido = validarID(bufferID);
        if (!idValido)
        {
            printf("ERROR: El ID debe tener exactamente 9 caracteres (L + 8 digitos).\n");
        }
    } while (!idValido);
    strcpy(e.id, bufferID);

    leerCadenaNoVacia("Ingrese apellidos: ", e.apellidos, sizeof(e.apellidos));
    leerCadenaNoVacia("Ingrese nombres: ", e.nombres, sizeof(e.nombres));

    // Requisito Funcional 04: Ingreso y validación de correo institucional //
    do
    {
        leerCadenaNoVacia("Ingrese correo institucional: ", e.correo, sizeof(e.correo));
        correoValido = validarCorreo(e.correo);
        if (!correoValido)
        {
            printf("ERROR: El correo debe terminar en %s y no tener espacios.\n", DOMINIO_ESPE);
        }
    } while (!correoValido);

    e.notaP1 = ingresarNota("Ingrese Nota P1 (0-20): ");
    e.notaP2 = ingresarNota("Ingrese Nota P2 (0-20): ");
    e.notaP3 = ingresarNota("Ingrese Nota P3 (0-20): ");
    calcularPromedio(&e);

    printf("\n--- Resumen del Estudiante ---\n");
    printf("Promedio: %.2f\n", e.promedio);
    printf("Estado  : %s\n", e.estado);

    if (guardarEstudiante(&e))
    {
        printf("Registro guardado correctamente en '%s'.\n", ARCHIVO);
    }
    else
    {
        printf("ERROR: No se pudo guardar el registro.\n");
    }
}
