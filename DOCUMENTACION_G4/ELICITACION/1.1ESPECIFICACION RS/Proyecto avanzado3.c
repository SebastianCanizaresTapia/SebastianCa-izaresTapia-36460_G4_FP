//Grupo 4
//Integrantes: Jhostyn Paca, Samanata Simba, Sebastian Cañizares

#include <stdio.h>
#include <stdlib.h>

// ---------- Constantes ----------
#define MAX_LINEA     100              // largo maximo de una linea de numeros
#define MAX_PRODUCTO  50               // 49 letras + el '\0' final
#define MAX_CENTAVOS  100000000000LL   //1,000,000,000.00 : tope de saldo y de cada monto

// Resultados de parsearDinero
#define MONTO_OK         1
#define MONTO_FORMATO    0
#define MONTO_DECIMALES -1
#define MONTO_GRANDE    -2

/*
  El dinero se guarda en CENTAVOS con un entero (long long): 12.50 se guarda
  como 1250. Asi no hay errores de redondeo como los de float
  (por ejemplo 0.3 - 0.1 - 0.2 no daba exactamente 0).
*/

// ---------- Prototipos ----------
void      mostrarMenu(void);
int       quiereIngresar(void);
int       validarSaldo(long long *saldo);
void      registrarCompra(long long *saldo);
void      registrarVenta(long long *saldo);
void      ingresarDinero(long long *saldo);
void      mostrarSaldo(long long saldo);

long long leerMonto(int permitirCero);
int       leerEntero(long *valor);
void      leerProducto(char *producto);
int       leerLinea(char *buf, int tam);
int       parsearDinero(const char *texto, long long *centavos, int *negativo);
int       soloEspacios(const char *s);
void      recortar(char *s);
void      imprimirDinero(const char *etiqueta, long long centavos);
int       cabeEnSaldo(long long saldo, long long monto);
void      finEntrada(void);

// ---------- main ----------
int main() {
    long long saldo;
    long opcion;

    printf("|||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||\n");
    printf(" ------Bienvenido a nuestro programa de gastos e ingresos diarios------\n");
    printf(" ------Conrformado por:\n --------Jhostyn Paca\n --------Samanata Simba\n --------Sebastian Cañizares\n");

    printf("|||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||\n\n");

    system ("pause");
    system ("cls");

    printf("Cuanto dinero dispone por el momento?\n");
    saldo = leerMonto(1);                 /* el saldo inicial puede ser 0 */

    if (validarSaldo(&saldo) == 0) {
        return 0;
    }

    printf("\nQue es lo que has hecho el dia de hoy?\n");

    do {
        mostrarMenu();
        if (!leerEntero(&opcion)) {
            opcion = 0;                   /* no escribio un entero: cuenta como opcion no valida */
        }

        switch (opcion) {
            case 1:
                registrarCompra(&saldo);
                system ("pause");
                system ("cls");

                break;

            case 2:
                registrarVenta(&saldo);
                system ("pause");
                system ("cls");

                break;

            case 3:
                ingresarDinero(&saldo);
                system ("pause");
                system ("cls");

                break;

            case 4:
                mostrarSaldo(saldo);
                system ("pause");
                system ("cls");

                break;

            case 5:
                printf("Adios.\n");
                system ("pause");
                system ("cls");

                break;

            default:
                printf("Elige una opcion valida.\n");
                system ("pause");
                system ("cls");

        }

        if (opcion != 5 && validarSaldo(&saldo) == 0) {
            opcion = 5;
        }

    } while (opcion != 5);

    return 0;
}

// ---------- Logica del programa ----------

// Devuelve 1 si el saldo quedo positivo y 0 si el usuario decidio no ingresar dinero
int validarSaldo(long long *saldo) {
    while (*saldo <= 0) {
        printf("\nLo siento, debes tener dinero para continuar.\n");

        if (quiereIngresar()) {
            ingresarDinero(saldo);
        } else {
            printf("Adios.\n");
            return 0;
        }
    }

    return 1;
}

void mostrarMenu(void) {
    printf("\n===== MENU =====\n");
    printf("1. He comprado algo\n");
    printf("2. He vendido algo\n");
    printf("3. Ingresar dinero\n");
    printf("4. Mostrar saldo actual\n");
    printf("5. Salir\n");
    printf("Seleccione una opcion: ");
}

int quiereIngresar(void) {
    long opcion;

    do {
        printf("Quieres ingresar dinero?\n");
        printf("1. Si\n");
        printf("2. No\n");
        printf("Opcion: ");

        if (!leerEntero(&opcion)) {
            opcion = 0;
        }
        if (opcion != 1 && opcion != 2) {
            printf("Opcion no valida. Escribe 1 o 2.\n");
        }

    } while (opcion != 1 && opcion != 2);

    return opcion == 1;
}

void registrarCompra(long long *saldo) {
    char producto[MAX_PRODUCTO];
    long long gasto;

    printf("Que has comprado?\n");
    leerProducto(producto);

    printf("Cuanto te costo %s?\n", producto);
    gasto = leerMonto(0);

    if (gasto > *saldo) {
        printf("No tienes suficiente dinero para realizar esa compra.\n");
        imprimirDinero("Saldo disponible: ", *saldo);
        return;
    }

    *saldo -= gasto;

    printf("Compra registrada.\n");
    imprimirDinero("Saldo actual: ", *saldo);
}

void registrarVenta(long long *saldo) {
    char producto[MAX_PRODUCTO];
    long long ingreso;

    printf("Que has vendido?\n");
    leerProducto(producto);

    printf("A cuanto has vendido %s?\n", producto);
    ingreso = leerMonto(0);

    if (!cabeEnSaldo(*saldo, ingreso)) {
        printf("No se puede registrar: el saldo superaria el maximo permitido (1000000000.00).\n");
        imprimirDinero("Saldo actual: ", *saldo);
        return;
    }

    *saldo += ingreso;

    printf("Venta registrada.\n");
    imprimirDinero("Saldo actual: ", *saldo);
}

void ingresarDinero(long long *saldo) {
    long long monto;

    printf("Cuanto dinero quieres ingresar?\n");
    monto = leerMonto(0);

    if (!cabeEnSaldo(*saldo, monto)) {
        printf("No se puede ingresar: el saldo superaria el maximo permitido (1000000000.00).\n");
        imprimirDinero("Saldo actual: ", *saldo);
        return;
    }

    *saldo += monto;

    printf("Dinero ingresado correctamente.\n");
    imprimirDinero("Saldo actual: ", *saldo);
}

void mostrarSaldo(long long saldo) {
    imprimirDinero("Tu saldo actual es: ", saldo);
}

// ---------- Lectura segura de datos ----------

// Se termino la entrada (Ctrl+D / Ctrl+Z o archivo agotado): cerrar sin colgarse
void finEntrada(void) {
    printf("\nSe cerro la entrada de datos. Adios.\n");
    exit(0);
}

/*
  Lee UNA linea completa y quita el salto de linea (y el '\r' de Windows).
  Devuelve 0 si ya no hay mas entrada, 1 si todo bien y 2 si la linea era
  mas larga que el buffer (el resto se descarta para no contaminar la
  siguiente lectura).
*/
int leerLinea(char *buf, int tam) {
    int i = 0, c, resultado = 1;

    fflush(stdout);
    if (fgets(buf, tam, stdin) == NULL) {
        return 0;
    }

    while (buf[i] != '\0' && buf[i] != '\n') {
        i++;
    }

    if (buf[i] == '\n') {
        buf[i] = '\0';
    } else {
        while ((c = getchar()) != '\n' && c != EOF) {
            resultado = 2;
        }
    }

    if (i > 0 && buf[i - 1] == '\r') {
        buf[i - 1] = '\0';
    }
    return resultado;
}

// 1 si el texto solo tiene espacios, tabuladores o '\r' hasta el final
int soloEspacios(const char *s) {
    while (*s == ' ' || *s == '\t' || *s == '\r') {
        s++;
    }
    return *s == '\0';
}

// Quita los espacios del inicio y del final
void recortar(char *s) {
    int ini = 0, fin = 0, i;

    while (s[fin] != '\0') {
        fin++;
    }
    while (fin > 0 && (s[fin - 1] == ' ' || s[fin - 1] == '\t' || s[fin - 1] == '\r')) {
        fin--;
    }
    while (ini < fin && (s[ini] == ' ' || s[ini] == '\t')) {
        ini++;
    }
    for (i = 0; i < fin - ini; i++) {
        s[i] = s[ini + i];
    }
    s[fin - ini] = '\0';
}

// Lee un numero entero. Devuelve 1 si lo es y 0 si no (letras, decimales, vacio...)
int leerEntero(long *valor) {
    char linea[MAX_LINEA];
    char *fin;
    int estado;

    estado = leerLinea(linea, MAX_LINEA);
    if (estado == 0) {
        finEntrada();
    }
    if (estado == 2) {
        return 0;
    }

    *valor = strtol(linea, &fin, 10);
    return fin != linea && soloEspacios(fin);
}

// Lee el nombre de un producto (con espacios) y exige que no quede vacio
void leerProducto(char *producto) {
    while (1) {
        if (leerLinea(producto, MAX_PRODUCTO) == 0) {
            finEntrada();
        }
        recortar(producto);
        if (producto[0] != '\0') {
            return;
        }
        printf("El nombre no puede estar vacio. Intente nuevamente: ");
    }
}

/*
  Convierte un texto como "12.5" en centavos (1250), sin usar float.
  Devuelve MONTO_OK, MONTO_FORMATO (no es un numero), MONTO_DECIMALES
  (mas de 2 decimales) o MONTO_GRANDE (supera el maximo).
  En *negativo indica si el texto empezaba con '-'.
*/
int parsearDinero(const char *texto, long long *centavos, int *negativo) {
    long long entero = 0, fraccion = 0;
    int digitos = 0, decimales = 0;
    const char *t = texto;

    *negativo = 0;
    while (*t == ' ' || *t == '\t') {
        t++;
    }
    if (*t == '-') {
        *negativo = 1;
        t++;
    } else if (*t == '+') {
        t++;
    }

    while (*t >= '0' && *t <= '9') {
        entero = entero * 10 + (*t - '0');
        digitos++;
        t++;
        if (entero > 1000000000LL) {
            return MONTO_GRANDE;
        }
    }

    if (*t == '.') {
        t++;
        while (*t >= '0' && *t <= '9') {
            if (decimales == 2) {
                return MONTO_DECIMALES;
            }
            fraccion = fraccion * 10 + (*t - '0');
            decimales++;
            digitos++;
            t++;
        }
        if (decimales == 1) {
            fraccion *= 10;
        }
    }

    if (digitos == 0 || !soloEspacios(t)) {
        return MONTO_FORMATO;
    }

    *centavos = entero * 100 + fraccion;
    if (*centavos > MAX_CENTAVOS) {
        return MONTO_GRANDE;
    }
    return MONTO_OK;
}

/*
  Lee un monto en dinero y repite hasta que sea valido.
  permitirCero = 1 acepta 0 (saldo inicial); 0 exige un monto mayor que 0.
*/
long long leerMonto(int permitirCero) {
    char linea[MAX_LINEA];
    long long centavos = 0;
    int negativo = 0, resultado, estado;

    while (1) {
        estado = leerLinea(linea, MAX_LINEA);
        if (estado == 0) {
            finEntrada();
        }

        resultado = (estado == 2) ? MONTO_FORMATO : parsearDinero(linea, &centavos, &negativo);

        if (resultado == MONTO_FORMATO) {
            printf("Entrada no valida. Escribe un numero como 12.50 (con punto): ");
        } else if (resultado == MONTO_DECIMALES) {
            printf("Usa maximo 2 decimales. Intente nuevamente: ");
        } else if (resultado == MONTO_GRANDE) {
            printf("El monto es demasiado grande (maximo 1000000000.00). Intente nuevamente: ");
        } else if (negativo && permitirCero) {
            printf("El dinero no puede ser negativo. Intente nuevamente: ");
        } else if (negativo || (centavos == 0 && !permitirCero)) {
            printf("El monto debe ser mayor que 0. Intente nuevamente: ");
        } else {
            return centavos;
        }
    }
}

// ---------- Apoyo ----------

// 1 si sumar 'monto' al saldo no supera el maximo permitido
int cabeEnSaldo(long long saldo, long long monto) {
    return monto <= MAX_CENTAVOS - saldo;
}

/* Imprime "etiqueta" seguida del dinero con 2 decimales (12.50).
   Se convierte a long para imprimir: %lld no funciona en algunos compiladores
   antiguos de Windows, y los dolares (maximo 1000000000) caben en un long. */
void imprimirDinero(const char *etiqueta, long long centavos) {
    printf("%s%ld.%02ld\n", etiqueta, (long)(centavos / 100), (long)(centavos % 100));
}
