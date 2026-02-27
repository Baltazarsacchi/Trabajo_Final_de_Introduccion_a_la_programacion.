#include <iostream>
#include <conio2.h>
#include <ctime>
using namespace std;

//Valores globales que uso {

const int columnas = 10;
const int filas = 4;

const int limite_derecha = 95;
const int limite_izquierda = 25;
const int limite_altura = 25;

//}

class Entidades{ //Clase padre.
	
protected:
	
	int posX;
	int posY;
	int posX_anterior;
	int posY_anterior;
	
	char forma;
	int color = 15;
	
public:
	
	Entidades(int x,int y,int color_texto,char objeto){ //Inicializacion de la posicion y guarda el caracter a dibujar y su respectivo color. 
		
		posX = x;
		posY = y;
		
		posX_anterior = posX;
		posY_anterior = posY;
		
		color = color_texto;
		
		forma = objeto;
		
	}
	
	void dibujar(){//Funcion para dibujar el caracter gurdado con su respectivo color.
		
		gotoxy(posX_anterior,posY_anterior);
		cout<<" ";
		
		textcolor(color);
		gotoxy(posX,posY) ;
		cout<<forma;	
		
	}
		
	int devolver_x(){//Devueleve la posicion en X.
		return posX;
	}
	int devolver_y(){//Devueleve la posicion en Y.
		return posY;
	}
};//clase entidades++++++++++++++++++++++++++++++++++++++++++++++++++++++++

class Jugador : public Entidades{//Clase hija y le da las acciones al jugador.
	
private:
	
	int velocidad;
	
	int parpadeo;
	bool activo_parpadeo;
	
public:
	
	int vidas;
	bool vivo;
	
	Jugador(int posicion_x, int posicion_y,int color,char objeto) : Entidades(posicion_x,posicion_y,color,objeto){//Inicializacion de la variables
		
		velocidad = 1; 
		parpadeo = 0;
		vidas = 3;
		
		activo_parpadeo = false;
		vivo = true;
	}
	
	void movimiento(int tecla){//Funcion que le da movimiento al jugador.
		
		posX_anterior = posX;
		
		if ((tecla == 68 || tecla == 100)&& posX<limite_derecha){ posX += velocidad; } 
		
		else if((tecla == 65 || tecla == 97)&& posX>limite_izquierda){ posX -= velocidad; }
		
	}
	void dibujar(){//Funcion que dibuja al jugador por cada golpe que resibe hace un parpadeo.
		
		if(activo_parpadeo){
			
			if(parpadeo % 2 == 0){
				
				Entidades::dibujar();
			}
			else{
				
				gotoxy(posX_anterior,posY_anterior);
				cout<<" ";
				gotoxy(posX,posY);
				cout<<" ";
			}
			
			parpadeo--;
			
			if(parpadeo <= 0){
				
				activo_parpadeo = false;
			}
			
			
		}
		else{
		
			Entidades::dibujar();
		}

	}
	void muerto(){//Funcion que pregunta si el jugador esta muerto o tan solo perdio una vida.
		
		vidas--;
		
		if(vidas<=1){ 
			vivo = false;	
		}
		else{ 
		
			activo_parpadeo = true;
		    parpadeo = 12;
		}
	}
	bool estado_jugador(){//Funcion que retorna el estado del jugador.
		return vivo;
	}
	void reinicio(){
		vidas = 3;
		vivo = true;
		
	}
};//clase jugador ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

class Enemigo : public Entidades{//Clase hija que controla al los enemigo.
	
private:
	
	int velocidad;
	int direccion;
	int vidas;
	
	bool limite_procesado;
	
public:
	
	bool vivo;
	
	Enemigo() : Entidades(0,0,15,' '){//inicializacion de las variables.
		
		limite_procesado = false;
		velocidad = 1;
		direccion = -1;
	}
	
	void inicializacion(int x,int y,int cantidad_vidas,int color_enemigo,char objeto){//Inicializacion de la posicion, tambien dandole un caracter y color.
		
		posX = x;
		posY = y;
		posX_anterior = posX;
		posY_anterior = posY;
		
		color = color_enemigo;
		
		vidas = cantidad_vidas;
		forma = objeto;
		
		vivo = true;
		
	}
		
	void movimiento(){//movimiento del enemigo.
		
		
		posX_anterior = posX;
		posY_anterior = posY;
		
		posX += velocidad * direccion;
		
		
	}
		
	void limite(){//Funcion que hace que el enemigo haga el efecto de bajar una casilla.
		
		posX_anterior = posX;
		posY_anterior = posY;
		direccion *= -1;
		posY++;
	}
		
	bool limitacion(){//Funcion que pregunta si el enemigo mas cercano al limite ya toco el limite.
		
		if(vivo){
			
			if(!limite_procesado && (posX <= limite_izquierda || posX>=limite_derecha) ){
				
				limite_procesado = true;
				
				return true;
			}
		
			if(posX > limite_izquierda && posX < limite_derecha){
				
				limite_procesado = false;
			}
		}
		
	    return false;
		
	}	
	void dibujar(){//Funcion que dibuja al enemigo segun si esta vivo.
		
		if(vivo){
			
			Entidades :: dibujar ();
			
			posY_anterior = posY;
			posX_anterior = posX;
		}
	}
	void muerto(){//Funcion que sirve para descontar vidas por cada golpe que le dan al enemigo.
		
		vidas--;
		if(vidas<=1){
		
			vivo = false;	
		}
	}
	bool estado(){//Funcion que retorna su estado
		
		return vivo;
	}
};

class Disparo : public Entidades{//Clase hija que controla al disparo.
	
private:
	
	
	int posicion_inicial;
	int velocidad;
	int direccion;
	
public:
	
	Disparo(int pos_inc_x,int pos_inc_y,int guia,int color_disparo,char objeto): Entidades(pos_inc_x,pos_inc_y,color_disparo,objeto){//Inicializacion de variable y posicion  base.
		
		direccion = guia;
		velocidad = 1;
		posicion_inicial = 0;
	};
	
	void posicion_inicializada(int x, int y){//Funcion que hace que el disparo inicialice en una posicion espesifica.
		
		posX = x;
		posY = y;
		
		posX_anterior = posX;
		posY_anterior = posY;
		
	}
		
	void movimiento(){//Funcion que le da movimiento al disparo;
		
		posY_anterior = posY;
		posY += velocidad * direccion;
		
	}
		
	void dibujar(){//Funcion que dibuja el disparo
		
		Entidades::dibujar();	
		
	}
		
	void reinicio_posicion(){//Funcion que reinicia la posicion a la base
		
		gotoxy (posX,posY);
		cout<<" ";
		
		posY = posicion_inicial;
	}
	bool limita(){//Pregunta si el disparo salio de los limites del juego.
		
		if(direccion == -1){
		
			return posY<= 3;
		}
		else{
			return posY>=limite_altura+1;
		}
	}
};

class Tiempo{//Clase que controla las velocidas y tiempo de los objetos en el main.
	
private:
	
	clock_t inicio;
	int ciclos;
	
public:
	
	Tiempo(int mili_segundos){//Inicializamos los contadores de tiempo y un limite de tiempo.
		
		ciclos = mili_segundos;
		inicio = clock();
		
	}
	
	bool intervalo(){//Funcion que pregunta si el contador del tiempo llego al limite del tiempo.
		clock_t contador = clock();
		
		if((contador - inicio) * 1000 / CLOCKS_PER_SEC >= ciclos){
			
			inicio = contador;
			return true;
		}
		
		return false;
	};
};

class Pantallas{//Clase para generar las pantallas del juego
	
public:
	
	void textos_escritos(int posX,int posY,int color,const char* texto){//Funcion que pide posicion, color y texto para ponerlo en pantalla.
		
		textcolor(color);
		gotoxy(posX,posY);
		cout<<texto;
	}
	void limites(){//Funcion que dibuja el limite del juego.
		
		for(int x = limite_izquierda+1;x<limite_derecha;x++){
			
			textcolor(15);
			gotoxy(x,2);
			cout<<"_";
		}
		for(int y=3;y<limite_altura;y++){
			
			textcolor(15);
			gotoxy(limite_izquierda-2,y);
			cout<<"|";
			
			textcolor(15);
			gotoxy(limite_derecha+2,y);
			cout<<"|";
		}
	}
	
	void dibujar_numeros(int posX,int posY,int color, int numero){//Funcion para poder poner valores numericos en pantalla.
		
		textcolor(color);
		gotoxy(posX,posY);
		cout<<numero;
	}
		
	void limpiar_pantalla(){//Funcion que borra todo lo que esta en pantalla
		
		for(int y=0;y<30;y++){
			
			for(int x=0;x<110;x++){
			
				gotoxy(x,y);
			    cout<<" ";
			}
			
		}
		
	}
		
};

bool columna_destruidad(Enemigo fila[][columnas],int columna){//Funcion que pregunta si en la columna seleccionada que algun elemento vivo.
	
	for(int k=filas-1;k>=0;k--){
		
		if(fila[k][columna].estado()){
			return true;
		}
		
	}
	
	return false;
}
	
bool movimiento_disparo(Enemigo enemigo_seleccionado[filas][columnas], Disparo& disparo){//Funcion que le da una posicion inicial al disparo del enemigo
	
	
	for(int l=0;l<columnas;l++){
		
		int columna_seleccionada = rand()%columnas;
		
		if(columna_destruidad(enemigo_seleccionado,columna_seleccionada)){
			
			for(int m=filas-1;m>=0;m--){
				
				if(enemigo_seleccionado[m][columna_seleccionada].estado()){
					
					
					disparo.posicion_inicializada(enemigo_seleccionado[m][columna_seleccionada].devolver_x(),enemigo_seleccionado[m][columna_seleccionada].devolver_y()+1);
					
					return true;
				}
				
			}
		}
	}
	return false;
}	

bool llega_al_limite(Enemigo enemigo[][columnas],int limite_y){//Funcion que controla si el enemigo llego a la misma posicion en Y que la que tiene el Jugador.
	
	for(int y = filas - 1;y>=0;y-- ){
		
		for(int x = 0; x<columnas;x++){
		
			if(enemigo[y][x].estado() && enemigo[y][x].devolver_y() >= limite_y){
				
				return true;
			}
		}
		
	}
	return false;
}
int main(int argc, char *argv[]) {			
	
	int vidas[filas] = {3,2,1,1};//VIdas de los enemigos.
	int color_enemigo[filas] = {9,10,11,12};//Color de cada enemigp
	char formas[filas] = {'M','V','N','W'};//Caracter de cada enemigo.
	int contador_puntos = 0;
	int tecla_pantallas;
	int enemigos_vivos;
	
	bool disparo = false;
	bool activar = false;
	bool bloque_baja = false;
	bool disparo_activo = false;
	bool pantalla_inicio = true;
	bool fin_del_juego = false;
	bool gana_jugador = false;
	
	Jugador jugador(25,25,9,'X');//Jugador inicializado
	
	//Disparos inicializados{
	Disparo disparo_jugador(0,0,-1,3,'|');
	Disparo disparo_enemigo(0,0,1,4,'O');
	//}
	
	Enemigo enemigos_1[filas][columnas];//Enemigos inicializado
	
	Pantallas pantalla;//Pantallas inicializadas
	
	
	//Tiempos inicializados{
	Tiempo tiempo_jugador(50);
	Tiempo tiempo_enemigo(300);
	Tiempo tiempo_disparo_enemigo(200);
	//}
	
	for(int a=0;a<filas;a++){
	
		for(int b=0;b<columnas;b++){
		
			enemigos_1[a][b].inicializacion(((b*3) + 30),((a*2)+4),vidas[a],color_enemigo[a],formas[a]);//Dandole una posicion de inicio, un caracter y color a los enemigos
		}
	
	}
	
	srand(time(NULL));
	
	while(true){
	
		if(pantalla_inicio){//Funcion para la pantalla de inicio.
			
			pantalla.textos_escritos(50,10,2,"Trabajo Final");
			pantalla.textos_escritos(56,11,2,"De");
			pantalla.textos_escritos(43,12,2,"Introduccion a la programacion");
			
			pantalla.textos_escritos(30,18,10,"INSTRUCCIONES :");
			pantalla.textos_escritos(35,20,15,"- Movimiento con 'A' y 'D'.");
			pantalla.textos_escritos(35,21,15,"- Disparo con 'Barra espaciadora'.");
			pantalla.textos_escritos(35,23,15,"Presione 'enter' para iniciar el juego.");
				
			tecla_pantallas = getch();
			
				if(tecla_pantallas == 13){//Si presiona "Enter" se limpia la pantalla y se dibujan los limites.
				
					pantalla.limpiar_pantalla();
					pantalla.limites();
					pantalla_inicio = false;
				}
		}
		if(fin_del_juego){//Pantalla de cuando perdes.
			
			pantalla.textos_escritos(55,15,12,"Fin del juego");
			pantalla.textos_escritos(56,16,15,"Puntos : ");
			pantalla.dibujar_numeros(65,16,15,contador_puntos);
			pantalla.textos_escritos(44,17,12,"Presione 'R' para reiniciar el nivel");
			
			tecla_pantallas = getch();
			if(tecla_pantallas == 'R' || tecla_pantallas == 'r'){//Cuando el jugador presiona la tecla "R" limpia la pantalla, dibuja los limites, reinicia la posicion de los disparos, reinicia la posicion del jugador, reinicia el contador de punto y reinicia la posicion de los enemigos.
				
				pantalla.limpiar_pantalla();
				pantalla.limites();
				
				jugador.reinicio();
				
				for(int P=0;P<filas;P++){
					
					for(int Q=0;Q<columnas;Q++){
						
						enemigos_1[P][Q].inicializacion(((Q*3) + 30),((P*2)+4),vidas[P],color_enemigo[P],formas[P]);
					}
					
				}
				
				tecla_pantallas = -1;
				contador_puntos = 0;
				fin_del_juego = false;
			}
			
		}
		if(gana_jugador){//Pantalla de victoria.
			
			pantalla.textos_escritos(55,15,10,"Ganaste");
			pantalla.textos_escritos(56,16,15,"Puntos : ");
			pantalla.dibujar_numeros(65,16,15,contador_puntos);
			pantalla.textos_escritos(44,17,10,"Presione 'R' para reiniciar el nivel");
			
			tecla_pantallas = getch();
			
			if(tecla_pantallas == 'R' || tecla_pantallas == 'r'){//Cuando el jugador presiona la tecla "R" limpia la pantalla, dibuja los limites, reinicia la posicion de los disparos, reinicia la posicion del jugador, reinicia el contador de punto y reinicia la posicion de los enemigos.
				
				pantalla.limpiar_pantalla();
				pantalla.limites();
				
				jugador.reinicio();
				
				for(int P=0;P<filas;P++){
					
					for(int Q=0;Q<columnas;Q++){
						
						enemigos_1[P][Q].inicializacion(((Q*3) + 30),((P*2)+4),vidas[P],color_enemigo[P],formas[P]);
					}
					
				}
				
				tecla_pantallas = -1;
				contador_puntos = 0;
				gana_jugador = false;
			}
			
			
			
		}
		
		if(tiempo_jugador.intervalo() && !pantalla_inicio && !fin_del_juego && !gana_jugador){//El juego solo inicializa si todo esta desactivado y el tiempo devuelve true.
			
			pantalla.textos_escritos(10,1,15,"Puntos : ");
			pantalla.dibujar_numeros(20,1,15,contador_puntos);
			pantalla.textos_escritos(10,2,15,"Vidas : ");
			pantalla.dibujar_numeros(19,2,15, jugador.vidas);
			
			enemigos_vivos = 0;
			
			for(int r=filas-1;r>=0;r--){//Se fija se hay por lo menos un enemigo con vida.
				
				for(int q=0;q<columnas;q++){
					
					if(enemigos_1[r][q].estado()){
						
						
						enemigos_vivos++;
						
					}
					
				}
				
			}
			
			if(tiempo_enemigo.intervalo()){
			
				activar = false;
				
				for(int c=0;c<filas;c++){
					
					for(int d=0;d<columnas;d++){
						
						if(enemigos_1[c][d].limitacion()){
							
							activar = true;
							break;
						}
					}
				}
					
				if(activar && !bloque_baja){
					
					for(int e=0;e<filas;e++){
						
						for(int f=0;f<columnas;f++){
						
							enemigos_1[e][f].limite();
						}
					}
					
					bloque_baja = true;
				}
				for(int g = 0;g<filas;g++){
					for(int h=0;h<columnas;h++){
						if(!activar){
							
							bloque_baja = false;
							enemigos_1[g][h].movimiento();
							
						}
						enemigos_1[g][h].dibujar();
					}
					
				}
				
			}
				
			if(kbhit()){
				int tecla = getch();
				jugador.movimiento(tecla);
				
			    if(!disparo && tecla == 32){
					
					disparo_jugador.posicion_inicializada(jugador.devolver_x(), jugador.devolver_y());
				    disparo = true;
			    }	
			}
			
			jugador.dibujar();
			
				if(disparo){
				
				disparo_jugador.movimiento();
				disparo_jugador.dibujar();
					
				for(int i=0;i<filas;i++){
					
					for(int j=0;j<columnas;j++){
						
						if(disparo_jugador.devolver_x() == enemigos_1[i][j].devolver_x() && disparo_jugador.devolver_y() == enemigos_1[i][j].devolver_y()){
							
							if(enemigos_1[i][j].estado()){
								
								contador_puntos +=100;
								enemigos_1[i][j].muerto();
								
								disparo_jugador.reinicio_posicion();
								disparo = false;
								break;
							}
							
						}
					}
				}
				
				if(disparo_jugador.limita()){
					
					disparo_jugador.reinicio_posicion();
					disparo = false;
				}
			}
			
			if(!disparo_activo){ 
				
				disparo_activo = movimiento_disparo(enemigos_1,disparo_enemigo);
				
				
			}
			
			if(disparo_activo){
				
				if(tiempo_disparo_enemigo.intervalo()){
					
					disparo_enemigo.movimiento();
					disparo_enemigo.dibujar();
				}
				
				
				
				
				if(disparo_enemigo.devolver_x() == jugador.devolver_x() && disparo_enemigo.devolver_y() == jugador.devolver_y()){
					
					
					if(!jugador.estado_jugador()){
						
						fin_del_juego = true;
						pantalla.limpiar_pantalla();
						
					}
					disparo_enemigo.reinicio_posicion();
					jugador.muerto();
					disparo_activo = false;
					
				}
				
				if(disparo_enemigo.limita()){
					
					disparo_enemigo.reinicio_posicion();
					disparo_activo = false;
					
				}
				
				
			}
			if(llega_al_limite(enemigos_1,jugador.devolver_y()-1)){
				
				fin_del_juego = true;
				pantalla.limpiar_pantalla();
			}
			
			if(enemigos_vivos == 0){
				
				pantalla.limpiar_pantalla();
				gana_jugador = true;
			}
			
			
		}
		
	}		
	return 0;
}
