#include <iostream>
#include <conio2.h>
#include <ctime>
using namespace std;

const int columnas = 10;
const int filas = 5;

const int limite_derecha = 95;
const int limite_izquierda = 25;
const int limite_altura = 25;

class Entidades{
	
protected:
	
	int posX;
	int posY;
	int posX_anterior;
	int posY_anterior;
	
	char forma;
	
public:
	
	Entidades(int x,int y,char objeto){
		
		posX = x;
		posY = y;
		
		posX_anterior = posX;
		posY_anterior = posY;
		
		forma = objeto;
		
	}
	
	void dibujar(){
		
		gotoxy(posX_anterior,posY_anterior);
		cout<<" ";
		
		gotoxy(posX,posY) ;
		cout<<forma;	
		
	}
		
	int devolver_x(){
		return posX;
	}
	int devolver_y(){
		return posY;
	}
};//clase entidades++++++++++++++++++++++++++++++++++++++++++++++++++++++++

class Jugador : public Entidades{
	
private:
	
	int velocidad;
	int vidas;
	
public:
	
	bool vivo;
	
	Jugador(int posicion_x, int posicion_y,char objeto) : Entidades(posicion_x,posicion_y,objeto){
		
		velocidad = 1; 
		vidas = 3;
		vivo = true;
	}
	
	void movimiento(int tecla){
		
		posX_anterior = posX;
		
		if ((tecla == 68 || tecla == 100)&& posX<limite_derecha){ posX += velocidad; } 
		
		else if((tecla == 65 || tecla == 97)&& posX>limite_izquierda){ posX -= velocidad; }
		
	}
	void dibujar(){
		
		Entidades::dibujar();
		
		gotoxy(10,1);
		cout<<"Vidas : "<<vidas<<endl;
	}
	void muerto(){
		
		vidas--;
		
		if(vidas<=0){ vivo = false;	}
		
	}
};//clase jugador ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

class Enemigo : public Entidades{
	
private:
	
	int velocidad;
	int direccion;
	int vidas;
	
	bool limite_procesado;
	
public:
	
	bool vivo;
	
	Enemigo() : Entidades(0,0,' '){
		
		vivo = true;
		limite_procesado = false;
		velocidad = 1;
		direccion = 1;
	}
	
	void inicializacion(int x,int y,int cantidad_vidas,char objeto){
		
		posX = x;
		posY = y;
		posX_anterior = posX;
		posY_anterior = posY;
		
		vidas = cantidad_vidas;
		forma = objeto;
		
	}
		
	void movimiento(){
		
		
		posX_anterior = posX;
		posY_anterior = posY;
		
		posX += velocidad * direccion;
		
		
	}
		
	void limite(){
		
		posX_anterior = posX;
		posY_anterior = posY;
		direccion *= -1;
		posY++;
	}
		
	bool limitacion(){
		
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
	void dibujar(){
		
		if(vivo){
		
			Entidades :: dibujar ();
			
			posY_anterior = posY;
			posX_anterior = posX;
		}
	}
		
	void muerto(){
	
		vidas--;
		if(vidas<=0){
			
			vivo = false;	
		}
		
	}
		
	bool estado(){
		
	    return vivo;
	}
};

//Clase enemigo ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class Disparo : public Entidades{
	
private:
	
	
	int posicion_inicial;
	int velocidad;
	int direccion;
	
public:
	
	Disparo(int pos_inc_x,int pos_inc_y,int guia,char objeto): Entidades(pos_inc_x,pos_inc_y,objeto){
		
		direccion = guia;
		velocidad = 1;
		posicion_inicial = 0;
	};
	
	void posicion_inicializada(int x, int y){
		
		posX = x;
		posY = y;
		
		posX_anterior = posX;
		posY_anterior = posY;
		
	}
		
	void movimiento(){
		
		posY_anterior = posY;
		posY += velocidad * direccion;
		
	}
		
	void dibujar(){
		
		Entidades::dibujar();	
		
	}
		
	void reinicio_posicion(){
		
		gotoxy (posX,posY);
		cout<<" ";
		
		posY = posicion_inicial;
	}
		
	bool limita(){
		
		if(direccion == -1){
			
			return posY<= 5;
		}
		else{
			
			return posY>=limite_altura;
		}
	}
};



//clase disparo+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class Tiempo{
	
private:
	
	clock_t inicio;
	int ciclos;
	
public:
	
	Tiempo(int mili_segundos){
		
		ciclos = mili_segundos;
		inicio = clock();
		
	}
	
	bool intervalo(){		
		clock_t contador = clock();
		
		if((contador - inicio) * 1000 / CLOCKS_PER_SEC >= ciclos){
			
			inicio = contador;
			return true;
		}
		
		return false;
	};
		
	void cambio_velocidad(int nuevo_ciclo){
		
		ciclos = nuevo_ciclo;
	}
};
//clase tiempo +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
	
bool columna_destruidad(Enemigo fila[][columnas],int columna){
	
	for(int k=filas-1;k>=0;k--){
		
		if(fila[k][columna].estado()){
			return true;
		}
		
	}
	return false;
}
	
void movimiento_disparo(Enemigo enemigo_seleccionado[filas][columnas], Disparo& disparo){
	
	for(int l=0;l<columnas;l++){
		
		int columna_seleccionada = rand()%columnas-1;
		
		if(columna_destruidad(enemigo_seleccionado,columnas)){
			
			
			for(int m=filas-1;m>=0;m--){
				
				if(enemigo_seleccionado[m][columna_seleccionada].estado()){
					
					
					disparo.posicion_inicializada(enemigo_seleccionado[m][columna_seleccionada].devolver_x(),enemigo_seleccionado[m][columna_seleccionada].devolver_y()+1);
					
					return;
				}
				
			}
		}
	}
	
}
	
	


int main(int argc, char *argv[]) {
	
	int vidas[filas] = {3,2,2,1,1};
	char formas[filas] = {'M','V','N','W','E'};
	
	bool disparo = false;
	bool activar = false;
	bool bloque_baja = false;
	bool disparo_activo = false;
	
	Jugador jugador(25,25,'X');
	
	Disparo disparo_jugador(0,0,-1,'|');
	Disparo disparo_enemigo(0,0,1,'O');
	
	Enemigo enemigos_1[filas][columnas];
	
	Tiempo tiempo_jugador(100);
	Tiempo tiempo_enemigo(300);
	Tiempo tiempo_disparo_enemigo(200);
	
	for(int a=0;a<filas;a++){
		
		for(int b=0;b<columnas;b++){
		
			enemigos_1[a][b].inicializacion(((b*3) + 10),((a*2)+3),vidas[a],formas[a]);
		}
		
	}
	
	srand(time(NULL));
	
	while(true){
		
		if(tiempo_jugador.intervalo()){
			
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
				
					movimiento_disparo(enemigos_1,disparo_enemigo);
				    disparo_activo = true;
			    }
			
			    if(disparo_activo){
				   
					if(tiempo_disparo_enemigo.intervalo()){
						
						disparo_enemigo.movimiento();
					}
					
				    disparo_enemigo.dibujar();
					
				
					if(disparo_enemigo.devolver_x() == jugador.devolver_x() && disparo_enemigo.devolver_y() == jugador.devolver_y()){
					
						jugador.muerto();
				    }
					
					if(disparo_enemigo.limita()){
					
						disparo_enemigo.reinicio_posicion();
						disparo_activo = false;
					
				   }
					
			    }
		}
	}		
	return 0;
}
