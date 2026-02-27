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
	int color;
	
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
		
		if(vidas<=0){ 
			vivo = false;	
		}
		else{ 
			
			activo_parpadeo = true;
			parpadeo = 12;
		}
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
		direccion = 1;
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
			
			if(!limite_procesado && (posX <= limite_izquierda || posX>=limite_derecha)){
				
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
			
			Entidades :: dibujar();
		}
	}
	void muerto(){//Funcion que sirve para descontar vidas por cada golpe que le dan al enemigo.
		
		vidas--;
		if(vidas<=0){
			
			vivo = false;	
			
			gotoxy(posX_anterior,posY_anterior);
			cout<<" ";
			gotoxy(posX,posY);
			cout<<" ";
		}
	}
};

class Disparo : public Entidades{//Clase hija que controla al disparo.
	
private:
	
	int velocidad;
	int direccion;
	
public:
	
	bool activo;
	
	Disparo(int pos_inc_x,int pos_inc_y,int guia,int color_disparo,char objeto): Entidades(pos_inc_x,pos_inc_y,color_disparo,objeto){//Inicializacion de variable y posicion  base.
		
		direccion = guia;
		velocidad = 1;
		activo = false;
	};
	
	void posicion_inicializada(int x, int y){//Funcion que hace que el disparo inicialice en una posicion espesifica.
		
		posX = x;
		posY = y;
		
		posX_anterior = posX;
		posY_anterior = posY;
		activo = true;
		
	}
		
	void movimiento(){//Funcion que le da movimiento al disparo;
		
		posY_anterior = posY;
		posY += velocidad * direccion;
		
	}
	
	void dibujar(){//Funcion que dibuja el disparo
		
		if(activo){
		
			Entidades::dibujar();
		}
		
	}
	void reinicio_posicion(){//Funcion que reinicia la posicion a la base
	
		gotoxy (posX_anterior,posY_anterior);
		cout<<" ";
		gotoxy (posX,posY);
		cout<<" ";
		
		activo = false;
	}
	bool limita(){//Pregunta si el disparo salio de los limites del juego.
	
		if(direccion == -1){ return posY<=3; }
		else { return posY>= limite_altura+2; }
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
	
class Juego{//Clase que controla el estado general del juego
	
private:
	
	Enemigo enemigo[filas][columnas];
	Jugador jugador;
	Disparo disparo_jugador;
	Disparo disparo_enemigo;
	
	Pantallas pantalla;
	Tiempo tiempo_juego;
	Tiempo tiempo_enemigo;
	Tiempo tiempo_disparo_enemigo;
	
	int puntos;
	
	bool bajan;
	bool pantalla_inicio;
	bool fin_del_juego;
	bool victoria;
	bool en_juego;
	
public: 
	
	Juego(): jugador(25,25,9,'X'),disparo_jugador(0,0,-1,3,'|'),disparo_enemigo(0,0,1,4,'O'),tiempo_juego(50),tiempo_enemigo(300),tiempo_disparo_enemigo(200){//Inicializacion de variables y objetos del juego.
		
		bajan = false;
		pantalla_inicio = true;
		fin_del_juego = false;
		victoria = false;
		en_juego = false;
		puntos = 0;
		inicializar_enemigos();
		
	}
	
	void inicializar_enemigos(){ //Inicializa a los enemigos.
		
		int vidas[filas] = {3,2,1,1};//Vidas de los enemigos.
		int color_enemigo[filas] = {9,10,11,12};//Color de cada enemigp
		char formas[filas] = {'M','V','N','W'};//Caracter de cada enemigo.
		for(int y=0; y<filas;y++){
			
			for(int x=0;x<columnas;x++){
				
				
				enemigo[y][x].inicializacion(((x*3) + 30),((y*2)+4),vidas[y],color_enemigo[y],formas[y]);
			}
		}
	}
	
	void accion_jugador(){//Funcion que controla los estados del jugador.
		
		
		if(kbhit()){
			
			int tecla = getch();
			
			
			jugador.movimiento(tecla);
			
			if(tecla==32 && !disparo_jugador.activo){
				
				disparo_jugador.posicion_inicializada(jugador.devolver_x(), jugador.devolver_y()-1);
				
			}			
		}
	}
	
	void movimientos(){//Funcion que da movimiento a los disparos y los enemigos.
		
		if(tiempo_juego.intervalo()){
			
			if(disparo_jugador.activo){
				
				disparo_jugador.movimiento();
				
				if(disparo_jugador.limita()){
					
					disparo_jugador.reinicio_posicion();
				}
			}
			if(tiempo_enemigo.intervalo()){
				
				for(int c=0;c<filas;c++){
					
					for(int d=0;d<columnas;d++){
						
						if(enemigo[c][d].limitacion()){
							
							bajan = true;
							break;
						}
					}
				}
				if(bajan){
					for(int e=0;e<filas;e++){
						
						for(int f=0;f<columnas;f++){
							
							enemigo[e][f].limite();
						}
					}
					
					bajan = false;
				}
				else{
				
				    for(int y=0;y<filas;y++){
					
					    for(int x=0;x<columnas;x++){
						
						    if(enemigo[y][x].vivo){
							
								enemigo[y][x].movimiento();
							}
					    }
				    }
				}
			}	
		}
	}
		
	bool elegir_enemigo_disparo(int& x, int& y){//Funcion que selecciona desde que enemigo sale el disparo_enemigo.
	
		for(int i = 0;i<columnas;i++){
			
			int columna_seleccionada = rand()%columnas;
			
			for(int m = filas-1;m>=0;m--){
				
				if(enemigo[m][columna_seleccionada].vivo){
					
					x = enemigo[m][columna_seleccionada].devolver_x();
					y = enemigo[m][columna_seleccionada].devolver_y();
					return true;
				}
			}
		}
	return false;
	}
		
	void colision_disparos_jugador(){ //Funcion que se asegura de si colisono el disparo del jugdor en algun enemigo.
		
		for(int y = 0;y<filas;y++){
			for(int x=0;x<columnas;x++){
				
				if(enemigo[y][x].vivo && disparo_jugador.activo){
					
					if(disparo_jugador.devolver_x() == enemigo[y][x].devolver_x() &&  disparo_jugador.devolver_y() == enemigo[y][x].devolver_y()){
						
						enemigo[y][x].muerto();
						disparo_jugador.reinicio_posicion();
						puntos += 100;
					}
					
				}
				
			}
		}
	}	
	void colision_disparos_enemigo(){
		if(disparo_enemigo.activo){
			
			if(disparo_enemigo.devolver_x() == jugador.devolver_x() && disparo_enemigo.devolver_y() == jugador.devolver_y()){
				
				
				jugador.muerto();
				disparo_enemigo.reinicio_posicion();
				if(!jugador.vivo){
					
					fin_del_juego = true;
				}
			}
		}
	}
	
	bool llega_al_limite(){//Funcion que controla si el enemigo llego a la misma posicion en Y que la que tiene el Jugador.
		
		for(int y = filas - 1;y>=0;y-- ){
			
			for(int x = 0; x<columnas;x++){
				
				if(enemigo[y][x].vivo && enemigo[y][x].devolver_y() >= limite_altura){
					
					return true;
				}
			}
			
		}
		return false;
	}
	
	void salidas_en_pantalla(){//Dibuja todos los estados del juego cuando no esta en alguna pantalla.
		
		
		for(int y=0;y<filas;y++){
			for(int x=0;x<columnas;x++){
				
				enemigo[y][x].dibujar();
			}
			
		}
		
		jugador.dibujar();
		
		if(disparo_enemigo.activo){
			disparo_enemigo.dibujar();
		}
		if(disparo_jugador.activo){
			disparo_jugador.dibujar();
		}
		
		pantalla.textos_escritos(5,1,15,"Puntos: ");
		pantalla.dibujar_numeros(13,1,15,puntos);
		
		pantalla.textos_escritos(5,2,15,"Vidas: ");
		pantalla.dibujar_numeros(12,2,15,jugador.vidas);
		
	}
	void actualizacion_pantalla(){//Muestra en patalla los objetos segun el estado en que se encuentre
		
		if(pantalla_inicio){//Muestra pantalla de inicio.
			
			pantalla.textos_escritos(50,10,2,"Trabajo Final");
			pantalla.textos_escritos(56,11,2,"De");
			pantalla.textos_escritos(43,12,2,"Introduccion a la programacion");
			pantalla.textos_escritos(47,13,15,"Alumno: Baltazar Sacchi");
			
			pantalla.textos_escritos(30,18,10,"INSTRUCCIONES :");
			pantalla.textos_escritos(35,20,15,"- Movimiento con 'A' y 'D'.");
			pantalla.textos_escritos(35,21,15,"- Disparo con 'Barra espaciadora'.");
			pantalla.textos_escritos(35,23,15,"Presione 'enter' para iniciar el juego.");
			
			int tecla = getch();
			
			if(tecla == 13){//Si presiona "Enter" se limpia la pantalla y se dibujan los limites.
				
				pantalla.limpiar_pantalla();
				pantalla.limites();
				en_juego = true;
				pantalla_inicio = false;
				pantalla.limpiar_pantalla();
				pantalla.limites();
			}
		}
		if(fin_del_juego){//Pantalla de cuando perdes.
			
			pantalla.textos_escritos(55,15,12,"Fin del juego");
			pantalla.textos_escritos(56,16,15,"Puntos : ");
			pantalla.dibujar_numeros(65,16,15,puntos);
			pantalla.textos_escritos(44,17,12,"Presione 'R' para reiniciar el nivel");
			
			int tecla = getch();
			if(tecla == 'R' || tecla == 'r'){//Cuando el jugador presiona la tecla "R" limpia la pantalla, dibuja los limites, reinicia la posicion de los disparos, reinicia la posicion del jugador, reinicia el contador de punto y reinicia la posicion de los enemigos.
				
				pantalla.limpiar_pantalla();
				pantalla.limites();
				
				jugador.reinicio();
				disparo_jugador.activo = false;
				inicializar_enemigos();
				disparo_enemigo.activo = false;
				puntos = 0;
				fin_del_juego = false;
				en_juego = true;
				pantalla.limpiar_pantalla();
				pantalla.limites();
			}
			
		}
		if(victoria){//Muestra pantalla de victoria.
			
			pantalla.textos_escritos(55,15,10,"Victoria");
			pantalla.textos_escritos(56,16,15,"Puntos : ");
			pantalla.dibujar_numeros(65,16,15,puntos);
			pantalla.textos_escritos(44,17,10,"Presione 'R' para reiniciar el nivel");
			
			int tecla = getch();
			if(tecla == 'R' || tecla == 'r'){//Cuando el jugador presiona la tecla "R" limpia la pantalla, dibuja los limites, reinicia la posicion de los disparos, reinicia la posicion del jugador, reinicia el contador de punto y reinicia la posicion de los enemigos.
				
				pantalla.limpiar_pantalla();
				pantalla.limites();
				
				jugador.reinicio();
				disparo_jugador.activo = false;
				inicializar_enemigos();
				disparo_enemigo.activo = false;
				puntos = 0;
				fin_del_juego = false;
				en_juego = true;
				pantalla.limpiar_pantalla();
				pantalla.limites();
				victoria  = false;
			}
			
		}
		
		if(en_juego){//Muestra el juego.

			accion_jugador();
			movimientos();
			
			if(!disparo_enemigo.activo){//Si el disparo no esta activo, selecciona un posicion para disparar.
				
				if(tiempo_disparo_enemigo.intervalo()){
					
					int x = 0,y = 0;
					
					if(elegir_enemigo_disparo(x,y)){
						
						disparo_enemigo.posicion_inicializada(x,y+1);
					}
				}
			}
			else{//Si el disparo esta activo entonces hace que se mueva y se dibuje.
				
				if(tiempo_disparo_enemigo.intervalo()){
				
					disparo_enemigo.movimiento();
				
				    if(disparo_enemigo.limita()){//Cuando llega al limite reinicia su posicion.
						disparo_enemigo.reinicio_posicion();
				    }
				}
			}
			
			bool hay_enemigos_vivos = false;
			
			for(int i = 0;i<filas;i++){//Sirve para saber si hay por lo menos un enemigo vivo.
				for(int m = 0;m<columnas;m++){
					
					if(enemigo[i][m].vivo){
						
						hay_enemigos_vivos = true;
						break;
					}
				}
				if(hay_enemigos_vivos){ break; }
			}
			
			if(llega_al_limite()){//Si algun enemigo llega al limite el jugador pierde.
				
				fin_del_juego = true;
				en_juego = false;
			}
			
			if(!hay_enemigos_vivos){//Si no hay enemigos vivos el jugador gana
				
				victoria = true;
				en_juego = false;
				pantalla.limpiar_pantalla();
				return;
			}
			if(fin_del_juego){
				pantalla.limpiar_pantalla();
				return;
			}
			
			colision_disparos_enemigo();
			colision_disparos_jugador();
			salidas_en_pantalla();
		}
		
	}
};

int main(int argc, char *argv[]) {
	
	srand(time(NULL));
	
	Juego juego;
	
	while(true){
		
		juego.actualizacion_pantalla();
		
	}
	
	
	return 0;
}
