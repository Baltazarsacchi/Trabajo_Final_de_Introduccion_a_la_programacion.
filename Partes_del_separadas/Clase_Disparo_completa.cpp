#include <iostream>
#include <conio2.h>
#include <ctime>
using namespace std;

class Disparo{
	
private:
	
	int posX;
	int posY;
	int residuo;
	int posicion_inicial;
	int velocidad;
	
public:
	
	bool activo;
	
	Disparo();
	void activar(int posicion_x, int posicion_y);
	void movimiento();
	void dibujar();
	void reinicio_posicion();
	bool limita(int limite);
	
};

Disparo::Disparo(){
	velocidad = 1;
	activo = false;
}

void Disparo::activar(int posicion_x, int posicion_y){
	
	posX = posicion_x;
	posY = posicion_y;
	residuo = posY;
	posicion_inicial = posicion_y;
	activo = true;
	
}

void Disparo::movimiento(){
	
	if(!activo){
		return;
	}
	
	residuo = posY;
	
	gotoxy(posX,residuo);
	cout<<" ";
	
	posY -= velocidad;
	
}

void Disparo::dibujar(){
	
	if(!activo){
		return;
	}
	
	gotoxy(posX,posY);
	cout<<"X";
}


bool Disparo::limita(int limite){

	return posY<=limite;
}

void Disparo::reinicio_posicion(){
	
	gotoxy (posX,posY);
	cout<<" ";
	activo = false;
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
	
	const int max_disparos = 5;
	int limite = 1;
	int tecla;
	
	bool mano = true;
	
	Disparo x[max_disparos];
	Tiempo  cronometro(100);
	
	while(mano){
		
		if(cronometro.intervalo()){
		
			if(kbhit()){
				 
				tecla = getch();
				 
				if(tecla == 32){
				 
					for(int i = 0;i< max_disparos; i++){
						
						if(!x[i].activo){
							x[i].activar(25,50);
							break;
						}
					}
				}
		    }
			
			for(int m = 0; m<max_disparos; m++){
				
				if(x[m].activo){
					
					x[m].movimiento();
					x[m].dibujar();
					
					if(x[m].limita(limite)){
						x[m].reinicio_posicion();
					}
				}
				
				
			}
		}
		
	}
	
	
	
	return 0;
}

