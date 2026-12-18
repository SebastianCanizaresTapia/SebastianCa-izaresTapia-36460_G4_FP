#include <stdio.h>
#include <string.h>

//definicion de las constantes
#define N 10
#define M 12


typedef struct{ //definicion de la estructura

    char GAMEOVER[N]; //arreglo con 10 espacios de caraceres
    char se_acabo[M]; //arreglo con 12 espacios de caracteres

} mensaje; //nombre de la estructura

typedef mensaje men; //Abreviatura de la estructura "mensaje"


void prn_cad(men*,int); //Prototipo de la funcion llamada "prn_cad" que acaptara a un puntero de "men"(la estructura) y un entero


void prn_cad(men*m, int n) //funcion prn_cad que utilizara a m como el puntero de el "men" y "n" como el entero
{
    int i=0;
    while(i<n){ //ciclo se repetira 10 veces
        printf("%c",m->GAMEOVER[i]);  //existe una variable "m" q sera el reemplazo de "fin" y solo tomara a GAMEOVER[i] y no a se_acabo[M]
        i++;
    }
    printf("\n");
    strcpy(m->se_acabo,"INSERT COIN"); // se_acabo[M] ya no sera igua a Fin, ahora se destruira y se le copiara "INSERT COIN" en se_acabo[M]
}


int main (){
    men fin = {"GAME OVER","Fin"}; // "men" es el tipo de dato y "fin" la variable que guardara a GAMEOVER[N] con "GAME OVER" y a se_acabo[M] con "Fin"
    int i;
    for(i=0;i<N;i++){
        prn_cad(&fin,i); //utilizara primero i=0 no imprimira nada, con i=1 imprimira la funcion el primer caracter de GAMEOVER[N], al igual que si i=2 el while repetira su ciclo dos veces haciendo que imprima dos caracteres de GAMEOVER y haci hasa llegar a 9 ya q 9<10
    }
    printf("Se acabo el juego\n");
    printf("%s",fin.se_acabo);

    return 0;
}
