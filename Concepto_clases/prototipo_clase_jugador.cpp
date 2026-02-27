#include <iostream>
#include <conio2.h>
using namespace std;

class Jugador{
	
private:
	
	float posX;
	float posY;
	float residuo;
	float velocidad = 1.0;
	
public:
	
	Jugador(float posicion_x, float posicion_y);
	void movimiento();
	void dibujar();
	
};

Jugador::Jugador(float posicion_x, float posicion_y){
	
	posX = posicion_x;
	posY = posicion_y;
	
}

void Jugador::movimiento(){
	int tecla = getch();
	
	residuo = posX;
	
	if (tecla == 77){
		
		posX += velocidad;
		
	}
	else if(tecla == 75){
		
		posX -= velocidad;
	}
	
}

void Jugador::dibujar(){
	
	gotoxy(posX,posY);
	
	cout<<"X";
	gotoxy(residuo,posY);
	cout<<" ";
}




int main(int argc, char *argv[]) {
	
	
	bool mano = true;
	Jugador x(25.0,20.0);
	while(mano){
	
	x.movimiento();
	x.dibujar();
	}
	return 0;
}

