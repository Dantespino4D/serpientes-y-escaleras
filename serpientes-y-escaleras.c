#include <stdio.h>
#include <stdlib.h>
#include <time.h> 

#define DIM 10
#define NJUG 4
#define CORD 2
#define SEN 26
#define TRE 3

struct Jugador
{
	int numero, serp, esca, vict;
	int pos[CORD];
	char simbolo;
};
int fdados()
{

}

void tablerof()
{

}

void avanza()
{

}

void serpientesEscaleras()
{

}

int numJug()
{

}

simbologia()
{

}
void juego()
{

}

void estadistocas()
{

}

int main()
{
	//matriz de la logica del juego
	int tablero[DIM][DIM] =	{0,  1,  0,  0,  0,  0,  0, 14,  0,  0},//->1
				{0,  0,  3,  0, 15,  0,  0,  0,  2,  0},//<-2
				{0,  4,  0,  0,  5,  0,  0, 16,  0,  0},//->3
				{0,  7,  0, 17,  0,  0,  6,  0,  0,  0}.//<-4
				{0,  0,  8,  0, 18,  0,  0,  0,  0,  9},//->5
				{0,  0,  0, 19,  0,  0, 10,  0,  0,  0},//<-6
				{0, 20,  0,  0,  0, 21,  0, 22,  0,  0},//->7
				{24, 0, 23,  0,  0,  0,  0, 11,  0,  0},//<-8
				{0,  0, 12,  0,  0,  0, 13,  0,  0,  0},//->9
				{0, 26,  0,  0,  0,  0, 13,  0,  0,  0}};//<-10


	//matriz visual del juego
	char tablerov[DIM][DIM] = {	{'+','A','_','a','_','_','_','a','A','_'},//->1
					{'c','_','C','_','b','_','_','_','B','b'},//<-2
					{'C','D','B','_','E','D','_','c','_','E'},//->3
					{'F','G','_','d','_','_','F','d','_','_'},//<-4
					{'f','e','H','G','e','H','_','_','_','I'},//->5
					{'_','g','I','f','_','_','J','_','_','_'},//<-6
					{'_','g','h','i','j','h','J','i','_','_'},//->7
					{'k','l','j','K','k','_','_','K','_','_'},//<-8
					{'_','_','L','m','_','_','l','_','_','_'},//->9
					{'W','m','M','_','_','_','M','_','L','_'}};//<-10

	//matriz que guarda el tablero original
	char tableroO[DIM][DIM];
	int njug = 0; op, rep = 0, jug = 1;
}
