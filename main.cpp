#include <sstream>
#include <cstdio>
#include <cstring>

int main(){
    clock_t start = clock();
    FILE *fp;
    int N;
    int i,j;
    char del[] = " ";

    fp = fopen("input.txt", "r");      // Apertura de input en modo lectura
    if (fp == nullptr){
        printf("Error al abrir el archivo");       // Verificacion de correcta apertura
        exit(1);
    }

    char *linea = (char*)malloc(20010*sizeof(char));

    while(fgets(linea, 20010, (FILE*)fp)){		//Lectura de la linea del archivo

        char *token = strtok(linea, del);		//Split para obtener numero de bits
        N = atoi(token);						//Se guarda en N el numero de bits

        int contador = 0;
        int *num1 = (int*) malloc(N*sizeof(int));
        int *num2 = (int*)malloc(N*sizeof(int));
        int *resultado = (int*)malloc((2*N+5)*sizeof(int));

        int **matriz;
        matriz = (int **)malloc ((N+1)*sizeof(int *));

        for (i=0;i<N+1;i++){
            matriz[i] = (int *) malloc ((2*N+5)*sizeof(int));
        }

        for(i=0; i<2*N; i++){
            resultado[i] = 0;
        }

        token = strtok(nullptr, del);			//Split para obtener el primer binario

        for(i=0; i<N; i++){
            num1[i] = (int)token[i] - 48;	//Se guarda el primer binario en un arreglo de int
        }

        token = strtok(nullptr, del);			//Split para obtener el segundo binario

        for(i=0; i<N; i++){
            num2[i] = (int)token[i] - 48;		//Se guarda el segundo binario en un arreglo de int
        }

        for(i=0;i<N+1;i++){
            for(j=0;j<2*N;j++){
                matriz[i][j] = 0;
            }
        }

        int r = 0;
        int f = 0;
        int c = 0;

        for(i=N-1; i>=0; i--){
            for(j=N-1; j>=0; j--){					// Se multiplican los binarios y se guardan en una matriz, llenandose de derecha a izquierda.
                matriz[f][2*N-2-c-r] = num1[j] * num2[i];
                c++;
            }
            c=0;
            f++;
            r++;
        }

        int suma = 0;
        int carry = 0;

        for(i=2*N-1;i>=0;i--){						//Se suman los valores hacia abajo y se llevan los espacios del arreglo resultado
            for(j=0;j<N;j++){
                suma = suma + matriz[j][i];
            }
            if(carry == 0){
                if(suma == 0 || suma == 1){
                    resultado[i+1] = suma;
                    suma = 0;
                }
                else{
                    if(suma%2 == 0){
                        resultado[i+1] = 0;
                        carry = suma/2;
                        suma = 0;
                    }
                    else if(suma%2 != 0){
                        resultado[i+1] = 1;
                        carry = suma/2;
                        suma = 0;
                    }
                }
            }
            else{
                suma = suma + carry;
                if(suma == 1){
                    resultado[i+1] = 1;
                    carry = 0;
                    suma = 0;
                }
                else{
                    if(suma%2 == 0){
                        resultado[i+1] = 0;
                        carry = suma/2;
                        suma = 0;
                    }
                    else if(suma%2 != 0){
                        resultado[i+1] = 1;
                        carry = suma/2;
                        suma = 0;
                    }
                }
            }
        }
        if(carry > 0){
            resultado[0] = 1;				// Si al final el carry es 1, se suma 1 bit mas
        }
        if(resultado[0] == 1){
            for(i=0;i<2*N;i++){
                printf("%d", resultado[i]);
            }
            printf("\n");
        }
        else{
            for(i=1;i<2*N;i++){
                contador = contador + resultado[i];
            }
            if(contador == 0){
                printf("%d", 0);
            }
            else{
                for(i=1;i<2*N;i++){
                    printf("%d", resultado[i]);
                }
            }
            printf("\n");
        }
        //free(num1);
        //free(num2);
        //free(linea);
        //free(resultado);

    }
    fclose(fp);
    clock_t stop = clock();
    double elapsed = (double) (stop - start) / CLOCKS_PER_SEC;
    printf("\nTime elapsed: %.5f\n", elapsed);
    return 0;
}