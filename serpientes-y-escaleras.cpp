#include <iostream>
#include <iomanip>
#include <ctime>
#include <cstdlib>

//constantes del programa
#define COLUM 10
#define FILA 10
#define NJUG 4
#define CORD 2
using namespace std;

//funcion que tira los dados
int fdados()
{
	return (rand() % 6) + 1;
}

//funcion que muestra el tablero despues de cada turno
void tablerof(char tablerov[FILA][COLUM])
{
	for(int i = 0; i < FILA; i++)
		{
			for(int j = 0; j < COLUM; j++)
			{
				//condicional que muestra la posicion del jugador 1
				if(tablerov[i][j] == '#')
				{
					cout << setw(4) << "*#*";
				}
				//condicional que muesta la posicion del jugador 2
				else if(tablerov[i][j] == '$')
				{
					cout << setw(4) << "*$*";
				}
				//condicional que muestra la posicion del jugador 3
				else if(tablerov[i][j] == '%')
				{
					cout << setw(4) << "*%*";
				}
				//condicional que muestra la pocosion del jugador 4
				else if(tablerov[i][j] == '&')
				{
					cout << setw(4) << "*&*";
				}
				//si no hay jugador imprime la casilla
				else
				{
					cout << setw(4) << tablerov[i][j];
				}
			}
			cout << endl;
		}
}

//LOGICA DEL AVANZE DEL JUGADOR

void avanza(int cordjugadores[NJUG][CORD], int dados, int a)
{
	//detecta si es fila impar para determinar la direccion en la que avanza
		if((cordjugadores[a][0] % 2) == 1)
	{
		//determina si el jugador dara vuelta
		if((cordjugadores[a][1] - dados) < 0)
		{
			//determina en que casilla terminara el jugador al dar vuelta
		       	cordjugadores[a][0] = cordjugadores[a][0] + 1;
			cordjugadores[a][1] = dados - cordjugadores[a][1] - 1;
		}
		//determina a donde llegara si no da vuelta
		else
		{
			cordjugadores[a][1] = cordjugadores[a][1] - dados;
		}
	}
	//determina la direccon en la que avanzara si la fila es par
	else
	{
		//determina si el jugador dara vuelta al avanzar
		if((cordjugadores[a][1] + dados) > 9)
		{
			//determina donde quedara el jugador despues de dar vuelta
			cordjugadores[a][0] = cordjugadores[a][0] + 1;
			cordjugadores[a][1] = 19 - (cordjugadores[a][1] + dados);
		}
		//determina a donde llegara si no da vuelta
		else
			{
				cordjugadores[a][1] = cordjugadores[a][1] + dados;
			}
	}
}

//LOGICA DE LAS SEEPIENTES Y LAS ESCALERAS

void serpientesEscaleras(int cordjugadores[NJUG][CORD], int tablero[FILA][COLUM], int a)
{
	//variables de las serpientes y escaleras
	int x, y;

	//determina si la fila es impar para saber la direccion en la que avanza
	if((cordjugadores[a][0] % 2) == 1)
	{
		//determina si el jugador dara una vuelta al bajar o subir una escalera
		if((cordjugadores[a][1] - tablero[cordjugadores[a][0]][cordjugadores[a][1]]) < 0)
		{
			//se guarda la posicion de los jugadores despues de avanzar pero antes de bajar o subir por las escaleras
			x = cordjugadores[a][1];
			y = cordjugadores[a][0];
				
			//determina si cayo en una escalera
			if(tablero[y][x] > 0)
			{
				//determina la posicion final despues de la vuelta al subir la escalera
				cordjugadores[a][0] = cordjugadores[a][0] + 1;
				cordjugadores[a][1] = tablero[y][x] - x - 1;
			}
			//determina si cayo en una serpiente
			else
			{	
				//determina la posicion final despues de dar la vuelta al bajar por la serpiente
				cordjugadores[a][0] = cordjugadores[a][0] - 1;
				cordjugadores[a][1] = tablero[y][x] - x - 1;

			}
		}
		//determina donde termina a donde llegara si no da vuelta al bajar o subir por las escaleras
		else
		{
			cordjugadores[a][1] = cordjugadores[a][1] - tablero[cordjugadores[a][0]][cordjugadores[a][1]];
		}
	}
	//determina el destino de los jugadores al bajar o subir una escalera en una fila par
	else
	{
		//determina si el jugador dara una vuelta al bajar o subir por las serpientes y escaleras
		if((cordjugadores[a][1] + tablero[cordjugadores[a][0]][cordjugadores[a][1]]) > 9)//modificacion a provar
		{
			//guarda la posicion del jugador despues de avanzar y antes de subir por las escaleras
			x = cordjugadores[a][1];
			y = cordjugadores[a][0];

			//determina si cayo en una escalera
			if(tablero[y][x] > 0)
			{
				//determina a donde llegara el jugador despues de subir por la escalera
				cordjugadores[a][0] = cordjugadores[a][0] + 1;
				cordjugadores[a][1] = 19 - (x + tablero[y][x]);
			}
			//determina si cayo en una serpiente
			else
			{
				//determina a donde llegara el jugador despues de bajar por la serpiente
				cordjugadores[a][0] = cordjugadores[a][0] - 1;
				cordjugadores[a][1] = 19 - (x + tablero[y][x]);
			}
		}
		//determina a donde llegara el juagdor si no da vuelta despues de bajar por las serpientes y escaleras
		else
		{
			cordjugadores[a][1] = cordjugadores[a][1] + tablero[cordjugadores[a][0]][cordjugadores[a][1]];
		}
	}
}

//funcion en la que se ingresa el numero de jugadores
int njugadoresf()
{
	//variables para ingresar el numero de jugadores
	int error = 0, njugadores;

	//ingreso de el numero de jugadores
	cout << "bienvenidos al juego de serpientes y escaleras" << endl;
	do
	{
		error = 0;
		cout << "ingresa la cantidad de jugadores de 2 a 4" << endl;
		cin >> njugadores;
		if(njugadores < 2 || njugadores > 4)
		{
			cout << "numero invalido de jugadores" << endl;
			error = 1;
		}
	}
	while(error == 1);
	return njugadores;
}

//funcion que muestras la simbologia
void simbologia(int njugadores, char jugadores[NJUG], char tablerov[FILA][COLUM])
{
	//se explica la simbologia y se muestra el tablero
	cout << "simbologia: " << endl;
	cout << "+ = inicio" << endl;
	cout << "W = fin" << endl;
	cout << "mayusculas = fin e inicio de las escaleras" << endl;
	cout << "minusculas = fin e inicio de las serpientes" << endl;
	tablerof(tablerov);

	//muestra que simbolo representa a cada jugador
	for(int a = 0; a < njugadores; a++)
	{
		cout << jugadores[a] << " = jugador " << a + 1 << endl;
	}
}


//FUNCION QUE EJECUTA EL JUEGO


void juego(int njugadores, int cordjugadores[NJUG][CORD], int tablero[FILA][COLUM], char tablerov[FILA][COLUM], char tableroO[FILA][COLUM], char jugadores[NJUG])
{
	int x2, y2, dados;
	char b;
	bool ganar = true;
	while(ganar)
	{	
		//repite el proceso de 1 turno por cada jugador
		for(int a = 0; a < njugadores; a++)
		{
			//se guarda la posicion de los jugadores antes de moverse
			x2 = cordjugadores[a][1];
			y2 = cordjugadores[a][0];

			//se tiran los dados
			cout << "turno del jugador: " << a + 1 << endl << endl;
			
			cout << endl << "tira los dados ingresando cualquier cosa" << endl;
			cin >> b;
			dados = fdados();
			cout << "dados: " << dados << endl;
		
			// logica del juego

			//avanza el numero de dados
			avanza(cordjugadores, dados, a);

			//baja o sube por las serpientes y escaleras
			serpientesEscaleras(cordjugadores, tablero, a);

					
			//reestablece la casilla en la que estaba el jugador antes de moverse
			tablerov[y2][x2] = tableroO[y2][x2];

			//muestra el tablero despues de que el jugador se haya movido
			tablerof(tablerov);	

			//detecta cuando un jugador sobrepasa la casilla final y lo regresa
			if(cordjugadores[a][0] > 9 || cordjugadores[a][1] < 0)
			{
				cordjugadores[a][0] = 9;
				cordjugadores[a][1] = 10 - ((x2 - dados) % 10);
			}

			//detecta cuando un jugador gane
			if(cordjugadores[a][0] == 9 && cordjugadores[a][1] == 0)
			{
				//mensaje de victoria
				cout << "el jugador numero: " << a + 1 << " ha ganado" << endl;

				//termina el ciclo que repite el turno por cada jugador
				a = njugadores;

				//termina el ciclo que se repite hasta que alguien gane
				ganar = false;
			}

			//coloca el jugador en la casilla en la que cayo
			tablerov[cordjugadores[a][0]][cordjugadores[a][1]] = jugadores[a];
		}
	}
}


//EL INT MAIN


int main()
{
	//matriz de la logica del juego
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

	//matriz visual del juego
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
										   
	//matriz que guarda el tablero original
	char tableroO[FILA][COLUM];
	//arreglo que guarda los jugadores
	char jugadores[NJUG] = {'#','$','%','&'};
	//arreglo que guarde las coordenadas de cada jugador
	int cordjugadores[NJUG][CORD] = {	{0,0},
	    					{0,0},
						{0,0},
						{0,0}};
	//variables del programa
	int njugadores;
	

	//se establece la semilla del dado
	srand(time(NULL));
	
	//guarda el tablero visual en el tablero original para que no se pierda cuando avancen los jugadores 
	for(int i = 0; i < FILA; i++)
	{
		for(int j = 0; j < COLUM; j++)
		{
			tableroO[i][j] = tablerov[i][j];
		}
	}

	//se ingresa los jugadores
	njugadores = njugadoresf();

	//se muestra la simpologia junto al tablero
	simbologia(njugadores, jugadores, tablerov);

	//inicia el juego y no para hasta que alguien gane
	juego(njugadores, cordjugadores, tablero, tablerov, tableroO, jugadores);
	return 0;
}	
