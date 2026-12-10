#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>     // Permite obtener fecha y hora actual del sistema
#include <direct.h>   // Permite usar _mkdir para crear carpetas en Windows

#define CARPETA "Registro"
#define ARCHIVO "Registro/Registro.txt"
#define ARCHIVO_TEMP "Registro/temp.txt"

/* Estructura que representa un movimiento de dinero (compra, venta, ingreso o saldo inicial) */
typedef struct {
    char fecha[30];     // Formato dd/mm/aaaa hh:mm:ss
    char tipo[20];      // SALDO INICIAL, COMPRA, VENTA o INGRESO
    char producto[50];  // Nombre del producto o "-" si no aplica
    float monto;        // Valor del movimiento
    float saldo;        // Saldo acumulado despues del movimiento
} Movimiento;

/* ---------- Prototipos de funciones ---------- */
void  crearCarpeta(void);
void  limpiarBuffer(void);
void  obtenerFechaHora(char destino[], int tam);
int   parsearLineaMovimiento(char linea[], Movimiento *m);
void  guardarMovimiento(Movimiento m);
void  listarMovimientos(void);
void  buscarMovimiento(void);
void  actualizarMovimiento(void);
void  eliminarMovimiento(void);
void  mostrarMenu(void);
float leerMonto(void);
int   quiereIngresar(void);
int   validarSaldo(float *saldo);
void  registrarCompra(float *saldo);
void  registrarVenta(float *saldo);
void  ingresarDinero(float *saldo);
void  mostrarSaldo(float saldo);

/* ---------- main: coordina el flujo general ---------- */
int main(void) {
    float saldo=0.0f;//Inicia en cero
    int opcion;
    Movimiento inicial;

    crearCarpeta(); // Crea la carpeta Registro si aun no existe

    printf("Que es lo que has hecho el dia de hoy?\n");

    do {
        mostrarMenu();
        scanf("%d", &opcion);
        limpiarBuffer();


        /* Menu CRUD + consultas y operaciones de dinero */
        switch (opcion) {
            case 1: registrarCompra(&saldo);    break; // Registrar compra (Create)
            case 2: registrarVenta(&saldo);     break; // Registrar venta (Create)
            case 3: ingresarDinero(&saldo);     break; // Registrar ingreso (Create)
            case 4: listarMovimientos();        break; // Listar historial (Read)
            case 5: buscarMovimiento();         break; // Buscar por producto/tipo (Read)
            case 6: actualizarMovimiento();     break; // Editar un movimiento (Update)
            case 7: eliminarMovimiento();       break; // Borrar un movimiento (Delete)
            case 8: mostrarSaldo(saldo);
                    system("pause");
                    system("cls");
            break; // Consultar saldo actual
            case 9: printf("Adios\n");          break; // Salir del programa
            default: printf("Elige una opcion valida porfa :c\n");
              system("pause");
              system("cls");
        }

        /* Si el saldo quedo en 0 o negativo, pregunta si desea ingresar mas dinero */
        if (opcion != 9 && validarSaldo(&saldo) == 0) {
            opcion = 9;
        }
    } while (opcion != 9);

    return 0;
}

/* ---------- Manejo de carpeta y archivo ---------- */

/* Crea la carpeta de registros; si ya existe, _mkdir no borra nada */
void crearCarpeta(void) {
    _mkdir(CARPETA);
}

/* Descarta caracteres sobrantes en stdin hasta encontrar '\n' o EOF */
void limpiarBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

/* Escribe en 'destino' la fecha y hora actuales formateadas */
void obtenerFechaHora(char destino[], int tam) {
    time_t ahora = time(NULL);
    struct tm *t = localtime(&ahora);
    strftime(destino, tam, "%d/%m/%Y %H:%M:%S", t);
}

/* Convierte una linea con formato FECHA|TIPO|PRODUCTO|MONTO|SALDO a struct Movimiento.
   Devuelve 1 si se pudo leer correctamente y 0 si la linea esta vacia o corrupta. */
int parsearLineaMovimiento(char linea[], Movimiento *m) {
    char *campo;

    linea[strcspn(linea, "\r\n")] = '\0'; // Quita saltos de linea Windows/Unix
    if (strlen(linea) == 0) {
        return 0;
    }

    campo = strtok(linea, "|");
    if (campo == NULL) return 0;
    strncpy(m->fecha, campo, sizeof(m->fecha) - 1);
    m->fecha[sizeof(m->fecha) - 1] = '\0';

    campo = strtok(NULL, "|");
    if (campo == NULL) return 0;
    strncpy(m->tipo, campo, sizeof(m->tipo) - 1);
    m->tipo[sizeof(m->tipo) - 1] = '\0';

    campo = strtok(NULL, "|");
    if (campo == NULL) return 0;
    strncpy(m->producto, campo, sizeof(m->producto) - 1);
    m->producto[sizeof(m->producto) - 1] = '\0';

    campo = strtok(NULL, "|");
    if (campo == NULL) return 0;
    m->monto = (float)atof(campo);

    campo = strtok(NULL, "|");
    if (campo == NULL) return 0;
    m->saldo = (float)atof(campo);

    return 1;
}

/* Anade un movimiento al final de Registro.txt sin borrar los anteriores */
void guardarMovimiento(Movimiento m) {
    FILE *archivo = fopen(ARCHIVO, "a");
    if (archivo == NULL) {
        printf("ERROR: No se pudo abrir el archivo.\n");
        return;
    }

    fprintf(archivo, "%s|%s|%s|%.2f|%.2f\n",
            m.fecha, m.tipo, m.producto, m.monto, m.saldo);
    fclose(archivo);
}

/* ---------- Funciones CRUD sobre el archivo ---------- */

/* Muestra todos los movimientos guardados numerados del 1 en adelante */
void listarMovimientos(void) {
    FILE *archivo = fopen(ARCHIVO, "r");
    char linea[256];
    Movimiento m;
    int num = 0;

    if (archivo == NULL) {
        printf("No existe un historial registrado todavia.\n");
        system("pause");
        system("cls");
        return;
    }

    printf("\n================ HISTORIAL DE MOVIMIENTOS ================\n");
    while (fgets(linea, sizeof(linea), archivo) != NULL) {
        if (parsearLineaMovimiento(linea, &m)) {
            num++;
            printf("%d. [%s] %-13s | Prod: %-18s | Monto: %8.2f | Saldo: %8.2f\n",
                   num, m.fecha, m.tipo, m.producto, m.monto, m.saldo);
        }
    }

    if (num == 0) {
        printf("El archivo esta vacio.\n");
    }
    printf("==========================================================\n");

    fclose(archivo);
    system("pause");
    system("cls");
}

/* Busca movimientos cuyo producto o tipo contenga el texto ingresado */
void buscarMovimiento(void) {
    FILE *archivo = fopen(ARCHIVO, "r");
    char linea[256];
    char termino[50];
    Movimiento m;
    int num = 0;
    int encontrados = 0;

    if (archivo == NULL) {
        printf("No hay registros para buscar.\n");
        system("pause");
        system("cls");
        return;
    }

    printf("Ingresa producto o tipo a buscar (ej. pan, COMPRA, VENTA): ");
    fgets(termino, sizeof(termino), stdin);
    termino[strcspn(termino, "\n")] = '\0';

    printf("\n--- Resultados de busqueda ---\n");
    while (fgets(linea, sizeof(linea), archivo) != NULL) {
        if (parsearLineaMovimiento(linea, &m)) {
            num++;
            /* strstr busca si 'termino' aparece dentro de producto o tipo */
            if (strstr(m.producto, termino) != NULL || strstr(m.tipo, termino) != NULL) {
                printf("Registro #%d -> [%s] %s | Prod: %s | Monto: %.2f | Saldo: %.2f\n",
                       num, m.fecha, m.tipo, m.producto, m.monto, m.saldo);
                encontrados++;
            }
        }
    }

    if (encontrados == 0) {
        printf("No se encontraron coincidencias con \"%s\".\n", termino);
    }

    fclose(archivo);
    system("pause");
    system("cls");
}

/* Modifica el producto y/o monto de un registro elegido por su numero de linea */
void actualizarMovimiento(void) {
    FILE *archivo = fopen(ARCHIVO, "r");
    FILE *temp;
    char linea[256];
    Movimiento m;
    int objetivo, actual = 0, actualizado = 0;

    if (archivo == NULL) {
        printf("No hay registros para actualizar.\n");
        system("pause");
        system("cls");
        return;
    }

    temp = fopen(ARCHIVO_TEMP, "w");
    if (temp == NULL) {
        printf("ERROR: No se pudo crear el archivo temporal.\n");
        fclose(archivo);
        return;
    }

    printf("Ingresa el numero de registro a actualizar (puedes verlo en la opcion 4): ");
    scanf("%d", &objetivo);
    limpiarBuffer();

    while (fgets(linea, sizeof(linea), archivo) != NULL) {
        if (parsearLineaMovimiento(linea, &m)) {
            actual++;
            if (actual == objetivo) {
                printf("Editando registro #%d (%s - %s)\n", actual, m.tipo, m.producto);
                printf("Nuevo producto o detalle (actual: %s): ", m.producto);
                fgets(m.producto, sizeof(m.producto), stdin);
                m.producto[strcspn(m.producto, "\n")] = '\0';

                printf("Nuevo monto (actual: %.2f): ", m.monto);
                m.monto = leerMonto();

                obtenerFechaHora(m.fecha, sizeof(m.fecha)); // Actualiza marca de hora
                actualizado = 1;
            }
            fprintf(temp, "%s|%s|%s|%.2f|%.2f\n",
                    m.fecha, m.tipo, m.producto, m.monto, m.saldo);
        }
    }

    fclose(archivo);
    fclose(temp);

    /* Reemplaza el archivo original por el archivo temporal actualizado */
    remove(ARCHIVO);
    rename(ARCHIVO_TEMP, ARCHIVO);

    if (actualizado) {
        printf("Registro #%d actualizado correctamente.\n", objetivo);
    } else {
        printf("No existe un registro con el numero %d.\n", objetivo);
    }

    system("pause");
    system("cls");
}

/* Elimina un registro elegido por su numero copiando el resto a un archivo temporal */
void eliminarMovimiento(void) {
    FILE *archivo = fopen(ARCHIVO, "r");
    FILE *temp;
    char linea[256];
    Movimiento m;
    int objetivo, actual = 0, eliminado = 0;

    if (archivo == NULL) {
        printf("No hay registros para eliminar.\n");
        system("pause");
        system("cls");
        return;
    }

    temp = fopen(ARCHIVO_TEMP, "w");
    if (temp == NULL) {
        printf("ERROR: No se pudo crear el archivo temporal.\n");
        fclose(archivo);
        return;
    }

    printf("Ingresa el numero de registro a eliminar (puedes verlo en la opcion 4): ");
    scanf("%d", &objetivo);
    limpiarBuffer();

    while (fgets(linea, sizeof(linea), archivo) != NULL) {
        if (parsearLineaMovimiento(linea, &m)) {
            actual++;
            if (actual == objetivo) {
                eliminado = 1; // Se omite escribir este registro en temp
                continue;
            }
            fprintf(temp, "%s|%s|%s|%.2f|%.2f\n",
                    m.fecha, m.tipo, m.producto, m.monto, m.saldo);
        }
    }

    fclose(archivo);
    fclose(temp);

    /* Reemplaza el archivo original por el temporal sin el registro eliminado */
    remove(ARCHIVO);
    rename(ARCHIVO_TEMP, ARCHIVO);

    if (eliminado) {
        printf("Registro #%d eliminado correctamente.\n", objetivo);
    } else {
        printf("No existe un registro con el numero %d.\n", objetivo);
    }

    system("pause");
    system("cls");
}

/* ---------- Funciones del programa ---------- */

/* Verifica que haya dinero disponible; si no, ofrece ingresar o salir */
int validarSaldo(float *saldo) {
    while (*saldo <= 0) {
        printf("Lo siento, debes tener algo de dinero para seguir con el programa\n");
        if (quiereIngresar() == 1) {
            ingresarDinero(saldo);
        } else {
            return 0;
        }
    }
    mostrarSaldo(*saldo);
    return 1;
}

/* Imprime las opciones disponibles en consola */
void mostrarMenu(void) {
    printf("\n================ MENU DE MOVIMIENTOS ================\n");
    printf("1: He comprado.... (Registrar compra)\n");
    printf("2: He vendido..... (Registrar venta)\n");
    printf("3: Quiero ingresar dinero\n");
    printf("4: Listar movimientos registrados\n");
    printf("5: Buscar movimiento\n");
    printf("6: Actualizar movimiento\n");
    printf("7: Eliminar movimiento\n");
    printf("8: Cuanto dinero tengo por el momento?\n");
    printf("9: Salir\n");
    printf("======================================================\n\n");
}

/* Solicita un numero positivo repitiendo si el usuario ingresa <= 0 */
float leerMonto(void) {
    float monto;
    do {
        scanf("%f", &monto);
        limpiarBuffer();
        if (monto <= 0) {
            printf("El monto debe ser mayor que 0. Intenta de nuevo: ");
        }
    } while (monto <= 0);
    return monto;
}

/* Pregunta al usuario si desea ingresar dinero (1 = Si, 0 = No) */
int quiereIngresar(void) {
    int opcion;
    printf("Quieres ingresar dinero?\n");
    printf("1: Si\n2: No\n");
    scanf("%d", &opcion);
    limpiarBuffer();
    system("pause");
    system("cls");
    return opcion == 1;
}

/* Descuenta una compra del saldo si alcanza y la guarda en el archivo */
void registrarCompra(float *saldo) {
    Movimiento m;
    float gasto;

    printf("Que has comprado?\n");
    fgets(m.producto, sizeof(m.producto), stdin);
    m.producto[strcspn(m.producto, "\n")] = '\0';

    printf("Cuanto te costo %s?\n", m.producto);
    gasto = leerMonto();

    if (*saldo - gasto >= 0) {
        *saldo = *saldo - gasto;
        obtenerFechaHora(m.fecha, sizeof(m.fecha));
        strcpy(m.tipo, "COMPRA");
        m.monto = gasto;
        m.saldo = *saldo;
        guardarMovimiento(m);

        printf("Compra registrada correctamente.\n");
        system("pause");
        system("cls");
    } else {
        printf("Su saldo sigue siendo el mismo al no tener los fondos necesarios para realizar su compra\n");
    }
}

/* Suma una venta al saldo y la guarda en el archivo */
void registrarVenta(float *saldo) {
    Movimiento m;
    float ingreso;

    printf("Que has vendido?\n");
    fgets(m.producto, sizeof(m.producto), stdin);
    m.producto[strcspn(m.producto, "\n")] = '\0';

    printf("A cuanto has vendido %s?\n", m.producto);
    ingreso = leerMonto();

    *saldo = *saldo + ingreso;
    obtenerFechaHora(m.fecha, sizeof(m.fecha));
    strcpy(m.tipo, "VENTA");
    m.monto = ingreso;
    m.saldo = *saldo;
    guardarMovimiento(m);

    printf("Venta registrada correctamente.\n");
    system("pause");
    system("cls");
    mostrarSaldo(*saldo);
}

/* Suma un ingreso de dinero al saldo y lo guarda en el archivo */
void ingresarDinero(float *saldo) {
    Movimiento m;
    float monto;

    printf("Cuanto dinero quieres ingresar?\n");
    monto = leerMonto();

    *saldo = *saldo + monto;
    obtenerFechaHora(m.fecha, sizeof(m.fecha));
    strcpy(m.tipo, "INGRESO");
    strcpy(m.producto, "-");
    m.monto = monto;
    m.saldo = *saldo;
    guardarMovimiento(m);

    mostrarSaldo(*saldo);
    system("pause");
    system("cls");
}

/* Muestra en pantalla el saldo actual */
void mostrarSaldo(float saldo) {
    printf("Tu saldo actual es de %.2f\n", saldo);
}
