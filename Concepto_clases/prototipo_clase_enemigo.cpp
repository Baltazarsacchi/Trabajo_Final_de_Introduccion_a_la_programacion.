#include <iostream>
#include <conio2.h>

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
	
public:
	
	Enemigo(int x,int y,int lim_der, int lim_izq, int lim_alt);
	int movimiento();
	void dibujar();
	bool activo();
	
	
	
};

Enemigo::Enemigo(int x,int y,int lim_der, int lim_izq, int lim_alt){
	
	pos_x = x;
	pos_y = y;
	limite_derecha = lim_der;
	limite_izquierda = lim_izq;
	limite_altura = lim_alt;
	
}

int Enemigo::movimiento(){
	
	pos_x2 = pos_x;
	pos_y2 = pos_y;
	
	
	if(pos_x>=limite_derecha){
		
		direccion= -1;
		pos_y ++;
	}
	else if(pos_x<= limite_izquierda){
		
		direccion = 1;
		pos_y ++;
	}
	
	if(!activo()){
		return 0;
	}
	
	return pos_x += direccion * velocidad;
}

void Enemigo::dibujar(){
	
	gotoxy(pos_x2,pos_y2);
	cout<<" ";
	
	gotoxy(pos_x,pos_y);
	cout<<"V";
}

bool Enemigo::activo(){
	if(pos_y >= limite_altura){
		return false;
	}
	
	return true;
	
}


int main(int argc, char *argv[]) {
	
	Enemigo prueba(5,5,100,1,25);
	
	while(prueba.activo()){
		
		prueba.movimiento();
		prueba.dibujar();
		
	}
	
	
	return 0;
}


