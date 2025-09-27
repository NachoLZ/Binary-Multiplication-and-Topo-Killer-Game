#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "string.h"
#include <sys/types.h>
#include <time.h>

int partida(int opcion) {
    int pos_x=0, pos_y=0, out, i=0, j, chequeo , puntaje = 0, vida, agujero = 0, ciclos = 1, l, topos, volver;
    int ciclos_topo[25], fd1[2],fd2[2],fd_in[2],fd_out[2];;
    char strx[10];
    char stry[10];
    char agujeros[25] = "0000000000000000000000000"; //Arreglo que se utilizara para printear tablero
    srand(time(NULL));

    for (int cont = 0; cont < 26; cont++) {  //Se rellena con 0s por ahora
        ciclos_topo[cont] = 0;
    }

    if (opcion==2){             //Número de ciclos para partida rápida
        printf("2. Ingrese el número de ciclos.\n");
        scanf("%d", &ciclos);
    }

    //Pipes y sus respectivos file descriptors
    pipe(fd1);
    pipe(fd2);
    pipe(fd_in);
    pipe(fd_out);
    pid_t pid1, pid2, pid3;

    pid1 = fork();
    if (pid1  == 0) {   //Primer Hijo, le da al segundo hijo la cantidad de topos
        close(fd_out[1]);
        close(fd1[0]);

        while(1){       //Loop infinito
            read(fd_out[0], &out, sizeof(out));
            if(out == 0){
                int numero = -1;
                write(fd1[1], &numero, sizeof(numero));
                exit(0);
            }

            topos = rand()%4;
            write(fd1[1], &topos, sizeof(topos));
        }
    }
    else{
        pid2 = fork();
        if (pid2  == 0) {
            close(fd1[1]);
            close(fd2[0]);

            while(1){       //Segundo hijo, envía cantidad y vida de topos al tercer hijo
                read(fd1[0], &topos, sizeof(topos));
                if(topos == -1){
                    write(fd2[1], &topos, sizeof(topos));
                    exit(0);
                }

                write(fd2[1], &topos, sizeof(topos));
                for (j = 0; j < topos; j++){
                    int vida_topos = rand()%3 + 1;
                    write(fd2[1], &vida_topos, sizeof(vida_topos));
                }
            }
        }
        else{
            pid3 = fork();
            if (pid3 == 0) {
                close(fd2[1]);
                close(fd_in[0]);
                while(1){  //Tercer hijo, envía cantidad, duración y posición de topos a padre
                    read(fd2[0], &topos, sizeof(topos));
                    if(topos == -1){
                        exit(0);
                    }

                    int arreglo_agujeros[topos];
                    int vida_topos[topos];

                    for (j = 0; j < topos; j++){
                        read(fd2[0], &pos_x, sizeof(pos_x));
                        vida_topos[j] = pos_x;
                        arreglo_agujeros[j] = 0;
                    }

                    write(fd_in[1], &topos, sizeof(topos));
                    ///Se genera la agujero para cada topo, solo genera agujeros que están desocupadas en el tablero
                    for (int cont = 0; cont < topos; cont++) {
                        l = 0;
                        while(l!= 1){
                            agujero= rand()%25;
                            if(ciclos_topo[agujero] == 0){
                                l = 1;
                                for(int n = 0;n<cont;n++){
                                    if(arreglo_agujeros[n] == agujero){
                                        l = 0;
                                        break;
                                    }
                                }
                            }
                        }
                        arreglo_agujeros[cont] = agujero;
                        write(fd_in[1], &agujero, sizeof(agujero));
                        vida = vida_topos[cont];
                        write(fd_in[1], &vida, sizeof(vida));
                    }
                }
            }

        }
    }

    while(i < ciclos){ //Padre
        if(opcion == 2){            //Apunta a posiciones aleatorias ya que es Partida Rápida
            pos_x = 1 + rand()%5;
            pos_y = 1+ rand()%5;
            i++;
        }

        out = 1;
        close(fd_out[0]);
        write(fd_out[1], &out, sizeof(out));

        int numerox;
        close(fd_in[1]);
        read(fd_in[0], &numerox, sizeof(numerox));

        for(int cont_final = 0;cont_final < numerox; cont_final++){         //Rellena agujeros con topos y sus vidas
            read(fd_in[0], &agujero, sizeof(agujero));
            read(fd_in[0], &vida, sizeof(vida));
            ciclos_topo[agujero] = vida;
        }

        if(opcion == 1){
            if ( i == 0 ){      //Para la primera ronda muestra tablero antes de elegir agujero para saber donde apuntar
                for(int cont = 0; cont < 25; cont++){
                    if (ciclos_topo[cont]!=0){
                        agujeros[cont]='X';  //X es donde hay un topo
                    }else{
                        agujeros[cont]='0';  //Agujero vacío
                    }
                }
                printf(" y -----------------\n"        //Imprime tablero para que veamos donde golpear
                       " 5|  %c  %c  %c  %c  %c  |\n"
                       " 4|  %c  %c  %c  %c  %c  |\n"
                       " 3|  %c  %c  %c  %c  %c  |\n"
                       " 2|  %c  %c  %c  %c  %c  |\n"
                       " 1|  %c  %c  %c  %c  %c  |\n"
                       "   -----------------\n"
                       "     1  2  3  4  5   x\n",
                       agujeros[20],  agujeros[21],  agujeros[22],  agujeros[23],  agujeros[24],
                       agujeros[15],  agujeros[16],  agujeros[17],  agujeros[18],  agujeros[19],
                       agujeros[10],  agujeros[11],  agujeros[12],  agujeros[13],  agujeros[14],
                       agujeros[5],   agujeros[6],   agujeros[7],   agujeros[8],   agujeros[9],
                       agujeros[0],   agujeros[1],   agujeros[2],   agujeros[3],   agujeros[4]);

            }

            if (ciclos != 1){
                printf("Ingrese 0 para volver, 1 para seguir jugando: ");
                scanf("%d", &volver);
                if (volver == 0) {
                    break;
                }
            }

            printf("Inserte Posición x: ");  //Coordenada X
            scanf("%s", strx);
            chequeo = 0;

            for (j = 1; j < 6; j++){
                if (atoi(strx)==j){
                    pos_x = atoi(strx);
                    chequeo=1;
                    break;
                }
            }

            if (chequeo == 0){
                printf("\nIngrese un valor entre 1 y 5.\n");  //Coordenadas solo pueden ser entre 1 y 5
                break;
            }

            printf("Inserte Posición y: ");  //Coordenada Y
            scanf("%s", stry);
            chequeo = 0;

            for (j = 1; j < 6; j++){
                if (atoi(stry)==j){
                    pos_y = atoi(stry);
                    chequeo = 1;
                    break;
                }
            }

            if (chequeo == 0){
                printf("\nIngrese un valor entre 1 y 5 solamente!\n");
                break;
            }

            i++;
            ciclos++;
        }

        printf("Apuntando a Posición (%d, %d)\n", pos_x, pos_y);  //Adonde se golpeará
        int agujero_elegido;  // Es el espacio del arreglo equivalente a la posición x, y
        agujero_elegido = pos_x-1 + (pos_y-1)*5;

        if(ciclos_topo[agujero_elegido] > 0){       //Suma 1 al puntaje al achuntarle a un topo
            puntaje ++;
            printf("Topo golpeado! Tu puntaje es: %d \n", puntaje);
            ciclos_topo[agujero_elegido] = 0;
        }
        else{printf("Casi! Tu puntaje sigue siendo: %d\n", puntaje);
        }


        for(j = 0; j<25; j++){   //Se le quita 1 de vida a todos los topos despues de una ronda
            if (ciclos_topo[j] == 0){
                continue;
            }
            else{
                ciclos_topo[j]--;
            }
        }

        for(int cont = 0; cont < 25; cont++){   //Actualiza arreglo donde se marca la ubicación de cada topo
            if (ciclos_topo[cont]!=0){
                agujeros[cont]='X';  //X es donde hay un topo
            }else{
                agujeros[cont]='0';  //Agujero vacío
            }
        }

        printf(" y -----------------\n"        //Imprime tablero para que veamos donde golpear
               " 5|  %c  %c  %c  %c  %c  |\n"
               " 4|  %c  %c  %c  %c  %c  |\n"
               " 3|  %c  %c  %c  %c  %c  |\n"
               " 2|  %c  %c  %c  %c  %c  |\n"
               " 1|  %c  %c  %c  %c  %c  |\n"
               "   -----------------\n"
               "     1  2  3  4  5   x\n",
               agujeros[20],  agujeros[21],  agujeros[22],  agujeros[23],  agujeros[24],
               agujeros[15],  agujeros[16],  agujeros[17],  agujeros[18],  agujeros[19],
               agujeros[10],  agujeros[11],  agujeros[12],  agujeros[13],  agujeros[14],
               agujeros[5],   agujeros[6],   agujeros[7],   agujeros[8],   agujeros[9],
               agujeros[0],   agujeros[1],   agujeros[2],   agujeros[3],   agujeros[4]);



    }
    out = 0;
    write(fd_out[1], &out, sizeof(out));
    return 0;
}


int main () {
    char ingreso[10];
    int opcion = 3, chequeo = 0;

    while(opcion!=0){

        printf("|---------------------------|\n");
        printf("|-------_____________-------|\n");
        printf("|------|             |------|\n");
        printf("|------| TOPO KILLER |------|\n");
        printf("|------|             |------|\n");
        printf("|------|_____________|------|\n");
        printf("|---------------------------|\n");
        printf("|-------MENÚ PRINCIPAL------|\n");
        printf("Ingrese el número de la Opción: \n");
        printf("1. Iniciar juego \n");
        printf("2. Partida rápida\n");
        printf("0. Salir \n");
        printf("\nOpción: ");

        scanf("%s", ingreso);
        for (int j = 0; j < 3; j++){
            if (atoi(ingreso)==j){
                chequeo = 1;
                break;
            }
        }

        if (chequeo == 1){
            opcion = atoi(ingreso);
        }

        if (opcion==1 || opcion ==2){
            partida(opcion);
        }

        else if (opcion==0){
            continue;
        }
        else {                      //Por si se ingresa cualquier cosa menos 1, 2 o 0
            printf("\nIngrese solamente 1, 2 o 0!\n");
        }
    }
    return 0;
}
