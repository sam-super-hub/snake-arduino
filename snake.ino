/*
 * ============================================================
 *  SNAKE sur matrice LED 8x8
 *  Arduino Uno + MAX7219 + joystick Keyestudio
 *  Projet realise par Sam
 * ============================================================
 *
 *  Bibliotheque requise : LedControl
 *  (Croquis > Inclure une bibliotheque > Gerer les bibliotheques > "LedControl")
 *
 *  CABLAGE
 *  -------
 *  Joystick        Arduino
 *    V      ---->    5V
 *    G      ---->    GND
 *    X      ---->    A0
 *    Y      ---->    A1
 *    B      ---->    D2   (non utilise pour l'instant)
 *
 *  MAX7219         Arduino
 *    VCC    ---->    5V
 *    GND    ---->    GND
 *    DIN    ---->    D12
 *    CLK    ---->    D11
 *    CS     ---->    D10
 */

#include <LedControl.h>

//========================
// MAX7219
//========================
#define DIN_PIN 12
#define CLK_PIN 11
#define CS_PIN 10

LedControl lc = LedControl(DIN_PIN, CLK_PIN, CS_PIN, 1);

//========================
// Joystick
//========================
#define JOY_X A0
#define JOY_Y A1

struct Point {
	byte x;
	byte y;
};

Point snake[64];
Point food;

int length = 3;

int dx = 1;
int dy = 0;

bool gameOver = false;

unsigned long lastMove = 0;
int speedGame = 350;

//========================
// La case (x, y) est-elle occupee par le serpent ?
//========================
bool onSnake(byte x, byte y) {
	for (int i = 0; i < length; i++) {
		if (snake[i].x == x && snake[i].y == y)
			return true;
	}
	return false;
}

//========================
// Faire apparaitre la nourriture sur une case libre
//========================
void spawnFood() {
	do {
		food.x = random(8);
		food.y = random(8);
	} while (onSnake(food.x, food.y));
}

//========================
// Reinitialiser la partie
//========================
void resetGame() {

	length = 3;

	snake[0] = {3, 4};
	snake[1] = {2, 4};
	snake[2] = {1, 4};

	dx = 1;
	dy = 0;

	speedGame = 350;

	gameOver = false;

	spawnFood();
}

//========================
// Lecture du joystick
// AXES X ET Y INVERSES
//========================
void readJoystick() {

	int x = analogRead(JOY_Y); // inversion
	int y = analogRead(JOY_X); // inversion

	// Gauche
	if (x < 300 && dx != 1) {
		dx = -1;
		dy = 0;
	}

	// Droite
	if (x > 700 && dx != -1) {
		dx = 1;
		dy = 0;
	}

	// Bas
	if (y < 300 && dy != -1) {
		dx = 0;
		dy = 1;
	}

	// Haut
	if (y > 700 && dy != 1) {
		dx = 0;
		dy = -1;
	}
}

//========================
// Deplacer le serpent
//========================
void moveSnake() {

	Point newHead;

	newHead.x = snake[0].x + dx;
	newHead.y = snake[0].y + dy;

	// Collision avec les murs
	// (x et y sont des byte non signes : 0 - 1 donne 255, donc > 7)
	if (newHead.x > 7 || newHead.y > 7) {
		gameOver = true;
		return;
	}

	// Collision avec le corps
	for (int i = 0; i < length; i++) {
		if (snake[i].x == newHead.x &&
			snake[i].y == newHead.y) {
			gameOver = true;
			return;
		}
	}

	// Deplacer le corps (de la fin vers le debut !)
	for (int i = length; i > 0; i--) {
		snake[i] = snake[i - 1];
	}

	snake[0] = newHead;

	// Si la nourriture est mangee
	if (newHead.x == food.x &&
		newHead.y == food.y) {

		length++;

		if (speedGame > 100)
			speedGame -= 10;

		spawnFood();
	}
}

//========================
// Dessiner le jeu
//========================
void drawGame() {

	lc.clearDisplay(0);

	// Serpent
	for (int i = 0; i < length; i++) {
		lc.setLed(0, snake[i].y, snake[i].x, true);
	}

	// Nourriture
	lc.setLed(0, food.y, food.x, true);
}

//========================
// Animation de fin de partie
//========================
void gameOverAnimation() {

	for (int k = 0; k < 3; k++) {

		lc.clearDisplay(0);
		delay(200);

		for (int y = 0; y < 8; y++) {
			for (int x = 0; x < 8; x++) {
				lc.setLed(0, y, x, true);
			}
		}

		delay(200);
	}

	delay(500);

	resetGame();
}

//========================
// Initialisation
//========================
void setup() {

	lc.shutdown(0, false);
	lc.setIntensity(0, 8);
	lc.clearDisplay(0);

	pinMode(JOY_X, INPUT);
	pinMode(JOY_Y, INPUT);

	randomSeed(analogRead(A5)); // broche non branchee = bruit = vrai hasard

	resetGame();

	drawGame();
}

//========================
// Boucle principale (non bloquante)
//========================
void loop() {

	if (gameOver) {
		gameOverAnimation();
		return;
	}

	readJoystick();

	if (millis() - lastMove >= speedGame) {

		lastMove = millis();

		moveSnake();

		drawGame();
	}
}
