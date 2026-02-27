#include <iostream>
#include <conio2.h>
using namespace std;

class Disparo{
	
private:
	
	int posX;
	int posY;
	int residuo;
	int posicion_inicial;
	int velocidad = 1;
	
public:
	
	Disparo(int posicion_x, int posicion_y);
	void movimiento(bool bala);
	void dibujar();
	void reinicio_posicion();
	bool limita(int limite);
	
};

Disparo::Disparo(int posicion_x, int posicion_y){
	
	posX = posicion_x;
	posY = posicion_y;
	posicion_inicial = posicion_y;
	
}

void Disparo::movimiento(bool bala){
	
	residuo = posY;
	posY -= velocidad;
	
}

void Disparo::dibujar(){
	
	gotoxy(posX,residuo);
	cout<<" ";
	
	gotoxy(posX,posY);
	cout<<"X";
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



int main(int argc, char *argv[]) {
	
	int limite = 1;
	int tecla;
	bool mano = true;
	bool disparo = false;
	Disparo x(25,20);
	while(mano){
		
		if(!disparo){
		tecla = getch();
		
		if(tecla == 32){
			
			disparo = true;
		}
		}
		
		if(disparo){
		x.movimiento(disparo);
		x.dibujar();
		
		if(x.limita(limite)){
			x.reinicio_posicion();
			disparo = false;
		}
		}
	
	}
	
	
	
	return 0;
}
