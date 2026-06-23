#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define NO_ENCONTRADA -1
#define TAMANO 6
#define DEBUG 0

int comprobacion(char l[], char p[],int inicio)
{
    int i;

    for(i=0; p[i]!=0; i++)
    {
        if(l[i+inicio]!=p[i])
        {
            return 0;
        }
    }
    return 1;
}

//void pasar_cuadro_a_palabra
int buscar( char letras[], char palabra[])
{
    int i, t;

    t=TAMANO-strlen(palabra);
    for(i=0; i<=t; i++)
    {
        //printf("%d", comprobacion(letras, palabra, i));

        if(comprobacion(letras, palabra, i)==1)
        {
            return i;
        }
    }

    return NO_ENCONTRADA;
}

//void coger_palabra_fila_volteada(char cuadro[][TAMANO], int n,char *palabra)
//{
//
//    int i;
//
//    for(i=0; i<TAMANO; i++)
//    {
//        palabra[i]=cuadro[n][TAMANO-1-i];
//    }
//
//}

void coger_palabra_vertical(char cuadro[][TAMANO], int columna, char *palabra)
{
    int i;

    for(i=0;i<TAMANO;i++)
    {
        palabra[i]=cuadro[i][columna];
    }
     palabra[i]=0;
}

void voltear_palabra(char original[TAMANO],char *volteada)
{

    int i, len=strlen(original);

    for(i=0; i<len; i++)
    {
        volteada[i]=original[len-1-i];

    }

    volteada[len]=0;
}


//void escribir_palabra(char *palabra_sin_nulo)
//{
//    int i;
//
//    for(i=0; i<TAMANO; i++)
//    {
//        printf("%c", palabra_sin_nulo[i]);
//    }
//    printf("\n");
//}

void pasar_cuadro_a_palabra(char c[TAMANO], char *palabra)
{
    int i;

      for(i=0;i<TAMANO;i++)
        {
            palabra[i]=c[i];
        }
        palabra[i]=0;
}

void coger_palabra_diagonal_1(char cuadro[][TAMANO], int f,int c,  char *palabra)
{
    int i, j, k;

        for(j=c, i=f,k=0;j<TAMANO &&  i<TAMANO;j++, i++,k++)
        {

                palabra[k]=cuadro[i][j];

        }
        palabra[k]=0;
    /*
        for(i=k, j=0;i<TAMANO;i++, j++)
        {
            printf("%c", cuadro[i][j]);
        }
        printf("\n");*/
}

void coger_palabra_diagonal_2(char cuadro[][TAMANO], int f,int c,  char *palabra)
{
    int i, j, k;

        for(j=c, i=f,k=0;j>=0 &&  i<TAMANO;j--, i++,k++)
        {

                palabra[k]=cuadro[i][j];

        }
        palabra[k]=0;
}

void Horizontal(char cuadro[][TAMANO], char *palabra)
{
    int i, r;
    char palabra_aux[TAMANO+1], palabra_aux_volteada[TAMANO+1];

    for(i=0; i<TAMANO; i++)
    {
        pasar_cuadro_a_palabra(cuadro[i], palabra_aux);
        if(DEBUG == 1)
        {
        printf("%s \n", palabra_aux);
        }
        r=buscar(palabra_aux,palabra );

        if(r!=NO_ENCONTRADA)
        {
            printf("Se encontro la palabra %s en la posicion %d,%d \n",palabra, i,r);
        }

        voltear_palabra(palabra_aux, palabra_aux_volteada);
        //printf(".-\n");
        r=buscar(palabra_aux_volteada,palabra);
        //printf(".\n");

        if(r!=NO_ENCONTRADA)
        {
            printf("Se encontro la palabra %s en la posicion %d,%d \n",palabra, i,r);
        }
    }
}

void Vertical(char cuadro[][TAMANO], char *palabra)
{
    int i, r;
    char palabra_aux[TAMANO+1], palabra_aux_volteada[TAMANO+1];

    for(i=0; i<TAMANO; i++)
    {
        coger_palabra_vertical(cuadro,i, palabra_aux );
        r=buscar(palabra_aux,palabra );
        //printf(" \n %s %s %i \n",palabra_aux,palabra, r );

        if(r!=NO_ENCONTRADA)
        {
            printf("Se encontro la palabra %s en la posicion %d,%d \n",palabra, r,i);
        }

        voltear_palabra(palabra_aux, palabra_aux_volteada);
        //printf("(%s  %s )\n",palabra_aux,palabra_aux_volteada);
        r=buscar(palabra_aux_volteada,palabra);

        if(r!=NO_ENCONTRADA)
        {
            printf("Se encontro la palabra %s en la posicion %d,%d \n",palabra, r,i);
        }
    }
}

void Diagonal_Derecha_1(char cuadro[][TAMANO], char *palabra)
{
    int i, r;
    char palabra_aux[TAMANO+1], palabra_aux_volteada[TAMANO+1];

    for(i=1;i<TAMANO;i++)
    {

            coger_palabra_diagonal_2(cuadro, 0, i, palabra_aux);
            if(DEBUG == 1)
            {
            printf("%s \n", palabra_aux);
            }

            r=buscar(palabra_aux, palabra);

        if(r!=NO_ENCONTRADA)
        {
            printf("Se encontro la palabra %s en la posicion %d,%d \n",palabra, i,r);
        }

        voltear_palabra(palabra_aux, palabra_aux_volteada);
        //printf(".-\n");
        r=buscar(palabra_aux_volteada,palabra);
        //printf(".\n");

        if(r!=NO_ENCONTRADA)
        {
            printf("Se encontro la palabra %s en la posicion %d,%d \n",palabra, i,r);
        }

    }
}

void Diagonal_Izquierda_1(char cuadro[][TAMANO], char *palabra)
{
    int i, r;
    char palabra_aux[TAMANO+1], palabra_aux_volteada[TAMANO+1];

    for(i=0;i<TAMANO;i++)
    {

            coger_palabra_diagonal_1(cuadro, i, 0, palabra_aux);
            if(DEBUG == 1)
            {
            printf("%s \n", palabra_aux);
            }

            r=buscar(palabra_aux, palabra);

        if(r!=NO_ENCONTRADA)
        {
            printf("Se encontro la palabra %s en la posicion %d,%d \n",palabra, i,r);
        }

        voltear_palabra(palabra_aux, palabra_aux_volteada);
        //printf(".-\n");
        r=buscar(palabra_aux_volteada,palabra);
        //printf(".\n");

        if(r!=NO_ENCONTRADA)
        {
            printf("Se encontro la palabra %s en la posicion %d,%d \n", palabra, i,r);
        }

    }

}

void Diagonal_Izquierda_2(char cuadro[][TAMANO], char *palabra)
{
    int i, r;
    char palabra_aux[TAMANO+1], palabra_aux_volteada[TAMANO+1];

    for(i=0;i<TAMANO;i++)
    {

            coger_palabra_diagonal_1(cuadro, 0, i, palabra_aux);
            if(DEBUG == 1)
            {
            printf("%s \n", palabra_aux);
            }

            r=buscar(palabra_aux, palabra);

        if(r!=NO_ENCONTRADA)
        {
            printf("Se encontro la palabra %s en la posicion %d,%d \n",palabra, i,r);
        }

        voltear_palabra(palabra_aux, palabra_aux_volteada);
        //printf(".-\n");
        r=buscar(palabra_aux_volteada,palabra);
        //printf(".\n");

        if(r!=NO_ENCONTRADA)
        {
            printf("Se encontro la palabra %s en la posicion %d,%d \n",palabra, i,r);
        }

    }
}

void Diagonal_Derecha_2(char cuadro[][TAMANO], char *palabra)
{
    int i, r;
    char palabra_aux[TAMANO+1], palabra_aux_volteada[TAMANO+1];

    for(i=1;i<TAMANO;i++)
    {

            coger_palabra_diagonal_2(cuadro, i, TAMANO-1, palabra_aux);
            if(DEBUG == 1)
            {
            printf("%s \n", palabra_aux);
            }

            r=buscar(palabra_aux, palabra);

        if(r!=NO_ENCONTRADA)
        {
            printf("Se encontro la palabra %s en la posicion %d,%d \n",palabra, i,r);
        }

        voltear_palabra(palabra_aux, palabra_aux_volteada);
        //printf(".-\n");
        r=buscar(palabra_aux_volteada,palabra);
        //printf(".\n");

        if(r!=NO_ENCONTRADA)
        {
            printf("Se encontro la palabra en la posicion %d,%d \n", i,r);
        }

    }
}

void comprobacion_sopa_de_letras(char cuadro[][TAMANO], char *palabra)
{
            Horizontal(cuadro, palabra);
            Vertical(cuadro, palabra);
            Diagonal_Derecha_1(cuadro, palabra);
            Diagonal_Derecha_2(cuadro, palabra);
            Diagonal_Izquierda_1(cuadro, palabra);
            Diagonal_Izquierda_2(cuadro, palabra);
}

void mostrar_sopa_de_letras(char cuadro[][TAMANO])
{
    int i, j;

    for(i=0; i<TAMANO; i++)
    {
        for(j=0; j<TAMANO; j++)
        {
            //scanf("%c", &cuadro[i][j]);
            printf("%c ", cuadro[i][j]);

        }
        printf("\n");
    }
}

int main()
{
    char cuadro[TAMANO][TAMANO]= {{'c','c','a','s','a','c'},
                                  {'c','a','a','c','a','l'},
                                  {'c','a','s','s','a','c'},
                                  {'s','a','a','s','a','m'},
                                  {'a','b','r','e','g','o'},
                                  {'s','c','a','a','c','o'}};
    char palabra_diccionario[40];
    FILE *fichero;

    mostrar_sopa_de_letras(cuadro);


     fichero = fopen("Diccionario.txt", "r");


     while(!feof(fichero))
     {
        fscanf(fichero, "%s",palabra_diccionario);



        if(strlen(palabra_diccionario)>3 && strlen(palabra_diccionario)<=TAMANO)
        {
             //printf(".%s. \n",palabra_diccionario);
             comprobacion_sopa_de_letras(cuadro, palabra_diccionario);


            /*if(strcmp("casa", palabra_diccionario)==0|| (palabra_diccionario[0]=='c' && palabra_diccionario[1]=='a' && palabra_diccionario[2]=='s' && palabra_diccionario[3]=='a'))
            {
                return 0;
            }*/

        }
     }

    return 0;
}
