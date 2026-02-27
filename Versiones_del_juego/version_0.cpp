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
	
	bool limi;
	
public:
	
	bool vivo;
	
	Enemigo() : Entidades(0,0){
		
		vivo = true;
		limi = false;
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
	
	   
			posX += velocidad * direccion;
	}
		
	void limite(){
		
		direccion *= -1;
		posY++;
	}
	
	bool limitacion(){
	
		if(vivo){
		
			if(!limi && (posX <= limite_izquierda || posX>=limite_derecha) ){
			
				limi = true;
		        return true;
		    }
		   
			if(posX > limite_izquierda && posX < limite_derecha){
			
				limi = false;
		    }
		}
		
	return false;
	
	}
	
	void dibujar(){
		
		if(vivo){
			
			Entidades :: dibujar ('M');
		    posY_anterior = posY;
			posX_anterior = posX;
		}
	}
	
	void muerto(){
		vivo = false;
	}
};

//Clase enemigo ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

class Disparo : public Entidades{
	
private:
	

	int posicion_inicial;
	int velocidad;	

public:
	
	Disparo(int pos_inc_x,int pos_inc_y): Entidades(pos_inc_x,pos_inc_y){
		
		velocidad = 1;
		posicion_inicial = 0;
	};
	
	void posicion_inicializada(int x, int y){
		
		posX = x;
		posY = y;
		
		posX_anterior = posX;
		posY_anterior = posY;
		
	}
	
	void movimiento(bool bala){
		
		posY_anterior = posY;
		posY -= velocidad;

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
		
		if(posY<= limite){
			return true;
		}
		
		return false;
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

int main(int argc, char *argv[]) {
	
	const int cantidad = 8;
	int limite = 1;
	int tecla;
	
	bool mano = true;
	bool disparo = false;
	bool activar = false;
	bool bloque_baja = false;
	
	Jugador x(25,20);
	
	Disparo z (0,0);
	
	Enemigo enemigos_1[cantidad];
	Enemigo enemigos_2[cantidad];
	Enemigo enemigos_3[cantidad];
	
	Tiempo cronometro_1(50);
	Tiempo cronometro_2(250);
	
	for(int i=0;i<cantidad;i++){
		
		enemigos_1[i].inicializacion(((i*3) + 10),5, 30, 25);
		enemigos_2[i].inicializacion(((i*3) + 10),8, 30, 25);
		enemigos_3[i].inicializacion(((i*3) + 10),11, 30, 25);
		
	}
	
	while(mano){
		
		if(cronometro_1.intervalo()){
		
			if(cronometro_2.intervalo()){
			
				activar = false;
			 
			    for(int y=0;y<cantidad;y++){
				 
					if(enemigos_1[y].limitacion() || enemigos_2[y].limitacion() || enemigos_3[y].limitacion()){
					
						activar = true;
						break;
				    }
			    }
			
			if(activar && !bloque_baja){
				
				for(int t=0;t<cantidad;t++){
					
					enemigos_1[t].limite();
					enemigos_2[t].limite();
					enemigos_3[t].limite();
				}
				
				bloque_baja = true;
			}
			
			
			
			for(int m = 0;m<cantidad;m++){
				
				if(!activar){
					
					bloque_baja = false;
					enemigos_1[m].movimiento();
					enemigos_2[m].movimiento();
					enemigos_3[m].movimiento();
				}
				
				enemigos_1[m].dibujar();
				enemigos_2[m].dibujar();
				enemigos_3[m].dibujar();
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
				
				z.movimiento(disparo);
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
					if(enemigos_2[p].vivo){
						
						if(z.devolver_x() == enemigos_2[p].devolver_x() && z.devolver_y() == enemigos_2[p].devolver_y()){
							
							
							enemigos_2[p].muerto();
							
							z.reinicio_posicion();
							disparo = false;
							break;
						}
					}
					
					if(enemigos_3[p].vivo){
						
						if(z.devolver_x() == enemigos_3[p].devolver_x() && z.devolver_y() == enemigos_3[p].devolver_y()){
							
							
							enemigos_3[p].muerto();
							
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
		
		}
		tecla = -1;
	}
	
	
	
	return 0;
}

