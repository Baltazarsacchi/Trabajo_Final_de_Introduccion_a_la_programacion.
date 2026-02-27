#include <iostream>
#include <conio2.h>
using namespace std;

class Jugador{
	
private:
	
	int posX;
	int posY;
	int residuo;
	int velocidad = 1;
	int tecla = getch();
	
public:
	
	Jugador(int posicion_x, int posicion_y);
	void movimiento();
	void dibujar();
	
};

Jugador::Jugador(int posicion_x, int posicion_y){
	
	posX = posicion_x;
	posY = posicion_y;
	
}

void Jugador::movimiento(){
	
	residuo = posX;
	tecla = getch();
	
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




int main(int argc, char *argv[]) {
	
	
	bool mano = true;
	Jugador x(25,20);
	while(mano){
		
		x.movimiento();
		x.dibujar();
	}
	return 0;
}


