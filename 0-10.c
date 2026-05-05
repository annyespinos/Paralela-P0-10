#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <stdio.h>
#include <string.h>


	int main(int argc, char *argv[]){
		int *vectorCompletoEnteros; 
		srand(time(NULL)); 
		int dimension=1000000+ rand()%9000001; 

		vectorCompletoEnteros =(int*) malloc (dimension*sizeof(int)); 

		for(int i=0;i<dimension;i++){ 
	
			vectorCompletoEnteros[i]= rand()%10001; 

		}
		int tamanyo_parcial=dimension/10; 

		//VERSION CORTA:
		int sobrante= dimension%10;
		double *vectoresParcialDoubles[10]; //el vector completo pero partido en 10 cachos
		//asi porque el enunciado pide que sea un array/vector ESTATICO puntero, de 10, tipo double
		for(int i=0; i<10; i++){ //ahora a cada casilla le reservamos su propia memoria
			if(i<9){
				vectoresParcialDoubles[i]= (double*) malloc (tamanyo_parcial*sizeof(double));
								//por tamanyo_parcial porque ten tamanyo es la division entre 10 de arriba
			} else { //este es esecial y se separa del grupo
				vectoresParcialDoubles[i]= (double*) malloc ((tamanyo_parcial+sobrante)*sizeof(double));
				//es especial porque el ultimo es mas grande si hay numeros sobrantes (aunque hay veces q puede q no hayan)

			}
		}
		/* VERSION LARGA:
		double *vectorParcialDoubles0= (double*) malloc (tamanyo_parcial*sizeof(double));
		double *vectorParcialDoubles1= (double*) malloc (tamanyo_parcial*sizeof(double));
		double *vectorParcialDoubles2= (double*) malloc (tamanyo_parcial*sizeof(double));
		double *vectorParcialDoubles3= (double*) malloc (tamanyo_parcial*sizeof(double));
		double *vectorParcialDoubles4= (double*) malloc (tamanyo_parcial*sizeof(double));
		double *vectorParcialDoubles5= (double*) malloc (tamanyo_parcial*sizeof(double));
		double *vectorParcialDoubles6= (double*) malloc (tamanyo_parcial*sizeof(double));
		double *vectorParcialDoubles7= (double*) malloc (tamanyo_parcial*sizeof(double));
		double *vectorParcialDoubles8= (double*) malloc (tamanyo_parcial*sizeof(double));
		double *vectorParcialDoubles9= (double*) malloc ((tamanyo_parcial+sobrante)*sizeof(double));*/

		int mayor_grupo1= 0;//para buscar el mayor del primer grupo
		//como vamos a buscar el mayor empezamos a buscarlo en 0
		int mayor_grupo2= 0;
		int mayor_grupo3= 0;
		int menor_grupo1= 10000001;//para buscar el menor del primer grupo
		//como vamos a buscar el menor empezamos a buscarlo en 10000001
		int menor_grupo2= 10000001;
		int menor_grupo3= 10000001;

		int sobrante2=0; 
		for(int i=0; i<10; i++){
			if(i==9){ 
				sobrante2=sobrante; 
			}
			//buscar el numero mas grande entre todos esos numeros
			//y buscar el numero mas grande entre todos esos numeros
			for(int j=i*tamanyo_parcial; j<((i+1)*tamanyo_parcial)+sobrante2; j++){ 
				if(i==0 || i==2 || i==3 ||i==5 || i==8){ //asi se pueden meter juntos todos estos numeros en el grupo 1
					if(vectorCompletoEnteros[i]>mayor_grupo1){ //>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
					//para buscar el maximo busco en vectorcompleto y lo comparo con su grupito con > a ver si es mas grande
						mayor_grupo1= vectorCompletoEnteros[i]; //y si es mayor lo meto aqui
					} 
					if(vectorCompletoEnteros[i]<menor_grupo1){ //<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<
					//para buscar el menor busco en vectorcompleto y lo comparo con su grupito con > a ver si es mas pequeño
						menor_grupo1= vectorCompletoEnteros[i]; //y si es menor lo meto aqui
					} 
				}
				if(i==1 || i==4){
					if(vectorCompletoEnteros[i]>mayor_grupo2){ //>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
						mayor_grupo2= vectorCompletoEnteros[i];
					} 
					if(vectorCompletoEnteros[i]<menor_grupo2){ //<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<
						menor_grupo2= vectorCompletoEnteros[i];
					} 
				}
				if(i==6 || i==7 ||i==9){
					if(vectorCompletoEnteros[i]>mayor_grupo3){ //>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
						mayor_grupo3= vectorCompletoEnteros[i];
					} 
					if(vectorCompletoEnteros[i]<menor_grupo3){ //<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<
						menor_grupo3= vectorCompletoEnteros[i];
					} 
				}

			}
		}//no se puede hacer el escalado al mismo nivel que arriba porque en esta practica hemos hecho agrupaciones de vectores
		//en esta practica primero hay que recorrer todos los vectores para encontrar los mayore y los menores
		//y luego hacer el calculo del escalar

		sobrante2=0;
		//igualarlo a 0 porque voy a hacer lo mismo q arriba pero en vez de buscar mayores y menores 
		//ahora hago el escalado y necesito la variable a 0
		for(int i=0; i<10; i++){
			if(i==9){ 
				sobrante2=sobrante; 
			}
			//escalar los grupos del enunciado (0,2,3,5,8) (1,4) (6,7,9)
			for(int j=i*tamanyo_parcial; j<((i+1)*tamanyo_parcial)+sobrante2; j++){
				if(i==0 || i==2 || i==3 ||i==5 || i==8){
					double escalado= (double)(vectorCompletoEnteros[j] - menor_grupo1) / (mayor_grupo1- menor_grupo1);
					//para calcular el escalado con su mayor y su minimo (es una formula matematica)
					vectoresParcialDoubles[i][j-i * tamanyo_parcial] = escalado;//para guardar el escalado
					//una vez que lo tengo escalado lo tengo que guardar en un vector
					//el problema de ese vector es que tengo q hacer un calculo especial
					//porque el vector de donde vengo es int y el vector donde voy double
					//como en la practica anterior
				}else if(i==1 || i==4){
					double escalado= (double)(vectorCompletoEnteros[j] - menor_grupo2) / (mayor_grupo2- menor_grupo2);
					vectoresParcialDoubles[i][j-i * tamanyo_parcial] = escalado;
				} else if(i==6 || i==7 ||i==9){
					double escalado= (double)(vectorCompletoEnteros[j] - menor_grupo3) / (mayor_grupo3- menor_grupo3);
					vectoresParcialDoubles[i][j-i * tamanyo_parcial] = escalado;
				}
			}
		}

	free(vectorCompletoEnteros); //free para vector normal	  
	for(int i=0; i<10; i++){ //free para un vector estatico
		free(vectoresParcialDoubles[i]);
	}

		return 0;
	}
	//como la practica anterior tarda en compilar/ejecutar porque son millones de numeros