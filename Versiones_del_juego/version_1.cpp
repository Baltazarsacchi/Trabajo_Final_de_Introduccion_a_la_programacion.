#include <iostream>
#include <conio2.h>
#include <ctime>
using namespace std;

class Entidades{
	
protected:
	
	int posX;
	int posY;
	int posX_anterior;
	int posY_anterior;
	
public:
	
	Entidades(int x,int y){
		
		posX = x;
		posY = y;
		
		posX_anterior = posX;
		posY_anterior = posY;
		
	}
	
	void dibujar(char forma){
		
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
			};
};//clase entidades++++++++++++++++++++++++++++++++++++++++++++++++++++++++

class Jugador : public Entidades{
	
private:
	
	int velocidad = 1;
	
public:
	
	Jugador(int posicion_x, int posicion_y) : Entidades(posicion_x,posicion_y){}
	
	void movimiento(int tecla){
		
		
		posX_anterior = posX;
		
		if (tecla == 77){
			
			posX += velocidad;
			
		}
		else if(tecla == 75){
			
			posX -= velocidad;
		}
		
		
	}
		void dibujar(){
			
			Entidades::dibujar('X');
		}
			
			int salida(int valor){
				if(valor == 1){
					
					return posX;
					
				}
				else{
					
					return posY;
				}
				
			}
				
};//clase jugador ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

class Enemigo : public Entidades{
	
private:
	
	int velocidad;
	int direccion;
	int limite_derecha;
	int limite_izquierda;
	int limite_altura;
	
	bool limite_procesado;
	
public:
	
	bool vivo;
	
	Enemigo() : Entidades(0,0){
		
		vivo = true;
		limite_procesado = false;
		velocidad = 1;
		direccion = 1;
	}
	
	void inicializacion(int x,int y,int limite_ancho, int limite_alto){
		
		posX = x;
		posY = y;
		
		posX_anterior = posX;
		posY_anterior = posY;
		
		limite_derecha = limite_ancho;
		limite_altura = limite_alto;
		limite_izquierda = 1;
		
	}
		
		void movimiento(){
			
			
			posX_anterior = posX;
			posY_anterior = posY;
			
			posX += velocidad * direccion;
			
			
		}
			
			void limite(){
				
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
			
		Entidades :: dibujar ('W');
		posY_anterior = posY;
		posX_anterior = posX;
		}
	}
	
	void muerto(){
		vivo = false;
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
	
	Disparo(int pos_inc_x,int pos_inc_y,int guia): Entidades(pos_inc_x,pos_inc_y){
		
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
		
		Entidades::dibujar('O');	
		
	}
	
	void reinicio_posicion(){
		
		gotoxy (posX,posY);
		cout<<" ";
		
		posY = posicion_inicial;
	}
	
	bool limita(int limite){
		
		if(direccion == -1){
			
			return posY<= limite;
		}
		else{
			
			return posY>=limite;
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

int elegir_enemigo(Enemigo eleccion_enemigo[], int cantidad_enemigos);
void movimiento_disparo(Enemigo enemigo_seleccionado[], Disparo& disaparo, int cantidad);
bool fila_destruidad(Enemigo fila[],int cantidad);

int main(int argc, char *argv[]) {
	
	const int cantidad = 8;
	int limite = 1;
	int tecla;
	
	bool mano = true;
	bool disparo = false;
	bool activar = false;
	bool bloque_baja = false;
	bool disparo_activo = false;
	
	Jugador x(25,20);
	
	Disparo z (0,0,-1);
	Disparo disparo_enemigo(0,0,1);
	
	Enemigo enemigos_1[cantidad];
	
	Tiempo cronometro_1(25);
	Tiempo cronometro_2(350);
	Tiempo cronometro_3(250);
	
	for(int i=0;i<cantidad;i++){
		
		enemigos_1[i].inicializacion(((i*3) + 10),5, 30, 25);
	}
	
	srand(time(NULL));
	
	while(mano){
		
		if(cronometro_1.intervalo()){
			
			if(cronometro_2.intervalo()){
				
				activar = false;
				
				for(int y=0;y<cantidad;y++){
					
					if(enemigos_1[y].limitacion()){
						
						activar = true;
						break;
					}
					
				}
				
			    if(!disparo_activo && !fila_destruidad(enemigos_1,cantidad)){
					
					movimiento_disparo(enemigos_1,disparo_enemigo,cantidad);
					disparo_activo = true;
					
				}
				
				if(activar && !bloque_baja){
					
					for(int t=0;t<cantidad;t++){
						
						enemigos_1[t].limite();
					}
					
					bloque_baja = true;
				}
				
				for(int m = 0;m<cantidad;m++){
					
					if(!activar){
						
						bloque_baja = false;
						enemigos_1[m].movimiento();
					}
					
					enemigos_1[m].dibujar();
				}
				
			}
			
			if(kbhit()){
				tecla = getch();
			}
			x.movimiento(tecla);
			x.dibujar();
			
			
			
			if(!disparo && tecla == 32){
				z.posicion_inicializada(x.salida(1), x.salida(2));
				disparo = true;
			}
			
			if(disparo){
				
				z.movimiento();
				z.dibujar();
				
				for(int p=0;p<cantidad;p++){
					if(enemigos_1[p].vivo ){
						
						if(z.devolver_x() == enemigos_1[p].devolver_x() && z.devolver_y() == enemigos_1[p].devolver_y()){
							
							
							enemigos_1[p].muerto();
							
							z.reinicio_posicion();
							disparo = false;
							break;
						}
					}
				
				}
				
				if(z.limita(limite)){
					
					z.reinicio_posicion();
					disparo = false;
				}
			}
			if(cronometro_3.intervalo()){
			
				if(disparo_activo){
				
					disparo_enemigo.movimiento();
				    disparo_enemigo.dibujar();
				 
				    if(disparo_enemigo.limita(26)){
					
						disparo_enemigo.reinicio_posicion();
					    disparo_activo = false;
					
				    }
				
			}
			}
			
		}
		tecla = -1;
	}
	
	
	
	return 0;
}


int elegir_enemigo(Enemigo eleccion_enemigo[], int cantidad_enemigos){
	
	int activos[8];
	int vivos_total = 0;
	
	for(int i=0;i<cantidad_enemigos;i++){
		
		if(eleccion_enemigo[i].estado()){
			
			activos[vivos_total] = i;
			vivos_total++;
			
		}
	}
	
	if(vivos_total == 0){
		
		return -1;
	}
	
	return activos[rand()% vivos_total];
	
	
}

void movimiento_disparo(Enemigo enemigo_seleccionado[], Disparo& disaparo, int cantidad){
	
	int posicion_disparo_enemigo;
	posicion_disparo_enemigo = elegir_enemigo(enemigo_seleccionado,cantidad);
	
	if(posicion_disparo_enemigo != -1){
		
		disaparo.posicion_inicializada(enemigo_seleccionado[posicion_disparo_enemigo].devolver_x(),enemigo_seleccionado[posicion_disparo_enemigo].devolver_y()+1);
		
		disaparo.dibujar();
	}
}

bool fila_destruidad(Enemigo fila[],int cantidad){
		
	for(int i =0;i<cantidad;i++){
			
		if(fila[i].estado()){
			
			return false;
		}
	}
	return true;

}
