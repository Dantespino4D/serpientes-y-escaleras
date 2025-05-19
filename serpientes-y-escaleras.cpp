#include <iostream>
#include <iomanip>
#include <ctime>
#include <cstdlib>

//constantes del programa
#define COLUM 10
#define FILA 10
#define NJUG 4
#define CORD 2
#define SEN 26
#define TRI 3

using namespace std;

//se guardan las estadisticas
struct stats
{
	int mv, jmv, me, jme, ms, jms;
	int serp[NJUG];
	int esca[NJUG];
	int vict[NJUG];
};

//funcion que tira los dados
int fdados()
{
	return (rand() % 6) + 1;
}

//funcion que muestra el tablero despues de cada turno
void tablerof(char tablerov[FILA][COLUM], int cord[NJUG][CORD])
{
	for(int i = 9; i >= 0 ; i--)
		{
			for(int j = 0; j < COLUM; j++)
			{
				//detecta cuando hay 4 jugadores en 1 casilla
				if(i == cord[0][0] && j == cord[0][1] && i == cord[1][0] && j == cord[1][1] && i == cord[2][0] && j == cord[2][1] && i == cord[3][0] && j == cord[3][1])
				{
					cout << setw(5) << "*4j*";
				}
				//detecta cuando hay 3 jugadores en 1 casilla
				else if((i == cord[0][0] && j == cord[0][1] && i == cord[1][0] && j == cord[1][1] && i == cord[2][0] && j == cord[2][1]) || (i == cord[0][0] && j == cord[0][1] && i == cord[1][0] && j == cord[1][1] && i == cord[3][0] && j == cord[3][1]) || (i == cord[0][0] && j == cord[0][1] && i == cord[2][0] && j == cord[2][1] && i == cord[3][0] && j == cord[3][1]) || (i == cord[1][0] && j == cord[1][1] && i == cord[2][0] && j == cord[2][1] && i == cord[3][0] && j == cord[3][1]))
				{
					cout << setw(5) << "*3j*";
				}
				//detecta si hay 2 jugadores en 1 casilla
				else if((i == cord[0][0] && j == cord[0][1] && i == cord[1][0] && j == cord[1][1]) || ( i == cord[0][0] && j == cord[0][1] && i == cord[2][0] && j == cord[2][1]) || (i == cord[0][0] && j == cord[0][1] && i == cord[3][0] && j == cord[3][1]) || (i == cord[1][0] && j == cord[1][1] && i == cord[2][0] && j == cord[2][1]) || (i == cord[1][0] && j == cord[1][1] && i == cord[3][0] && j == cord[3][1]) || (i == cord[2][0] && j == cord[2][1] && i == cord[3][0] && j == cord[3][1]))
				{
					cout << setw(5) << "*2j*";
				}
				//condicional que muestra la posicion del jugador 1
				else if(i == cord[0][0] && j == cord[0][1])
				{
					cout << setw(5) << "*#*";
				}
				//condicional que muesta la posicion del jugador 2
				else if(i == cord[1][0] && j == cord[1][1])
				{
					cout << setw(5) << "*$*";
				}
				//condicional que muestra la posicion del jugador 3
				else if(i == cord[2][0] && j == cord[2][1])
			 	{
					cout << setw(5) << "*%*";
				}
				//condicional que muestra la pocosion del jugador 4
				else if(i == cord[3][0] && j == cord[3][1])
				{
					cout << setw(5) << "*&*";
				}
				//si no hay jugador imprime la casilla
				else
				{
					cout << setw(5) << tablerov[i][j];
				}
			}
			//señaliza la direccion en la que se avanza
			if((i % 2) == 1)
			{
				cout << " <-" << endl;
			}
			else
			{
				cout << " ->" << endl;
			}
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
	//arreglo del destino de cada serpiente y escalera
	int serEsc[SEN][TRI] = {	{0,8},{2,2},{2,0},{2,5},{2,9},{3,0},{4,3},{4,5},{5,2},{6,6},{7,3},{9,8},{9,2},
				{0,3},{1,9},{1,0},{3,7},{4,1},{4,0},{5,1},{6,2},{6,3},{6,4},{7,0},{7,1},{8,3}};
	//variables de las serpientes y escaleras
	int x, y;

	//se establece la pocision del jugador despues de moverse y antes de usar las serpientes o escaaleras
	x = cordjugadores[a][1];
	y = cordjugadores[a][0];

	//realiza el moviniento de la serpiente o la escalera
	if(tablero[y][x] != 0)
	{
		cordjugadores[a][0] = serEsc[tablero[y][x] - 1][0];
		cordjugadores[a][1] = serEsc[tablero[y][x] - 1][1];

		//muestra a donde llevo la escalera
		if(tablero[y][x] < 14)
		{
			//si es fila impar
			if(cordjugadores[a][0] % 2 == 1)
			{
				cout << "el jugador " << a + 1 << " ha caido en una escalera, su nueva posicion es: " << (cordjugadores[a][0] * 10) + ((10 - cordjugadores[a][1]) % 10) << endl;
			}
			//si es fila par
			else
			{
				cout << "el jugador " << a + 1 << " ha caido en una escalera, su nueva posicion es: " << (cordjugadores[a][0] * 10) + (cordjugadores[a][1] + 1) << endl; 
			}

		}
		//muestra a donde te llevo la serpiente
		else
		{
			//si es fila impar
			if(cordjugadores[a][0] % 2 == 1)
			{
				cout << "el jugador " << a + 1 << " ha caido en una serpiente, su nueva posicion es: " << (cordjugadores[a][0] * 10) + ((10 - cordjugadores[a][1])) << endl;
			}
			//si es fila impar
			else
			{
				cout << "el jugador " << a + 1 << " ha caido en una serpiente, su nueva posicion es: " << (cordjugadores[a][0] * 10) + (cordjugadores[a][1] + 1) << endl; 
			}

		}
	}
	//mensaje si no caes en nada
	else
	{
		cout << "no has caido en ninguna serpiente o escalera" << endl;
	}
}

//funcion en la que se ingresa el numero de jugadores
int njugadoresf()
{
	//variables para ingresar el numero de jugadores
	int error = 0, njugadores;

	//ingreso de el numero de jugadores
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
	int nulo[NJUG][CORD] = {{-1, -1},	
				{-1, -1},
				{-1, -1},
				{-1, -1}};
	//se explica la simbologia y se muestra el tablero
	cout << endl << "simbologia: " << endl << endl;
	cout << "+ = inicio" << endl;
	cout << "W = fin" << endl;
	cout << " <- y -> = direccion en la que se avanza" << endl;
	cout << "mayusculas = fin e inicio de las escaleras" << endl;
	cout << "minusculas = fin e inicio de las serpientes" << endl;
	tablerof(tablerov, nulo);

	//muestra que simbolo representa a cada jugador
	for(int a = 0; a < njugadores; a++)
	{
		cout << jugadores[a] << " = jugador " << a + 1 << endl;
	}
	//muestra las intrucciones
	cout << endl << "instrucciones:" << endl << endl;
	cout << "como ganar: el primer jugador que logre atravezar todo el tablero hasta la casilla final gana" << endl;
	cout << "como jugar: presiona 1 para tirar los dados, tu jugador avanzara automaticamente las casilla indicadas, si el jugador cae en una escalera(letra mayuscula) subira hasta el otro extremo, y si cae en una serpiente(letra minuscula) bajara hasta el otro extremo." << endl;
}


//FUNCION QUE EJECUTA EL JUEGO


void juego(int njugadores, int cordjugadores[NJUG][CORD], int tablero[FILA][COLUM], char tablerov[FILA][COLUM], const char tableroO[FILA][COLUM], char jugadores[NJUG], stats &st)
{
	int x2, y2, dados, juga, b, ban = 0, ganar = 1, rep = 1;
	juga = 0;
	tablerof(tablerov,cordjugadores);	
	//cliclo que repite todo hasta que alguien gane
	while(ganar == 1)
	{	
		juga++;
		//repite el proceso de 1 turno por cada jugador
		for(int a = 0; a < njugadores; a++)
		{
			//se guarda la posicion de los jugadores antes de moverse
			x2 = cordjugadores[a][1];
			y2 = cordjugadores[a][0];

			//se tiran los dados
			cout << "turno del jugador: " << a + 1 << endl << endl;
			do
			{
				//verifica si el usuario tira los dados, o sale
				cout << endl << "tira los dados ingresando 1 o 0 para salir" << endl;
				cin >> b;
				if(cin.fail())
				{
					cin.clear();
					cin.ignore();
					b = 2;
				}
				if(b == 1)
				{
					rep = 0;	
				}
				else if(b == 0)
				{
					ganar = 0;
					cout << "juego terminado" << endl;
					rep = 0;
					ban = 1;
				}
				else
				{
					cout << "opcion invalida" << endl;
				}
			}
			while(rep == 1);

			//se sale del juego
			if(ban == 1)
			{
				ban = 0;
				break;
			}

			//se tiran los dados
			dados = fdados();
			cout << "dados: " << dados << endl;
		
			// logica del juego

			//avanza el numero de dados
			avanza(cordjugadores, dados, a);

			//detecta cuando un jugador sobrepasa la casilla final y lo regresa
			if(cordjugadores[a][0] > 9)
			{
				cordjugadores[a][0] = 9;
				cordjugadores[a][1] = cordjugadores[a][1] + 1;
			}

			//muestra la casilla en la que cayo al avanzar
			if(cordjugadores[a][0] % 2 == 1)
			{
				cout << "el jugador " << a + 1 << " avanzo hacia la casilla " << (cordjugadores[a][0] * 10) + ((10 - cordjugadores[a][1])) << endl;
			}
			else
			{
				cout << "el jugador " << a + 1 << " avanzo hacia la casilla " << (cordjugadores[a][0] * 10) + (cordjugadores[a][1] + 1) << endl; 
			}

			if(tablero[cordjugadores[a][0]][cordjugadores[a][1]] > 13)
			{
				st.serp[a]++;
			}
			else if(tablero[cordjugadores[a][0]][cordjugadores[a][1]] > 0)
			{
				st.esca[a]++;
			}

			//baja o sube por las serpientes y escaleras
			serpientesEscaleras(cordjugadores, tablero, a);
	

			//detecta cuando un jugador gane
			if(cordjugadores[a][0] == 9 && cordjugadores[a][1] == 0)
			{
				//mensaje de victoria
				cout << "el jugador numero: " << a + 1 << " ha ganado" << endl;
				if(juga > st.mv)
				{
					st.mv = juga;
					st.jmv = a + 1;
				}
				st.vict[a]++;

				//termina el ciclo que se repite hasta que alguien gane
				ganar = 0;

				//termina el juego instantaneamente
				break;
			}

			//reestablece la casilla en la que estaba el jugador antes de moverse
			tablerov[y2][x2] = tableroO[y2][x2];

			//muestra el tablero despues de que el jugador se haya movido
			tablerof(tablerov,cordjugadores);	

		}
	}
	//guarda estadisticas del jugador que cayo en mas serpientes y el que cayo en mas escaleras
	for(int x = 0; x < njugadores; x++)
	{
		if(st.serp[x] > st.ms)
		{
			st.ms = st.serp[x];
			st.jms = x * 1;
		}
		if(st.esca[x] > st.me)
		{
			st.me = st.esca[x];
			st.jme = x + 1;
		}
	}
}

void estadisticas(stats st)
{
	cout << "las estadisticas son:" << endl;
	cout << "victoria mas rapida: " << st.mv << " jugadas, por el jugador numero " << st.jmv << endl << endl;

	cout << "estadisticas del jugador 1(#):" << endl;
	cout << "numero de victorias: " << st.vict[0] << endl;
	cout << "serpientes en las que cayo: " << st.serp[0] << endl;
	cout << "escaleras en las que cayo: " << st.esca[0] << endl << endl;

	cout << "estadisticas del jugador 2($):" << endl;
	cout << "numero de victorias: " << st.vict[1] << endl; 
	cout << "serpientes en las que cayo: " << st.serp[1] << endl;
	cout << "escaleras en las que cayo: " << st.esca[1] << endl << endl;

	cout << "estadisticas del jugador 3(%):" << endl;
	cout << "numero de victorias: " << st.vict[2] << endl;
	cout << "serpientes en las que cayo: " << st.serp[2] << endl;
	cout << "escaleras en las que cayo: " << st.esca[2] << endl << endl;

	cout << "estadisticas del jugador 4(&):" << endl;
	cout << "numero de victorias: " << st.vict[3] << endl;
	cout << "serpientes en las que cayo: " << st.serp[3] << endl;
	cout << "escaleras en las que cayo: " << st.esca[3] << endl << endl;

	cout << "jugador que cayo en mas serpientes: " << st.jms << " en " << st.ms << " serpientes" << endl;
	cout << "jugador que cayo en mas escaleras: " << st.jme << " en " << st.me << " escaleras" << endl;
}


//EL INT MAIN


int main()
{
	//matriz de la logica del juego
	int tablero[FILA][COLUM] = {	{0,  1,  0,  0,  0,  0,  0, 14,  0,  0},//->1
					{0,  0,  3,  0, 15,  0,  0,  0,  2,  0},//<-2
					{0,  4,  0,  0,  5,  0,  0, 16,  0,  0},//->3
					{0,  7,  0, 17,  0,  0,  6,  0,  0,  0},//<-4
					{0,  0,  8,  0, 18,  0,  0,  0,  0,  9},//->5
					{0,  0,  0, 19,  0,  0, 10,  0,  0,  0},//<-6
					{0, 20,  0,  0,  0, 21,  0, 22,  0,  0},//->7
					{24, 0, 23,  0,  0,  0,  0, 11,  0,  0},//<-8
					{0,  0, 12,  0,  0,  0, 25,  0,  0,  0},//->9
					{0, 26,  0,  0,  0,  0, 13,  0,  0,  0}};//<-10

	//matriz visual del juego
	const char tableroO[FILA][COLUM] = {	{'+','A','_','a','_','_','_','a','A','_'},//->1
					{'c','_','C','_','b','_','_','_','B','b'},//<-2
					{'C','D','B','_','E','D','_','c','_','E'},//->3
					{'F','G','_','d','_','_','F','d','_','_'},//<-4
					{'f','e','H','G','e','H','_','_','_','I'},//->5
					{'_','g','I','f','_','_','J','_','_','_'},//<-6
					{'_','g','h','i','j','h','J','i','_','_'},//->7
					{'k','l','j','K','k','_','_','K','_','_'},//<-8
					{'_','_','L','m','_','_','l','_','_','_'},//->9
					{'W','m','M','_','_','_','M','_','L','_'}};//<-10
			
	//estadisticas se guardan aqui
	struct stats st = {0, 0, 0, 0, 0, 0, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}};
	//matriz que guarda el tablero original
	char tablerov[FILA][COLUM];
	//arreglo que guarda los jugadores
	char jugadores[NJUG] = {'#','$','%','&'};
	//arreglo que guarde las coordenadas de cada jugador
	int cordjugadores[NJUG][CORD] = {	{-1,-1},
	    					{-1,-1},
						{-1,-1},
						{-1,-1}};
	//variables del programa
	int njugadores = 0, op, rep = 1;
	

	//se establece la semilla del dado
	srand(time(NULL));
	
	//guarda el tablero visual en el tablero original para que no se pierda cuando avancen los jugadores 
	for(int i = 0; i < FILA; i++)
	{
		for(int j = 0; j < COLUM; j++)
		{
			tablerov[i][j] = tableroO[i][j];
		}
	}
	do
	{
		cout << "bienvenidos al juego de serpientes y escaleras" << endl;
		cout << "1-instrucciones y simbologia" << endl;
		cout << "2-elegir numero de jugadores" << endl;
		cout << "3-jugar" << endl;
		cout << "4-estadisticas" << endl;
		cout << "5-salir" << endl;
		cin >> op;
		
		if(cin.fail())
		{
			cin.clear();
			cin.ignore();
			op = 6;
		}
		switch(op)
		{
			case 1:
				//se muestra la simpologia junto al tablero
				simbologia(njugadores, jugadores, tablerov);
				cout << endl;
				break;
			case 2:
				//se ingresa los jugadores
				njugadores = njugadoresf();
				cout << endl;
				break;
			case 3:
				if(njugadores > 1)
				{
					for(int x = 0; x < njugadores; x++)
					{
						for(int y = 0; y < CORD; y++)
						{
							cordjugadores[x][y] = 0;
						}
					}

					//inicia el juego y no para hasta que alguien gane
					juego(njugadores, cordjugadores, tablero, tablerov, tableroO, jugadores, st);
					for(int y = 0; y < NJUG; y++)
					{
						for(int x = 0; x < CORD; x++)
						{
							cordjugadores[y][x] = -1;
						}
					}
				}
				else
				{
					cout << "ingresa cantidad de jugadores primero" << endl;
				}
				cout << endl;
				break;
			case 4:
				//muestra las estadisticas
				estadisticas(st);
				cout << endl;
				break;
			case 5:
				//sale del programa
				cout << "saliendo del programa adios" << endl;
				rep = 0;
				break;
			default:
				//mensaje de error
				cout << "opcion incorrecta introduce una opcion entre las opciones" << endl;
				break;
		}
	}
	while(rep == 1);
	return 0;
}	
