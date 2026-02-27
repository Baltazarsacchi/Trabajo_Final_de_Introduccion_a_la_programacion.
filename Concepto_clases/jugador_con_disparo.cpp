#include <iostream>
#include <conio2.h>
#include <ctime>
using namespace std;

class Jugador{
	
private:
	
	
	int residuo;
	int velocidad = 1;
	
public:
	
	int posX;
	int posY;
	
	Jugador(int posicion_x, int posicion_y);
	void movimiento(int tecla);
	void dibujar();
	
};

Jugador::Jugador(int posicion_x, int posicion_y){
	
	posX = posicion_x;
	posY = posicion_y;
	
}

void Jugador::movimiento(int tecla){
	
	residuo = posX;
	
	if (tecla == 77){
		
		posX += velocidad;
		
	}
	else if(tecla == 75){
		
		posX -= velocidad;
	}
	
}

void Jugador::dibujar(){
	
	gotoxy(residuo,posY);
	cout<<" ";
	
	gotoxy(posX,posY);
	cout<<"X";
}

class Disparo{
	
private:
	
	int posX;
	int posY;
	int residuo;
	int posicion_inicial;
	int velocidad;	
public:
	
	Disparo();
	void posicion_salida(int x, int y);
	void movimiento(bool bala);
	void dibujar();
	void reinicio_posicion();
	bool limita(int limite);
	
};

Disparo::Disparo(){
	
	posX = 0;
	posY = 0;
	posicion_inicial = posY;
	velocidad = 1;
	residuo = posY;
	
}

void Disparo::posicion_salida(int x, int y){
	
	posX=x;
	posY=y;
	
	
}

void Disparo::movimiento(bool bala){
	
	residuo = posY;
	posY -= velocidad;
	
}

void Disparo::dibujar(){
	
	gotoxy(posX,residuo);
	cout<<" ";
	
	gotoxy(posX,posY);
	cout<<"^";
}


bool Disparo::limita(int limite){
	
	if(posY<= limite){
		return true;
	}
	
	return false;
}

void Disparo::reinicio_posicion(){
	
	gotoxy (posX,posY);
	cout<<" ";
	
	posY = posicion_inicial;
}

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
};


int main(int argc, char *argv[]) {
	
	int limite = 1;
	int tecla;
	
	bool mano = true;
	bool disparo = false;
	
	Jugador x(25,20);
	Disparo  z;
	Tiempo cronometro(50);
	while(mano){
		
		if(cronometro.intervalo()){
			if(kbhit()){
				tecla = getch();
				x.movimiento(tecla);
				x.dibujar();
				
				
				
				if(!disparo && tecla == 32){
					z.posicion_salida(x.posX, x.posY);
					disparo = true;
				}
				
				if(disparo){
					
					z.movimiento(disparo);
					z.dibujar();
					
					if(z.limita(limite)){
						
						z.reinicio_posicion();
						disparo = false;
					}
				}
			}
		}
		
	}
	return 0;
}

