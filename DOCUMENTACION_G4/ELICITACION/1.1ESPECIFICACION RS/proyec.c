#include <stdio.h>
#include <stdlib.h>
#include <time.h>     // para guardar la fecha y hora de cada movimiento
#include <direct.h>   // para _mkdir (Windows)

#define CARPETA "Registro"
#define ARCHIVO "Registro/Registro.txt"

/* ---------- Prototipos ---------- */
void  crearCarpeta(void);
void  guardarMovimiento(char tipo[], char producto[], float monto, float saldo);
void  mostrarMenu(void);
float leerMonto(void);
int   quiereIngresar(void);
int   validarSaldo(float *saldo);
void  registrarCompra(float *saldo);
void  registrarVenta(float *saldo);
void  ingresarDinero(float *saldo);
void  mostrarSaldo(float saldo);

/* ---------- main: solo coordina ---------- */
int main() {
    float saldo;
    int opcion;

    crearCarpeta();

    printf("Cuanto dinero dispone por el momento?\n");
    scanf("%f", &saldo);
    system("pause");
    system("cls");

    /* Si no tiene dinero, se le ofrece ingresar. Si no quiere, termina el programa */
    if (validarSaldo(&saldo) == 0) {
        system("pause");
        system("cls");
        return 0;
    }

    /* Se guarda el saldo con el que empieza */
    guardarMovimiento("SALDO INICIAL", "-", saldo, saldo);

    printf("Que es lo que has hecho el dia de hoy?\n");

    do {
        mostrarMenu();
        scanf("%d", &opcion);
        mostrarSaldo(saldo);

        switch (opcion) {
            case 1: registrarCompra(&saldo); break;
            case 2: registrarVenta(&saldo);  break;
            case 3: ingresarDinero(&saldo);  break;
            case 4: mostrarSaldo(saldo);     break;
            case 5: printf("Adios\n");       break;
            default: printf("Elige una opcion valida porfa :c\n");
        }

        /* Si se quedo sin dinero, no avanza hasta ingresar o decidir salir */
        if (opcion != 5 && validarSaldo(&saldo) == 0) {
            opcion = 5;   /* no quiso ingresar: se termina el ciclo */
        }
    } while (opcion != 5);

    return 0;
}

/* ---------- Manejo de archivo ---------- */

void crearCarpeta(void) {
    _mkdir(CARPETA);   // si ya existe, no pasa nada
}

/* Agrega una linea al final del archivo:
   FECHA|TIPO|PRODUCTO|MONTO|SALDO */
void guardarMovimiento(char tipo[], char producto[], float monto, float saldo) {
    FILE *archivo;
    time_t ahora = time(NULL);
    struct tm *t = localtime(&ahora);
    char fecha[30];

    strftime(fecha, sizeof(fecha), "%d/%m/%Y %H:%M:%S", t);

    archivo = fopen(ARCHIVO, "a");
    if (archivo == NULL) {
        printf("ERROR: No se pudo abrir el archivo.\n");
        return;
    }

    fprintf(archivo, "%s|%s|%s|%.2f|%.2f\n", fecha, tipo, producto, monto, saldo);
    fclose(archivo);
}

/* Devuelve 1 si el saldo quedo positivo y 0 si el usuario decidio no ingresar dinero.
   Recibe la DIRECCION del saldo porque puede modificarlo. */
int validarSaldo(float *saldo) {
    while (*saldo <= 0) {
        printf("Lo siento, debes tener algo de dinero para seguir con el programa\n");
        if (quiereIngresar() == 1) {
            ingresarDinero(saldo);   /* saldo ya es una direccion: sin & */
        } else {
            return 0;
        }
    }
    mostrarSaldo(*saldo);

    return 1;
}

/* ---------- Funciones ---------- */

void mostrarMenu(void) {
    printf("\nELIGE UNA OPCION\n");
    printf("1: He comprado....\n");
    printf("2: He vendido.....\n");
    printf("3: Quiero ingresar dinero\n");
    printf("4: Cuanto dinero tengo por el momento?\n");
    printf("5: Salir\n\n");
}

/* Lee un monto y repite mientras no sea mayor que 0 */
float leerMonto(void) {
    float monto;
    do {
        scanf("%f", &monto);
        if (monto <= 0) {
            printf("El monto debe ser mayor que 0. Intenta de nuevo: ");
        }
    } while (monto <= 0);
    return monto;
}

/* Devuelve 1 si el usuario quiere ingresar dinero y 0 si no */
int quiereIngresar(void) {
    int opcion;
    printf("Quieres ingresar dinero?\n");
    printf("1: Si\n2: No\n");
    scanf("%d", &opcion);
    system("pause");
    system("cls");
    return opcion == 1;
}

/* Recibe la DIRECCION del saldo para poder modificarlo */
void registrarCompra(float *saldo) {
    char producto[50];
    float gasto;

    printf("Que has comprado?\n");
    scanf(" %49[^\n]", producto);
    printf("Cuanto te costo %s?\n", producto);
    gasto = leerMonto();

    if (*saldo - gasto > 0) {
        *saldo = *saldo - gasto;
        guardarMovimiento("COMPRA", producto, gasto, *saldo);   // se guarda
        printf("Compra registrada correctamente.\n");
        system("pause");
        system("cls");
    } else {
        printf("Su saldo sigue siendo el mismo al no tener los fondos necesarios para realizar su compra\n");
    }
}

void registrarVenta(float *saldo) {
    char producto[50];
    float ingreso;

    printf("Que has vendido?\n");
    scanf(" %49[^\n]", producto);
    printf("A cuanto has vendido %s?\n", producto);
    ingreso = leerMonto();
    *saldo = *saldo + ingreso;

    guardarMovimiento("VENTA", producto, ingreso, *saldo);      // se guarda
    printf("Venta registrada correctamente.\n");

    system("pause");
    system("cls");
    mostrarSaldo(*saldo);
}

void ingresarDinero(float *saldo) {
    float monto;

    printf("Cuanto dinero quieres ingresar?\n");
    monto = leerMonto();
    *saldo = *saldo + monto;

    guardarMovimiento("INGRESO", "-", monto, *saldo);           // se guarda
    mostrarSaldo(*saldo);

    system("pause");
    system("cls");
}

/* Solo muestra el saldo: no lo modifica, asi que basta una copia */
void mostrarSaldo(float saldo) {
    printf("Tu saldo actual es de %.2f\n", saldo);
}
