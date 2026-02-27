#include <iostream>
#include <conio2.h>
#include <ctime>

using namespace std;

class Enemigo{
	
private:
	
	int pos_x;
	int pos_y;
	int pos_x2;
	int pos_y2;
	int limite_derecha;
	int limite_izquierda;
	int limite_altura;
	int velocidad = 1;
	int direccion = 1;
	
	bool bajar;
	
	int posicion_enemigo[5];
	int posicion_anterior[5];
	bool activos[5];
	
public:
	
	Enemigo(int x,int y,int lim_der, int lim_izq, int lim_alt,const int cantidad_enemigo){
		
		pos_x = x;
		pos_y = y;
		
		limite_derecha = lim_der;
		limite_izquierda = lim_izq;
		limite_altura = lim_alt;
		
		bajar = false;
	}
	
	void posicion(){
		
		for(int i=0;i<5;i++){
			
			posicion_enemigo[i] = 1+(i*4);
			activos[i] = true;
		}
	}
	
	void movimiento(){
		
		for(int u = 0;u<5;u++){
			
			if(posicion_enemigo[u]>=limite_derecha){
				
				if(activos[u]){
				direccion =-1;
				bajar = true;
				break;
				}
			}
			else if(posicion_enemigo[u]<=limite_izquierda){
				
				if(activos[u]){
				direccion = 1;
				bajar = true;
				break;
				}
			}
			
			
		}
		
		pos_y2=pos_y;
		
		if(bajar){
			
			pos_y++;
			bajar = false;
		}
		
		for(int l=0;l<5;l++){
			
			if(activos[l]){
			
				posicion_anterior[l] = posicion_enemigo[l];
				posicion_enemigo[l]+=direccion;
			}
		}
		
	}
		
		
void dibujar(){
		for(int m=0;m<5;m++){	
		
			if(activos[m]){
			
				gotoxy(posicion_anterior[m],pos_y2);
			    cout<<" ";
		
				gotoxy(posicion_enemigo[m],pos_y);
			    cout<<"V";
			}
		}
	}
			
bool cambio_velocidad(){
	
		if(pos_y!=pos_y2){
			
			return true;
		}
				
		return false;
		}
				
bool activo(){
		
	if(pos_y >= limite_altura){
	
		return false;
	}
					
	return true;
					
	}
					
bool limite(){
	
	for(int y = 0;y<5;y++){
		
		
		if(posicion_enemigo[y]>=limite_derecha){
			
			if(activos[y]){
				
				return true;
			}
		}
		else if(posicion_enemigo[y]<=limite_izquierda){
			
			if(activos[y]){
				
				return true;
			}
		}
	}
	return false;
	
	
}
};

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


int main(int argc, char *argv[]) {
	
	bool inicio = true;
	
	Enemigo prueba(5,5,100,1,25,5);
	Enemigo prueba_2(5,7,100,1,25,5);
	Enemigo prueba_3(5,9,100,1,25,5);
	Tiempo  cronometro(100);
	
	while(true){
		
		if(inicio){
			
			prueba.posicion();
			prueba_2.posicion();
			prueba_3.posicion();
			
			inicio = false;
			
		}
		
		if(prueba.cambio_velocidad()){
			
			cronometro.cambio_velocidad(50);
		}
		else{
			cronometro.cambio_velocidad(100);
		}
		
		if(cronometro.intervalo()){
			
			prueba.movimiento();
			prueba_2.movimiento();
			prueba_3.movimiento();
			prueba.dibujar();
			prueba_2.dibujar();
			prueba_3.dibujar();
		}
	}
	
	
	return 0;
}

