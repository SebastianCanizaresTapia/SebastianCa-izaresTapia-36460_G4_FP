//TALLER: ESTRUCTURAS Y FUNCIONES PARA ARCHIVOS
// Nombre: Samanta Simba
//NRC: 36460
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#ifdef _WIN32
 #include <direct.h>
 #define CREAR_DIR(d) _mkdir(d)
#else
 #include <sys/stat.h>
 #define CREAR_DIR(d) mkdir(d, 0777)
#endif
#define CARPETA "ESTUDIANTE_CRUD"
#define ARCHIVO "ESTUDIANTE_CRUD/ESTUDIANTE CRUD.txt"
/* RF01: estructura Estudiante */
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
void leerLinea(char texto[], int tam);
int validarID(char id[]);
int validarCorreo(char correo[]);
float ingresarNota(char mensaje[]);
void calcularPromedio(Estudiante *e);
void registrarEstudiante(void);
int main()
{
 char opcion[10];
 crearCarpeta();
 do
 {
 registrarEstudiante();
 printf("\nDesea registrar otro estudiante? (S/N): ");
 leerLinea(opcion, sizeof(opcion));
 } while (opcion[0] == 'S' || opcion[0] == 's');
 printf("\nFin del programa.\n");
 return 0;
}
/* RF07: crear la carpeta */
void crearCarpeta(void)
{
 CREAR_DIR(CARPETA);
}
/* Lee una linea completa, quita el ENTER y descarta lo que sobre */
void leerLinea(char texto[], int tam)
{
 int c;
 if (fgets(texto, tam, stdin) == NULL)
 {
 texto[0] = '\0';
 return;
 }
 if (strchr(texto, '\n') == NULL) /* la linea era mas larga que el arreglo */
 {
 while ((c = getchar()) != '\n' && c != EOF)
 {
 }
 }
 else
 {
 texto[strcspn(texto, "\n")] = '\0';
 }
}
/* RF02: ID = L + 8 digitos (9 caracteres) */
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
/* RF04: el correo debe terminar en @espe.edu.ec */
int validarCorreo(char correo[])
{
 char dominio[] = "@espe.edu.ec";
 int lc = strlen(correo);
 int ld = strlen(dominio);
 if (lc <= ld)
 return 0;
 return strcmp(correo + lc - ld, dominio) == 0;
}
/* RF05: pide una nota y la valida entre 0 y 20 (tambien rechaza letras) */
float ingresarNota(char mensaje[])
{
 char linea[30];
 char *fin;
 float nota;
 int valida;
 do
 {
 printf("%s", mensaje);
 leerLinea(linea, sizeof(linea));
 nota = strtof(linea, &fin);
 valida = (fin != linea && *fin == '\0' && nota >= 0 && nota <= 20);
 if (!valida)
 printf("ERROR: La nota debe ser un numero entre 0 y 20.\n");
 } while (!valida);
 return nota;
}
/* RF06: promedio y estado (umbral 14) */
void calcularPromedio(Estudiante *e)
{
 e->promedio = (e->notaP1 + e->notaP2 + e->notaP3) / 3.0;
 if (e->promedio >= 14)
 strcpy(e->estado, "APROBADO");
 else
 strcpy(e->estado, "NO APROBADO");
}
void registrarEstudiante(void)
{
 FILE *archivo;
 Estudiante e;
 printf("\n========================================\n");
 printf(" REGISTRO DE ESTUDIANTE ESPE\n");
 printf("========================================\n");
 /* RF02 */
 do
 {
 printf("Ingrese ID (Ej. L00007077): ");
 leerLinea(e.id, sizeof(e.id));
 if (!validarID(e.id))
 printf("ERROR: El ID debe ser L + 8 digitos (9 caracteres).\n");
 } while (!validarID(e.id));
 /* RF03 */
 printf("Ingrese apellidos: ");
 leerLinea(e.apellidos, sizeof(e.apellidos));
 printf("Ingrese nombres: ");
 leerLinea(e.nombres, sizeof(e.nombres));
 /* RF04 */
 do
 {
 printf("Ingrese correo institucional: ");
 leerLinea(e.correo, sizeof(e.correo));
 if (!validarCorreo(e.correo))
 printf("ERROR: El correo debe terminar en @espe.edu.ec\n");
 } while (!validarCorreo(e.correo));
 /* RF05 */
 e.notaP1 = ingresarNota("Ingrese Nota P1: ");
 e.notaP2 = ingresarNota("Ingrese Nota P2: ");
 e.notaP3 = ingresarNota("Ingrese Nota P3: ");
 /* RF06 */
 calcularPromedio(&e);
 printf("\nPromedio: %.2f\n", e.promedio);
 printf("Estado : %s\n", e.estado);
 /* RF07 y RF08: modo "a" agrega al final sin borrar lo anterior */
 archivo = fopen(ARCHIVO, "a");
 if (archivo == NULL)
 {
 printf("ERROR: No se pudo abrir el archivo.\n");
 return;
 }
 fprintf(archivo,
 "%s|%s|%s|%s|%.2f|%.2f|%.2f|%.2f|%s\n",
 e.id,
 e.apellidos,
 e.nombres,
 e.correo,
 e.notaP1,
 e.notaP2,
 e.notaP3,
 e.promedio,
 e.estado);
 fclose(archivo);
 printf("Registro guardado correctamente.\n");
}
