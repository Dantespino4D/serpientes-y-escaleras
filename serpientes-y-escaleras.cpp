#include <iostream>
#include <ctime>
#include <cstdlib>

using namespace std;

int fdados()
{
	return (rand() % 6) + 1;
}
int main()
{
	const int FILA = 10;
	const int COLUM = 10;
	const int CORD = 2;
	const int NJUG = 4;
	int tablero[FILA][COLUM] = {	{0,  7,  0,  0,  0,  0,  0, -4,  0,  0},//->1
					{0,  0,  3,  0, -5,  0,  0,  0, 11,  0},//<-2
					{0,  4,  0,  0,  5,  0,  0, -8,  0,  0},//->3
					{0,  5,  0, -4,  0,  0,  6,  0,  0,  0},//<-4
					{0,  0,  3,  0, -3,  0,  0,  0,  0,  8},//->5
					{0,  0,  0,-16,  0,  0, 13,  0,  0,  0},//<-6
					{0,-10,  0,  0,  0, -3,  0, -4,  0,  0},//->7
					{-4, 0,-13,  0,  0,  0,  0,  4,  0,  0},//<-8
					{0,  0,  9,  0,  0,  0, -15, 0,  0,  0},//->9
					{100,-15,0,  0,  0,  0,  4,  0,  0,  0}};//<-10

	char tablerov[FILA][COLUM] = {	{'+','A','0','a','0','0','0','a','A','0'},//->1
					{'c','0','C','0','b','0','0','0','B','b'},//<-2
					{'C','D','B','0','E','D','0','c','0','E'},//->3
					{'F','G','0','d','0','0','F','d','0','0'},//<-4
					{'f','e','H','G','e','H','0','0','0','I'},//->5
					{'0','g','I','f','0','0','J','0','0','0'},//<-6
					{'0','g','h','i','j','h','J','i','0','0'},//->7
					{'k','l','j','K','k','0','0','K','0','0'},//<-8
					{'0','0','L','m','0','0','l','0','0','0'},//->9
					{'W','m','M','0','0','0','M','0','L','0'}};//<-10
	char jugadores[NJUG] = {'#','$','%','&'};
	int cordjugadores[NJUG][CORD] = {	{0,0},
	    					{0,0},
						{0,0},
						{0,0}};
	int dados, njugadores, ganar = 0, x, y, temp;
	char b, ram = '+';
	srand(time(NULL));

	cout << "bienvenidos al juego de serpientes y escaleras" << endl;
	cout << "ingresa la cantidad de jugadores" << endl;
	cin >> njugadores;
	cout << "simbologia: " << endl;
	cout << "+ = inicio" << endl;
	cout << "W = fin" << endl;
	cout << "mayusculas = fin e inicio de las escaleras" << endl;
	cout << "minusculas = fin e inicio de las serpientes" << endl;
	for(int a = 0; a < njugadores; a++)
	{
		cout << jugadores[a] << " = jugador " << a + 1 << endl;
	}

	while(ganar != 100)
	{	
		for(int a = 0; a < njugadores; a++)
		{
			
			cout << "turno del jugador: " << a + 1 << endl << endl;
			for(int i = 0; i < FILA; i++)
			{
				for(int j = 0; j < COLUM; j++)
				{
					cout << tablerov[i][j] << "  ";
				}
				cout << endl;
			}
			tablerov[cordjugadores[a][0]][cordjugadores[a][1]] = ram;
			
			cout << endl << "tira los dados ingresando cualquier cosa" << endl;
			cin >> b;
			dados = fdados();
			cout << "dados: " << dados << endl;
			if((cordjugadores[a][0] % 2) == 1)
			{
				if((cordjugadores[a][1] - dados) < 0)
				{
				       	cordjugadores[a][0] = cordjugadores[a][0] + 1;
					cordjugadores[a][1] = dados - cordjugadores[a][1] - 1;
				}
				else
				{
					cordjugadores[a][1] = cordjugadores[a][1] - dados;
				}
			}
			else
			{
				if((cordjugadores[a][1] + dados) > 9)
				{
					cordjugadores[a][0] = cordjugadores[a][0] + 1;
					cordjugadores[a][1] = 19 - (cordjugadores[a][1] + dados);
				}
				else
				{
					cordjugadores[a][1] = cordjugadores[a][1] + dados;
				}
			}
			if((cordjugadores[a][0] % 2) == 1)
			{
				if((cordjugadores[a][1] - tablero[cordjugadores[a][0]][cordjugadores[a][1]]) < 0)
				{
					x = cordjugadores[a][1];
					y = cordjugadores[a][0];
					cordjugadores[a][0] = cordjugadores[a][0] + 1;
					cordjugadores[a][1] = tablero[y][x] - x - 1;
				}
				else
				{
					cordjugadores[a][1] = cordjugadores[a][1] - tablero[cordjugadores[a][0]][cordjugadores[a][1]];
				}
			}
			else
			{
				if((cordjugadores[a][1] - tablero[cordjugadores[a][0]][cordjugadores[a][1]]) > 9)
				{
					x = cordjugadores[a][1];
					y = cordjugadores[a][0];
					cordjugadores[a][0] = cordjugadores[a][0] + 1;
					cordjugadores[a][1] = 19 - (x + tablero[y][x]);
				}
				else
				{
					cordjugadores[a][1] = cordjugadores[a][1] + tablero[cordjugadores[a][0]][cordjugadores[a][1]];
				}
			}
			tablero[cordjugadores[a][0]][cordjugadores[a][1]] = 50 + a;

			ram = tablerov[cordjugadores[a][0]][cordjugadores[a][1]];
			tablerov[cordjugadores[a][0]][cordjugadores[a][1]] = jugadores[a];
		
			if(cordjugadores[a][0] > 9)
			{
				cordjugadores[a][0] = 9;
				cordjugadores[a][1] = 0;
				cout << "el jugador numero: " << a + 1 << " ha ganado" << endl;
				a = njugadores;
				ganar = 100;
			}
		}
	}
	return 0;
}	
