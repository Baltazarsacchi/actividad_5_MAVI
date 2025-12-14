#include "raylib.h" 
#include "math.h"

void inicio_game();
void updateball();
void draw();
void eventos();
void cierre_game();
Vector2 direccion();

int ancho = 800;
int alto = 600;
int imagen = 1;

float velocidad_x, velocidad_y;
float direccion_x = 1.0f, direccion_y = 1.0f;
float aumento_velocidad = 0.5f;
float radio = 30.0f;

Vector2 posicion;
Vector2 guia;

Texture2D textura[4];
Texture2D fondo;

int main(void) {

	inicio_game(); //Inicializo el juego

	while (!WindowShouldClose()) {

		updateball(); //Actualizo la logica del juego
		eventos(); //Manejo de eventos
		draw(); //Dibujo en pantalla

	}
	
	cierre_game();  //Cierro el juego

	return 0;

}
void inicio_game() {

	InitWindow(ancho, alto, "Mi ventana con Raylib"); //Inicializo la ventana
	
	SetTargetFPS(60); //Seteo los FPS
	
	velocidad_x = 7.5f;
	velocidad_y = 7.5f;
	
	posicion = { ancho / 3.0f, alto / 2.0f };
	
	textura[0] = LoadTexture("../sprite/baseball.png");
	textura[1] = LoadTexture("../sprite/basketball.png");
	textura[2] = LoadTexture("../sprite/football.png");
	textura[3] = LoadTexture("../sprite/valleyball.png");
	fondo = LoadTexture("../sprite/fondo.png");

}
void updateball() { //Zona de actualizacion de la logica del juego
	
	posicion.x += velocidad_x * direccion_x;
	posicion.y += velocidad_y * direccion_y;
	
	if (posicion.x >= ancho - radio || posicion.x <= radio) { // Rebote en X
		
		direccion_x = -direccion_x;
		
		guia = direccion();
		
		direccion_y = guia.y;
		
		imagen = GetRandomValue(0, 3);
	}
	if (posicion.y >= alto - radio || posicion.y <= radio) {// Rebote en Y
		
		direccion_y = -direccion_y;

		guia = direccion();

		direccion_x = guia.x;
		
		imagen = GetRandomValue(0, 3);
		
	}
	
}
void draw() { //Dibujo en pantalla
	
	BeginDrawing();
	
	ClearBackground(RAYWHITE);
	
	DrawTextureEx(fondo, { 0,0 }, 0.0f, 4.0f, WHITE);
	DrawCircleV(posicion, radio, MAROON);
	DrawTextureEx(textura[imagen], {posicion.x - radio-2,posicion.y - radio-2}, 0.0f, 1.0f, WHITE);

	DrawText("Usa las flechas para cambiar la velocidad en un eje especifico", 10, 10, 20, BLACK);
	DrawText("Usa W y S para aumentar o disminuir la velocidad en ambos ejes", 10,40, 20, BLACK);
	DrawText(TextFormat("Velocidad X: %.2f", velocidad_x), 10, 70, 20, BLACK);
	DrawText(TextFormat("Velocidad Y: %.2f", velocidad_y), 10, 100, 20, BLACK);
	
	EndDrawing();
}
void eventos() {//Manejo de eventos de teclado

	if (IsKeyPressed(KEY_UP)) {
		
		velocidad_y += aumento_velocidad;
		
		if (velocidad_y > 15.0f) {
			velocidad_y = 15.0f;
		}

	}
	if (IsKeyPressed(KEY_DOWN)) {
		
		velocidad_y -= aumento_velocidad;
		
		if (velocidad_y < 0.1f) {
			velocidad_y = 0.1f;
		}

	}
	if (IsKeyPressed(KEY_RIGHT)) {
		
		velocidad_x += aumento_velocidad;
		
		if (velocidad_x > 15.0f) {
			velocidad_x = 15.0f;
		}

	}
	if (IsKeyPressed(KEY_LEFT)) {
		
		velocidad_x -= aumento_velocidad;
		
		if (velocidad_x < 0.1f) {
			velocidad_x = 0.1f;
		}

	}
	if (IsKeyPressed(KEY_W)) {
		velocidad_x += aumento_velocidad;
		velocidad_y += aumento_velocidad;
		if (velocidad_x > 15.0f) {
			velocidad_x = 15.0f;
			velocidad_y = 15.0f;
		}
	}
	if (IsKeyPressed(KEY_S)) {
		velocidad_x -= aumento_velocidad;
		velocidad_y -= aumento_velocidad;
		if (velocidad_x < 0.1f) {
			velocidad_x = 0.1f;
			velocidad_y = 0.1f;
		}
	}
}
Vector2 direccion() {//Genero una direccion aleatoria entre -1 y 1, haciendo que exista la posibilidad de que sean numero decimales. Para hacer una direccion mas variada

	Vector2 guia;
	
	do {
		guia.x = (float)GetRandomValue(-100, 100) / 100.0f;
		guia.y = (float)GetRandomValue(-100, 100) / 100.0f;
	} while (guia.x == 0 && guia.y == 0);

	float magnitud;

	magnitud = sqrt((guia.x * guia.x) + (guia.y * guia.y));

	guia.x /= magnitud;
	guia.y /= magnitud;

	return guia;

}
void cierre_game() {//Zona de cierre del juego

	CloseWindow(); //Cierro la ventana
	
	UnloadTexture(textura[0]);
	UnloadTexture(textura[1]);
	UnloadTexture(textura[2]);
	UnloadTexture(textura[3]);
}
