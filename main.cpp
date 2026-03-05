#define _USE_MATH_DEFINES
#define _CRT_SECURE_NO_WARNINGS
#include<math.h>
#include<stdio.h>
#include<string.h>

extern "C" {
#include"./SDL2-2.0.10/include/SDL.h"
#include"./SDL2-2.0.10/include/SDL_main.h"
}

//simple numbers
#define MAX_NUMBER_OF_OBJECTS		100
#define MAX_TEXT_LENGHT				128
#define NUMBER_OF_PLAYER_SPRITES	6
#define NUMBER_OF_SPRITE_SETS		2
#define NUMBER_OF_KONG_SPRITES		5
#define NUMBER_OF_ROWS				3
#define NUMBER_OF_LEVELS			3
#define POINTS_FOR_COIN				500
#define POINTS_FOR_BARREL			250
#define POINTS_FOR_FINISH			2500
#define POINT_DRAIN					50


//values in seconds:
#define BARREL_DELAY			2
#define IDLE_ANIMATION_DELAY	0.2
#define TEXT_DURATION			1

//values in pixels:
#define SCREEN_WIDTH		640
#define SCREEN_HEIGHT		480
#define PLAYER_WIDTH		15
#define PLAYER_HEIGHT		20
#define BARREL_WIDTH		10
#define BARREL_HEIGHT		10
#define PLATFORM_WIDTH		20
#define PLATFORM_HEIGHT		5
#define KONG_WIDTH		    41
#define KONG_HEIGHT			20
#define FINISH_WIDTH		32
#define FINISH_HEIGHT		12
#define SCORE_CHKBOX_HEIGHT	100
#define CHECKBOX_RADIOUS	30 
#define CHAR_SIZE			8 
#define GAP_SIZE			4

//values in pixels/s
#define MAX_VEL				600		
#define TERMINAL_VEL		800		
#define JUMP_SPEED			500		
#define CLIMB_SPEED			300		
#define BARREL_SPEED		200

//values in pixels/s^2
#define ACCELERATION		1800	
#define GRAVITY				2000

//other modifiers
#define UP				-1	
#define DOWN			1
#define LEFT			-1	
#define RIGHT			1
#define SPRITE_IDLE		0
#define SPRITE_RIGHT	1
#define SPRITE_LEFT		2
#define SPRITE_JUMP		3
#define SPRITE_UP		4
#define SPRITE_DOWN		5



typedef struct {
	double x;
	double y;
}xy_t;

typedef struct {
	xy_t position;
	int value;				
	double deathTime;		
}text_t;

typedef struct {
	xy_t position;			//in pixels
	xy_t speed;				//in pixels/s
	bool active;			//determines if object is on the map
	bool available;			//determines if player is able to climb trough a platform,	 determines if a barrel has points avilable
	int lean;				//determines the direction a barrel should go after landing on a platform (for platforms)
	SDL_Surface* texture[NUMBER_OF_PLAYER_SPRITES][NUMBER_OF_SPRITE_SETS];
}object_t;

typedef struct {
	object_t platform[MAX_NUMBER_OF_OBJECTS];
	object_t ladder[MAX_NUMBER_OF_OBJECTS];
	object_t barrel[MAX_NUMBER_OF_OBJECTS];
	object_t coin[MAX_NUMBER_OF_OBJECTS];
	object_t finish;			//end of level
	object_t kong;				//source of barrels
	object_t barrelDespawn;	
	text_t scoreText;			//for displaying scored points in dynamic location
	int stage;
	int score;
	int lives;
}game_t;

typedef struct {
	xy_t position;		//in pixels
	xy_t speed;			//in pixels/s
	xy_t acceleration;	//in pixels/s^2
	xy_t size;			//in pixels	
	SDL_Surface* texture[NUMBER_OF_PLAYER_SPRITES][NUMBER_OF_SPRITE_SETS];
}player_t;

typedef struct {
	int t1, t2, frames;
	double delta, worldTime, startTime, fpsTimer, fps;
}gametime_t;

typedef struct {
	int rc;
	SDL_Event event;
	SDL_Surface* screen, * charset;
	SDL_Texture* scrtex;
	SDL_Window* window;
	SDL_Renderer* renderer;
	int black;
	int white;
	int red;
	int blue;
	int green;
}sdl_t;


// functions for drawing

void DrawString(SDL_Surface* screen, int x, int y, const char* text, SDL_Surface* charset); // draw a text txt on surface screen, starting from the point (x, y) charset is a 128x128 bitmap containing character images

void DrawSurface(SDL_Surface* screen, SDL_Surface* sprite, int x, int y); // draw a surface sprite on a surface screen in point (x, y), the center of sprite on screen

void DrawPixel(SDL_Surface* surface, int x, int y, Uint32 color); // draw a single pixel

void DrawLine(SDL_Surface* screen, int x, int y, int l, int dx, int dy, Uint32 color); // draw a vertical (when dx = 0, dy = 1) or horizontal (when dx = 1, dy = 0) line

void DrawRectangle(SDL_Surface* screen, int x, int y, int l, int k, Uint32 outlineColor, Uint32 fillColor); // draw and fill a rectangle of size k, l starting from x, y

void DrawOutline(SDL_Surface* screen, int x, int y, int l, int k, Uint32 color); // draw a rectangle of size k, l starting from x, y

void drawBar(sdl_t* sdl, char* text, gametime_t time, game_t game); //draw a header with information about the game

void drawGame(sdl_t* sdl, player_t* player, game_t* game, gametime_t time, char* text); //draw stage, player, all the game objects and manage animations

void drawDeathScreen(sdl_t* sdl, char* text, gametime_t time, int lives); //draw death notification and wait for input

void drawWinScreen(sdl_t* sdl, char* text, gametime_t time, game_t game); //draw win notification and wait for input


// functions returning information about player

int playerAnimationState(player_t player, game_t game);	//determine what sprite should be used

bool isPlayerGrounded(player_t player, game_t game); //determine if player is on the ground or a plaftorm

bool isPlayerOnLadder(player_t player, game_t game); //determine if player is on a ladder


// functions managing players behavior

void playerGravity(player_t* player, game_t* game, double delta); //aply gravity to player

void platformColision(player_t* player, game_t* game); //manage players colisions with platfroms

void managePlayerMovement(player_t* player, game_t* game, double delta); //move player accordingly to values (set by keyboard inputs), keeps player in bounds

void jump(player_t* player, game_t* game); //set player vertical speed to jum speed if player is grounded

void climb(player_t* player, game_t* game, int modifier); //let player go up and down if player is on a ladder, modifier specifies direction


// function for managing input

void actOnInput(game_t* game, player_t* player, sdl_t* sdl, gametime_t* time, bool* quit); //reads keyboard inputs and calls other functions accordingly


// functions for managing game objects

void manageBarrelMovement(game_t* game, double delta); //moves barrels, applies gravity to them and keeps them in bound

void despawnBarrels(game_t* game); //despawns barrels if they reach despawn point

void spawnBarrels(game_t* game, gametime_t time); //spawns barrels in the right moment


// function for checking conditions and acting accordingly

bool checkForDetah(game_t* game, player_t* player, sdl_t* sdl, gametime_t* time, char* text); //checks death conditions, acts accordingly (reloading levels, restarting game)

bool checkForWin(game_t* game, player_t* player, sdl_t* sdl, gametime_t* time, char* text); //checks win conditions, acts accordingly (loading levels, adding points)

bool checkForPoints(game_t* game, player_t* player, sdl_t* sdl, gametime_t* time, char* text); //increases score if contitions are met


// function for managing SDL library and time

int inicialization(sdl_t* sdl); //calls all functions needed to initialize sdl

void fpsMenagment(gametime_t* time);

void clock(gametime_t* time); //keeps track of time to guarente uniform execution on diffrient machines

void exitSDL(sdl_t* sdl); //calls all functions needed to close sdl

void renderAll(sdl_t* sdl); //renders the game


// functions for loading stuff

int loadBitmaps(game_t* game, player_t* player); //loads all bitmaps, returns 1 if there are any missing

void loadEmpty(game_t* game, player_t* player); //loads empty level

void loadOne(game_t* game, player_t* player); //loads first level

void loadTwo(game_t* game, player_t* player); //loads second level

void loadThree(game_t* game, player_t* player); //loads third level

void loadNew(game_t* game, player_t* player, double* time); //loads new game, resets meningfull values

void loadLevel(game_t* game, player_t* player); //loads current level



// main

#ifdef __cplusplus
extern "C"
#endif
int main(int argc, char** argv) {

	char text[MAX_TEXT_LENGHT];
	bool quit=0;
	sdl_t sdl = {};
	player_t player = {};
	game_t game = {};
	gametime_t time = {};

	if (loadBitmaps(&game, &player) == 1)
	{
		exitSDL(&sdl);
		return 1;
	}

	if (inicialization(&sdl)==1)
	{
		exitSDL(&sdl);
		return 1;
	}

	loadNew(&game, &player, &(time.worldTime));

	time.t1 = SDL_GetTicks();

	while (!quit) {
		//managing time
		clock(&time);
		fpsMenagment(&time);

		//managing graphics
		drawGame(&sdl, &player, &game, time, text);
		drawBar(&sdl, text, time, game);
		renderAll(&sdl);

		//managing inputs
		actOnInput(&game, &player, &sdl, &time, &quit);

		//managing player
		managePlayerMovement(&player, &game, time.delta);
		platformColision(&player, &game);

		//managing objects
		spawnBarrels(&game, time);
		manageBarrelMovement(&game, time.delta);
		despawnBarrels(&game);

		//managing condition
		if (checkForDetah(&game, &player, &sdl, &time, text))quit = 1;
		if (checkForWin(&game, &player, &sdl, &time, text))quit = 1;
		if (checkForPoints(&game, &player, &sdl, &time, text))quit = 1;

		time.frames++;
	};

	// zwolnienie powierzchni / freeing all surfaces
	exitSDL(&sdl);
	return 0;
};



// functions for drawing

void DrawString(SDL_Surface* screen, int x, int y, const char* text, SDL_Surface* charset) {
	int px, py, c;
	SDL_Rect s, d;
	s.w = 8;
	s.h = 8;
	d.w = 8;
	d.h = 8;
	while (*text) {
		c = *text & 255;
		px = (c % 16) * 8;
		py = (c / 16) * 8;
		s.x = px;
		s.y = py;
		d.x = x;
		d.y = y;
		SDL_BlitSurface(charset, &s, screen, &d);
		x += 8;
		text++;
	};
};

void DrawSurface(SDL_Surface* screen, SDL_Surface* sprite, int x, int y) {
	SDL_Rect dest;
	dest.x = x - sprite->w / 2;
	dest.y = y - sprite->h / 2;
	dest.w = sprite->w;
	dest.h = sprite->h;
	SDL_BlitSurface(sprite, NULL, screen, &dest);
};

void DrawPixel(SDL_Surface* surface, int x, int y, Uint32 color) {
	int bpp = surface->format->BytesPerPixel;
	Uint8* p = (Uint8*)surface->pixels + y * surface->pitch + x * bpp;
	*(Uint32*)p = color;
};

void DrawLine(SDL_Surface* screen, int x, int y, int l, int dx, int dy, Uint32 color) {
	for (int i = 0; i < l; i++) {
		DrawPixel(screen, x, y, color);
		x += dx;
		y += dy;
	};
};

void DrawRectangle(SDL_Surface* screen, int x, int y, int l, int k, Uint32 outlineColor, Uint32 fillColor) {
	int i;
	DrawLine(screen, x, y, k, 0, 1, outlineColor);
	DrawLine(screen, x + l - 1, y, k, 0, 1, outlineColor);
	DrawLine(screen, x, y, l, 1, 0, outlineColor);
	DrawLine(screen, x, y + k - 1, l, 1, 0, outlineColor);
	for (i = y + 1; i < y + k - 1; i++)
		DrawLine(screen, x + 1, i, l - 2, 1, 0, fillColor);
};

void DrawOutline(SDL_Surface* screen, int x, int y, int l, int k, Uint32 color)
{
	int i;
	DrawLine(screen, x, y, k, 0, 1, color);
	DrawLine(screen, x + l - 1, y, k, 0, 1, color);
	DrawLine(screen, x, y, l, 1, 0, color);
	DrawLine(screen, x, y + k - 1, l, 1, 0, color);
}

void drawBar(sdl_t* sdl, char* text, gametime_t time, game_t game)
{
	//prepare frame for text
	DrawRectangle(sdl->screen, GAP_SIZE + 1, GAP_SIZE + 1, SCREEN_WIDTH - 2 * (GAP_SIZE + 1),
		GAP_SIZE * (NUMBER_OF_ROWS + 1) + NUMBER_OF_ROWS * CHAR_SIZE, sdl->white, sdl->black);

	//display text
	sprintf(text, "Time: %.1lfs, Stage: %d, Lives: %d, Score: %d, %.0lffps", (time.worldTime - time.startTime), game.stage, game.lives, game.score, time.fps);
	DrawString(sdl->screen, sdl->screen->w / 2 - strlen(text) * 8 / 2, GAP_SIZE * 2 + 2, text, sdl->charset);

	sprintf(text, "Fully implemented: A, B, C, E, F, H, Partly implemented: J");
	DrawString(sdl->screen, sdl->screen->w / 2 - strlen(text) * 8 / 2, GAP_SIZE * 3 + CHAR_SIZE + 2, text, sdl->charset);

	sprintf(text, "Esc - exit, Space - jump, Arrows - movement, Numpad (0-3) - load stages");
	DrawString(sdl->screen, sdl->screen->w / 2 - strlen(text) * 8 / 2, GAP_SIZE * 4 + 2 * CHAR_SIZE + 2, text, sdl->charset);
}

void drawGame(sdl_t* sdl, player_t* player, game_t* game, gametime_t time, char* text)
{
	//black out the previous frame
	SDL_FillRect(sdl->screen, NULL, sdl->black);

	//manage animation
	static double lestSwitchTime;
	static int set;
	if (time.worldTime - lestSwitchTime > IDLE_ANIMATION_DELAY)
	{
		set++;
		lestSwitchTime = time.worldTime;
		if (set == NUMBER_OF_SPRITE_SETS) set = 0;
	}

	//manage animation for source of barrels
	int kong = 0;
	for (int i = 1; i < NUMBER_OF_KONG_SPRITES; i++)
	{
		if (((time.worldTime - time.startTime) / BARREL_DELAY - (int)((time.worldTime - time.startTime) / BARREL_DELAY)) > (double)i / NUMBER_OF_PLAYER_SPRITES) kong = i;
	}

	//draw all active objects
	for (int i = 0; i < MAX_NUMBER_OF_OBJECTS; i++)
	{
		if (game->platform[i].active)
		{
			DrawSurface(sdl->screen, game->platform[0].texture[0][0], game->platform[i].position.x, game->platform[i].position.y);
		}
		if (game->ladder[i].active)
		{
			DrawSurface(sdl->screen, game->ladder[0].texture[0][0], game->ladder[i].position.x, game->ladder[i].position.y);
		}
		if (game->barrel[i].active)
		{
			DrawSurface(sdl->screen, game->barrel[0].texture[0][set], game->barrel[i].position.x, game->barrel[i].position.y);
		}
		if (game->coin[i].active)
		{
			DrawSurface(sdl->screen, game->coin[0].texture[0][set], game->coin[i].position.x, game->coin[i].position.y);
		}
	}
	if (game->kong.active)
	{
		DrawSurface(sdl->screen, game->kong.texture[kong][0], game->kong.position.x, game->kong.position.y);
	}
	if (game->finish.active)
	{
		DrawSurface(sdl->screen, game->finish.texture[0][0], game->finish.position.x, game->finish.position.y);
	}

	//draw points if player scored some
	if (time.worldTime < game->scoreText.deathTime)
	{
		sprintf(text, "%d", game->scoreText.value);
		DrawString(sdl->screen, game->scoreText.position.x, game->scoreText.position.y, text, sdl->charset);
	}

	//draw player
	DrawSurface(sdl->screen, player->texture[playerAnimationState(*player, *game)][set], player->position.x, player->position.y);

	//draw outline
	DrawOutline(sdl->screen, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, sdl->white);
}

void drawDeathScreen(sdl_t* sdl, char* text, gametime_t time, int lives)
{
	//black out the previous frame
	SDL_FillRect(sdl->screen, NULL, sdl->black);

	//prepare frame for text
	DrawRectangle(sdl->screen, GAP_SIZE + 1, SCREEN_HEIGHT / 2 + GAP_SIZE + 1, SCREEN_WIDTH - 2 * (GAP_SIZE + 1),
		GAP_SIZE * (NUMBER_OF_ROWS + 1) + NUMBER_OF_ROWS * CHAR_SIZE, sdl->white, sdl->black);

	//display text
	sprintf(text, "You died");
	DrawString(sdl->screen, sdl->screen->w / 2 - strlen(text) * 8 / 2, SCREEN_HEIGHT / 2 + GAP_SIZE * 2 + 2, text, sdl->charset);

	sprintf(text, "Time: %.1lfs, Lives left: %d", (time.worldTime - time.startTime), lives);
	DrawString(sdl->screen, sdl->screen->w / 2 - strlen(text) * 8 / 2, SCREEN_HEIGHT / 2 + GAP_SIZE * 3 + CHAR_SIZE + 2, text, sdl->charset);

	sprintf(text, "Press enter to continue");
	DrawString(sdl->screen, sdl->screen->w / 2 - strlen(text) * 8 / 2, SCREEN_HEIGHT / 2 + GAP_SIZE * 4 + 2 * CHAR_SIZE + 2, text, sdl->charset);

	renderAll(sdl);
}

void drawWinScreen(sdl_t* sdl, char* text, gametime_t time, game_t game)
{
	//black out the previous frame
	SDL_FillRect(sdl->screen, NULL, sdl->black);

	//prepare frame for text
	DrawRectangle(sdl->screen, GAP_SIZE + 1, SCREEN_HEIGHT / 2 + GAP_SIZE + 1, SCREEN_WIDTH - 2 * (GAP_SIZE + 1),
		GAP_SIZE * (NUMBER_OF_ROWS + 1) + NUMBER_OF_ROWS * CHAR_SIZE, sdl->white, sdl->black);

	//display text (accordingly if player is passed last level)
	sprintf(text, "Time: %.1lfs, Score: %d, Lives left: %d", time.worldTime - time.startTime, game.score, game.lives);
	DrawString(sdl->screen, sdl->screen->w / 2 - strlen(text) * 8 / 2, SCREEN_HEIGHT / 2 + GAP_SIZE * 3 + CHAR_SIZE + 2, text, sdl->charset);
	if (game.stage == NUMBER_OF_LEVELS)
	{
		sprintf(text, "You Won");
		DrawString(sdl->screen, sdl->screen->w / 2 - strlen(text) * 8 / 2, SCREEN_HEIGHT / 2 + GAP_SIZE * 2 + 2, text, sdl->charset);

		sprintf(text, "Press enter to start new game");
		DrawString(sdl->screen, sdl->screen->w / 2 - strlen(text) * 8 / 2, SCREEN_HEIGHT / 2 + GAP_SIZE * 4 + 2 * CHAR_SIZE + 2, text, sdl->charset);
	}
	else
	{
		sprintf(text, "You passed level %d", game.stage);
		DrawString(sdl->screen, sdl->screen->w / 2 - strlen(text) * 8 / 2, SCREEN_HEIGHT / 2 + GAP_SIZE * 2 + 2, text, sdl->charset);

		sprintf(text, "Press enter to start next level");
		DrawString(sdl->screen, sdl->screen->w / 2 - strlen(text) * 8 / 2, SCREEN_HEIGHT / 2 + GAP_SIZE * 4 + 2 * CHAR_SIZE + 2, text, sdl->charset);
	}
}


// functions returning information about player

int playerAnimationState(player_t player, game_t game)
{
	//check player state fot all posible animation types
	if (isPlayerOnLadder(player, game) && !isPlayerGrounded(player, game))
	{
		if (player.speed.y == 0)
		{
			return SPRITE_IDLE;
		}
		if (player.speed.y > 0)
		{
			return SPRITE_DOWN;
		}
		else
		{
			return SPRITE_UP;
		}
	}
	if (isPlayerGrounded(player, game) && player.speed.x != 0)
	{
		if (player.speed.x > 0)
		{
			return SPRITE_RIGHT;
		}
		else
		{
			return SPRITE_LEFT;
		}
	}
	if (!isPlayerGrounded(player, game) && !isPlayerOnLadder(player, game))
	{
		return SPRITE_JUMP;
	}
	return SPRITE_IDLE;
}

bool isPlayerGrounded(player_t player, game_t game)
{
	//check if players "feet" are on an active platform
	for (int i = -1; i < 2; i += 2)	//loop itarates 2 times (i = -1 and i = 1)
	{
		for (int j = 0; j < MAX_NUMBER_OF_OBJECTS; j++)
		{
			if (game.platform[j].active == 1 &&
				abs(((int)player.position.x + (i * PLAYER_WIDTH)) - (int)game.platform[j].position.x) < PLATFORM_WIDTH &&
				abs(((int)player.position.y) + PLAYER_HEIGHT - (int)game.platform[j].position.y) <= 2 * PLATFORM_HEIGHT)
			{
				return 1;
			}
		}
	}
	//check if playe is on the ground
	if (player.position.y >= SCREEN_HEIGHT - PLAYER_HEIGHT)
	{
		return 1;
	}
	return 0;
}

bool isPlayerOnLadder(player_t player, game_t game)
{
	//check if players "feet" are on an active ladder
	for (int i = -1; i < 2; i += 2)	//loop itarates 2 times (i = -1 and i = 1)
	{
		for (int j = 0; j < MAX_NUMBER_OF_OBJECTS; j++)
		{
			if (game.ladder[j].active == 1 &&
				abs(((int)player.position.x + (i * PLAYER_WIDTH)) - (int)game.ladder[j].position.x) < PLATFORM_WIDTH &&
				(abs(((int)player.position.y) + PLAYER_HEIGHT - (int)game.ladder[j].position.y) <= 3 * PLATFORM_HEIGHT))
			{
				return 1;
			}
		}
	}
	return 0;
}


// functions managing players behavior

void playerGravity(player_t* player, game_t* game, double delta)
{
	//acclerrate player if not on a ladder
	if (isPlayerOnLadder(*player, *game) == 0) player->speed.y += GRAVITY * delta;
	if (player->speed.y > TERMINAL_VEL) player->speed.y = TERMINAL_VEL;
}

void platformColision(player_t* player, game_t* game)
{
	for (int i = -1; i < 2; i += 2)	//loop iterates 2 times (i = -1 and i = 1)
	{
		for (int j = 0; j < MAX_NUMBER_OF_OBJECTS; j++)
		{
			//check if players "feet" are on an active platform, place player on top of it
			if (game->platform[j].active == 1 &&
				!(game->platform[j].available == 1 && player->speed.y == CLIMB_SPEED) &&
				abs(((int)player->position.x + (i * PLAYER_WIDTH)) - (int)game->platform[j].position.x) < PLATFORM_WIDTH &&
				abs(((int)player->position.y) + PLAYER_HEIGHT - (int)game->platform[j].position.y) < PLATFORM_HEIGHT)
			{
				player->position.y = game->platform[j].position.y - (PLATFORM_HEIGHT + PLAYER_HEIGHT);
				player->speed.y = 0;
			}
			//check if players "head" touches an active platform, place player below it
			if (game->platform[j].active == 1 &&
				game->platform[j].available == 0 &&
				abs(((int)player->position.x + (i * PLAYER_WIDTH)) - (int)game->platform[j].position.x) < PLATFORM_WIDTH &&
				abs(((int)player->position.y) - PLAYER_HEIGHT - (int)game->platform[j].position.y) < PLATFORM_HEIGHT)
			{
				player->position.y = game->platform[j].position.y + (PLATFORM_HEIGHT + PLAYER_HEIGHT);
				if (player->speed.y < 0)player->speed.y = 0;
			}
		}
	}

}

void managePlayerMovement(player_t* player, game_t* game, double delta)
{
	playerGravity(player, game, delta);

	//accelerates player
	player->speed.x += player->acceleration.x * delta;
	if (player->speed.x < -MAX_VEL)player->speed.x = -MAX_VEL;
	if (player->speed.x > MAX_VEL)player->speed.x = MAX_VEL;

	//decelarates player
	if (player->acceleration.x == 0)
	{
		if (player->speed.x > 0) player->speed.x -= ACCELERATION * delta;
		if (player->speed.x < 0) player->speed.x += ACCELERATION * delta;
		if (player->speed.x < ACCELERATION * delta && player->speed.x > -ACCELERATION * delta) player->speed.x = 0; //prevents player from slowly drifting due to the speed value oscylating
	}

	//moves player
	player->position.x += player->speed.x * delta;
	player->position.y += player->speed.y * delta;

	//keeps player in bounds
	if (player->position.y < PLAYER_HEIGHT) player->position.y = PLAYER_HEIGHT;
	if (player->position.y > SCREEN_HEIGHT - PLAYER_HEIGHT)
	{
		player->position.y = SCREEN_HEIGHT - PLAYER_HEIGHT;
	}
	if (player->position.x < PLAYER_WIDTH)
	{
		player->position.x = PLAYER_WIDTH;
		player->speed.x = 0;
		player->acceleration.x = 0;
	}
	if (player->position.x > SCREEN_WIDTH - PLAYER_WIDTH)
	{
		player->position.x = SCREEN_WIDTH - PLAYER_WIDTH;
		player->speed.x = 0;
		player->acceleration.x = 0;
	}
}

void jump(player_t* player, game_t* game)
{
	if (isPlayerGrounded(*player, *game))
	{
		player->speed.y = -JUMP_SPEED;
	}
}

void climb(player_t* player, game_t* game, int modifier)
{
	//modifier takes values -1 and 1, it specifies direction
	if (isPlayerOnLadder(*player, *game) == 1)
	{
		player->speed.y = CLIMB_SPEED * modifier;
	}
}


// function for managing input

void actOnInput(game_t* game, player_t* player, sdl_t* sdl, gametime_t* time, bool* quit)
{
	while (SDL_PollEvent(&sdl->event)) {
		switch (sdl->event.type) {
		case SDL_KEYDOWN:
			if (sdl->event.key.keysym.sym == SDLK_ESCAPE) *quit = 1;
			if (sdl->event.key.keysym.sym == SDLK_UP)climb(player, game, UP);
			if (sdl->event.key.keysym.sym == SDLK_DOWN)climb(player, game, DOWN);
			if (sdl->event.key.keysym.sym == SDLK_RIGHT) player->acceleration.x = ACCELERATION;
			if (sdl->event.key.keysym.sym == SDLK_LEFT) player->acceleration.x = -ACCELERATION;
			if (sdl->event.key.keysym.sym == SDLK_SPACE) jump(player, game);
			if (sdl->event.key.keysym.sym == SDLK_n) loadNew(game, player, &(time->worldTime));
			if (sdl->event.key.keysym.sym == SDLK_KP_0)
			{
				time->startTime = time->worldTime;
				game->stage = 0;
				loadEmpty(game, player);
			}
			if (sdl->event.key.keysym.sym == SDLK_KP_1)
			{
				time->startTime = time->worldTime;
				game->stage = 1;
				loadOne(game, player);
			}
			if (sdl->event.key.keysym.sym == SDLK_KP_2)
			{
				time->startTime = time->worldTime;
				game->stage = 2;
				loadTwo(game, player);
			}
			if (sdl->event.key.keysym.sym == SDLK_KP_3)
			{
				time->startTime = time->worldTime;
				game->stage = 3;
				loadThree(game, player);
			}
			break;
		case SDL_KEYUP:
			if ((sdl->event.key.keysym.sym == SDLK_UP || sdl->event.key.keysym.sym == SDLK_DOWN) &&
				player->speed.y == CLIMB_SPEED || player->speed.y == -CLIMB_SPEED)
			{
				player->speed.y = 0;
			}
			if (sdl->event.key.keysym.sym == SDLK_RIGHT || sdl->event.key.keysym.sym == SDLK_LEFT)
			{
				player->acceleration.x = 0;
			}
			break;
		case SDL_QUIT:
			*quit = 1;
			break;
		};
	};
}


// functions for managing game objects

void manageBarrelMovement(game_t* game, double delta)
{
	//for every active barrel
	for (int i = 0; i < MAX_NUMBER_OF_OBJECTS; i++)
	{
		if (game->barrel[i].active)
		{
			//move barrel and bounce it from the walls
			game->barrel[i].position.x += game->barrel[i].speed.x * delta;
			if (game->barrel[i].position.x < BARREL_WIDTH)game->barrel[i].speed.x = BARREL_SPEED;
			if (game->barrel[i].position.x > SCREEN_WIDTH - BARREL_WIDTH)game->barrel[i].speed.x = -BARREL_SPEED;

			//aply gravity to barrel, limit its velocity and keep it in bounds
			game->barrel[i].speed.y += GRAVITY * delta;
			game->barrel[i].position.y += game->barrel[i].speed.y * delta;
			if (game->barrel[i].speed.y > TERMINAL_VEL)game->barrel[i].speed.y = TERMINAL_VEL;
			if (game->barrel[i].position.y > SCREEN_HEIGHT - BARREL_HEIGHT)game->barrel[i].position.y = SCREEN_HEIGHT - BARREL_HEIGHT;

			//check and manage barrels collisions with platforms 
			for (int k = -1; k < 2; k += 2)	//loop itarates 2 times (i = -1 and i = 1)
			{
				for (int j = 0; j < MAX_NUMBER_OF_OBJECTS; j++)
				{
					if (game->platform[j].active == 1 &&
						abs(((int)game->barrel[i].position.x + (k * BARREL_WIDTH)) - (int)game->platform[j].position.x) < PLATFORM_WIDTH &&
						abs(((int)game->barrel[i].position.y) + BARREL_HEIGHT - (int)game->platform[j].position.y) < PLATFORM_HEIGHT)
					{
						game->barrel[i].position.y = game->platform[j].position.y - (PLATFORM_HEIGHT + BARREL_HEIGHT);
						game->barrel[i].speed.y = 0;

						//change barrels movement direction accordingly if platform is tilted
						if (game->platform[j].lean != 0)
						{
							game->barrel[i].speed.x = BARREL_SPEED * game->platform[j].lean;
						}
					}
				}
			}
		}
	}
}

void despawnBarrels(game_t* game)
{
	//despawning any barrels coliding with barrelDespawn
	for (int i = 0; i < MAX_NUMBER_OF_OBJECTS; i++)
	{
		if (game->barrelDespawn.active &&
			abs((int)game->barrel[i].position.x - (int)game->barrelDespawn.position.x) <= BARREL_WIDTH &&
			abs((int)game->barrel[i].position.y - (int)game->barrelDespawn.position.y) <= BARREL_HEIGHT)
		{
			game->barrel[i].active = 0;
		}
	}
}

void spawnBarrels(game_t* game, gametime_t time)
{
	static double lastSpawnTime;

	//reseting lastSpawnTime if a level was loaded
	if (lastSpawnTime > (time.worldTime - time.startTime)) lastSpawnTime = 0;

	//spawning barrels once every (BARREL_DELAY) secconds
	if ((time.worldTime - time.startTime) - lastSpawnTime > BARREL_DELAY && game->kong.active)
	{
		for (int i = 0; i < MAX_NUMBER_OF_OBJECTS; i++)
		{
			if (game->barrel[i].active == 0)
			{
				game->barrel[i].active = 1;
				game->barrel[i].available = 1;
				game->barrel[i].speed.x = -BARREL_SPEED;
				game->barrel[i].speed.y = 0;
				game->barrel[i].position.x = game->kong.position.x - KONG_WIDTH + BARREL_WIDTH;
				game->barrel[i].position.y = game->kong.position.y + KONG_HEIGHT - BARREL_HEIGHT;
				lastSpawnTime = (time.worldTime - time.startTime);
				break;
			}
		}
	}
}


// function for checking conditions and acting accordingly

bool checkForDetah(game_t* game, player_t* player, sdl_t* sdl, gametime_t* time, char* text)
{
	bool quit = 0;
	for (int i = 0; i < MAX_NUMBER_OF_OBJECTS; i++)
	{
		//checking for collision with a barrel
		if (game->barrel[i].active &&
			abs((int)game->barrel[i].position.x - (int)player->position.x) < BARREL_WIDTH + PLAYER_WIDTH &&
			abs((int)game->barrel[i].position.y - (int)player->position.y) < BARREL_HEIGHT + PLAYER_HEIGHT)
		{
			//drawing and rendering death screen
			drawDeathScreen(sdl, text, *time, game->lives);
			drawBar(sdl, text, *time, *game);
			renderAll(sdl);

			//waiting for input
			loadEmpty(game, player);
			while (!quit)
			{
				if (SDL_PollEvent(&sdl->event))
				{
					switch (sdl->event.type)
					{
					case SDL_KEYDOWN:
						if (sdl->event.key.keysym.sym == SDLK_ESCAPE) return 1;	//passing value "up" to finish program
						if (sdl->event.key.keysym.sym == SDLK_RETURN) quit = 1; //changing value locally to finish function
						break;
					case SDL_QUIT:
						return 1;
						break;
					}
				}
			}
			//preparing game to resume, reloading current level
			loadLevel(game, player);

			//prevents clock from ticking
			time->t1 = SDL_GetTicks();
			break;
		}
	}
	return 0;
}

bool checkForWin(game_t* game, player_t* player, sdl_t* sdl, gametime_t* time, char* text)
{
	bool quit = 0;
	//checking for collision with a barrel
	if (game->finish.active &&
		abs((int)game->finish.position.x - (int)player->position.x) < FINISH_WIDTH + PLAYER_WIDTH &&
		abs((int)game->finish.position.y - (int)player->position.y) < FINISH_HEIGHT + PLAYER_HEIGHT)
	{
		//giving points
		game->score += POINTS_FOR_FINISH - (int)(time->worldTime - time->startTime) * POINT_DRAIN;

		//drawing and rendering win screen
		drawWinScreen(sdl, text, *time, *game);
		renderAll(sdl);

		//waiting for input
		loadEmpty(game, player);
		while (!quit)
		{
			if (SDL_PollEvent(&sdl->event))
			{
				switch (sdl->event.type)
				{
				case SDL_KEYDOWN:
					if (sdl->event.key.keysym.sym == SDLK_ESCAPE) return 1;	//passing value "up" to finish program
					if (sdl->event.key.keysym.sym == SDLK_RETURN) quit = 1; //changing value locally to finish function
					break;
				case SDL_QUIT:
					return 1;
					break;
				}
			}
		}
		//preparing game to resume, loading next level or new game if player finished all levels, zero the stage time
		if (game->stage == NUMBER_OF_LEVELS)
		{
			loadNew(game, player, &(time->worldTime));
		}
		else
		{
			game->stage++;
		}
		loadLevel(game, player);
		time->startTime = time->worldTime;

		//prevents clock from ticking
		time->t1 = SDL_GetTicks();
	}
	return 0;
}

bool checkForPoints(game_t* game, player_t* player, sdl_t* sdl, gametime_t* time, char* text)
{
	bool quit = 0;
	for (int i = 0; i < MAX_NUMBER_OF_OBJECTS; i++)
	{
		//checking for collision with a coin
		if (game->coin[i].active &&
			abs((int)game->coin[i].position.x - (int)player->position.x) < BARREL_WIDTH + PLAYER_WIDTH &&
			abs((int)game->coin[i].position.y - (int)player->position.y) < BARREL_HEIGHT + PLAYER_HEIGHT)
		{
			game->coin[i].active = 0;
			game->scoreText.deathTime = time->worldTime + TEXT_DURATION;
			game->scoreText.value = POINTS_FOR_COIN;
			game->scoreText.position.x = game->coin[i].position.x;
			game->scoreText.position.y = game->coin[i].position.y - 2 * BARREL_HEIGHT;
			game->score += POINTS_FOR_COIN;
			break;
		}

		//checking for jumping over a barrel
		if (game->barrel[i].active &&
			game->barrel[i].available &&
			abs((int)game->barrel[i].position.x - (int)player->position.x) < BARREL_WIDTH &&
			game->barrel[i].position.y - player->position.y < SCORE_CHKBOX_HEIGHT &&
			game->barrel[i].position.y - player->position.y > 0 &&
			!isPlayerOnLadder(*player, *game))
		{
			game->barrel[i].available = 0;
			game->scoreText.deathTime = time->worldTime + TEXT_DURATION;
			game->scoreText.value = POINTS_FOR_BARREL;
			game->scoreText.position.x = game->barrel[i].position.x;
			game->scoreText.position.y = game->barrel[i].position.y - 2 * PLAYER_HEIGHT;
			game->score += POINTS_FOR_BARREL;
			break;
		}
	}
	return 0;
}


// function for managing SDL library and time

int inicialization(sdl_t* sdl)
{
	sdl->rc = SDL_CreateWindowAndRenderer(SCREEN_WIDTH, SCREEN_HEIGHT, 0, &(sdl->window), &(sdl->renderer));
	if (sdl->rc != 0) {

		printf("SDL_CreateWindowAndRenderer error: %s\n", SDL_GetError());
		return 1;
	};
	SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");
	SDL_RenderSetLogicalSize(sdl->renderer, SCREEN_WIDTH, SCREEN_HEIGHT);
	SDL_SetRenderDrawColor(sdl->renderer, 0, 0, 0, 255);
	SDL_SetWindowTitle(sdl->window, "King Donkey - Szymon Wisniewski - 198280");
	sdl->screen = SDL_CreateRGBSurface(0, SCREEN_WIDTH, SCREEN_HEIGHT, 32, 0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000);
	sdl->scrtex = SDL_CreateTexture(sdl->renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, SCREEN_WIDTH, SCREEN_HEIGHT);
	SDL_ShowCursor(SDL_DISABLE);
	sdl->charset = SDL_LoadBMP("./cs8x8.bmp");
	if (sdl->charset == NULL) {
		printf("No charset bitmap found: %s\n", SDL_GetError());
		exitSDL(sdl);
		return 1;
	};
	SDL_SetColorKey(sdl->charset, true, 0x000000);
	sdl->black = SDL_MapRGB(sdl->screen->format, 0x00, 0x00, 0x00);
	sdl->white = SDL_MapRGB(sdl->screen->format, 0xFF, 0xFF, 0xFF);
	sdl->green = SDL_MapRGB(sdl->screen->format, 0x00, 0xFF, 0x00);
	sdl->red = SDL_MapRGB(sdl->screen->format, 0xFF, 0x00, 0x00);
	sdl->blue = SDL_MapRGB(sdl->screen->format, 0x11, 0x11, 0xCC);
}

void fpsMenagment(gametime_t* time)
{
	time->fpsTimer += time->delta;
	if (time->fpsTimer > 0.5) {
		time->fps = time->frames * 2;
		time->frames = 0;
		time->fpsTimer -= 0.5;
	};
}

void clock(gametime_t* time)
{
	time->t2 = SDL_GetTicks();
	time->delta = (time->t2 - time->t1) * 0.001;
	time->t1 = time->t2;
	time->worldTime += time->delta;
}

void exitSDL(sdl_t* sdl)
{
	SDL_FreeSurface(sdl->charset);
	SDL_FreeSurface(sdl->screen);
	SDL_DestroyTexture(sdl->scrtex);
	SDL_DestroyRenderer(sdl->renderer);
	SDL_DestroyWindow(sdl->window);
	SDL_Quit();
};

void renderAll(sdl_t* sdl)
{
	SDL_UpdateTexture(sdl->scrtex, NULL, sdl->screen->pixels, sdl->screen->pitch);
	SDL_RenderCopy(sdl->renderer, sdl->scrtex, NULL, NULL);
	SDL_RenderPresent(sdl->renderer);
}


// functions for loading stuff

int loadBitmaps(game_t* game, player_t* player)
{
	//player idle
	player->texture[SPRITE_IDLE][0] = SDL_LoadBMP("./player0.bmp");
	if (player->texture[SPRITE_IDLE][0] == NULL)
	{
		printf("No player0 bitmap found: %s\n", SDL_GetError());
		return 1;
	}
	player->texture[SPRITE_IDLE][1] = SDL_LoadBMP("./player1.bmp");
	if (player->texture[SPRITE_IDLE][1] == NULL)
	{
		printf("No player1 bitmap found: %s\n", SDL_GetError());
		return 1;
	}
	//player jump
	player->texture[SPRITE_JUMP][0] = SDL_LoadBMP("./playerjump0.bmp");
	if (player->texture[SPRITE_JUMP][0] == NULL)
	{
		printf("No playerjump0 bitmap found: %s\n", SDL_GetError());
		return 1;
	}
	player->texture[SPRITE_JUMP][1] = SDL_LoadBMP("./playerjump1.bmp");
	if (player->texture[SPRITE_JUMP][1] == NULL)
	{
		printf("No playerjump1 bitmap found: %s\n", SDL_GetError());
		return 1;
	}
	//player up
	player->texture[SPRITE_UP][0] = SDL_LoadBMP("./playerup0.bmp");
	if (player->texture[SPRITE_UP][0] == NULL)
	{
		printf("No playerup0 bitmap found: %s\n", SDL_GetError());
		return 1;
	}
	player->texture[SPRITE_UP][1] = SDL_LoadBMP("./playerup1.bmp");
	if (player->texture[SPRITE_UP][1] == NULL)
	{
		printf("No playerup1 bitmap found: %s\n", SDL_GetError());
		return 1;
	}
	//player down
	player->texture[SPRITE_DOWN][0] = SDL_LoadBMP("./playerdown0.bmp");
	if (player->texture[SPRITE_DOWN][0] == NULL)
	{
		printf("No playerdown0 bitmap found: %s\n", SDL_GetError());
		return 1;
	}
	player->texture[SPRITE_DOWN][1] = SDL_LoadBMP("./playerdown1.bmp");
	if (player->texture[SPRITE_DOWN][1] == NULL)
	{
		printf("No playerdown1 bitmap found: %s\n", SDL_GetError());
		return 1;
	}
	//player right
	player->texture[SPRITE_RIGHT][0] = SDL_LoadBMP("./playerright0.bmp");
	if (player->texture[SPRITE_RIGHT][0] == NULL)
	{
		printf("No playerright0 bitmap found: %s\n", SDL_GetError());
		return 1;
	}
	player->texture[SPRITE_RIGHT][1] = SDL_LoadBMP("./playerright1.bmp");
	if (player->texture[SPRITE_RIGHT][1] == NULL)
	{
		printf("No playerright1 bitmap found: %s\n", SDL_GetError());
		return 1;
	}
	//player left
	player->texture[SPRITE_LEFT][0] = SDL_LoadBMP("./playerleft0.bmp");
	if (player->texture[SPRITE_LEFT][0] == NULL)
	{
		printf("No playerleft0 bitmap found: %s\n", SDL_GetError());
		return 1;
	}
	player->texture[SPRITE_LEFT][1] = SDL_LoadBMP("./playerleft1.bmp");
	if (player->texture[SPRITE_LEFT][1] == NULL)
	{
		printf("No playerleft1 bitmap found: %s\n", SDL_GetError());
		return 1;
	}
	//platform
	game->platform[0].texture[0][0] = SDL_LoadBMP("./platform.bmp");
	if (game->platform[0].texture[0][0] == NULL)
	{
		printf("No platform bitmap found: %s\n", SDL_GetError());
		return 1;
	}
	//ladder
	game->ladder[0].texture[0][0] = SDL_LoadBMP("./ladder.bmp");
	if (game->ladder[0].texture[0][0] == NULL)
	{
		printf("No ladder bitmap found: %s\n", SDL_GetError());
		return 1;
	}
	//barrel
	game->barrel[0].texture[0][0] = SDL_LoadBMP("./barrel0.bmp");
	if (game->barrel[0].texture[0][0] == NULL)
	{
		printf("No barrel0 bitmap found: %s\n", SDL_GetError());
		return 1;
	}
	game->barrel[0].texture[0][1] = SDL_LoadBMP("./barrel1.bmp");
	if (game->barrel[0].texture[0][1] == NULL)
	{
		printf("No barrel1 bitmap found: %s\n", SDL_GetError());
		return 1;
	}
	//coin
	game->coin[0].texture[0][0] = SDL_LoadBMP("./coin0.bmp");
	if (game->coin[0].texture[0][0] == NULL)
	{
		printf("No coin0 bitmap found: %s\n", SDL_GetError());
		return 1;
	}
	game->coin[0].texture[0][1] = SDL_LoadBMP("./coin1.bmp");
	if (game->coin[0].texture[0][1] == NULL)
	{
		printf("No coin1 bitmap found: %s\n", SDL_GetError());
		return 1;
	}
	//kong
	game->kong.texture[0][0] = SDL_LoadBMP("./kong0.bmp");
	if (game->kong.texture[0][0] == NULL)
	{
		printf("No kong0 bitmap found: %s\n", SDL_GetError());
		return 1;
	}
	game->kong.texture[1][0] = SDL_LoadBMP("./kong1.bmp");
	if (game->kong.texture[1][0] == NULL)
	{
		printf("No kong1 bitmap found: %s\n", SDL_GetError());
		return 1;
	}
	game->kong.texture[2][0] = SDL_LoadBMP("./kong2.bmp");
	if (game->kong.texture[2][0] == NULL)
	{
		printf("No koong2 bitmap found: %s\n", SDL_GetError());
		return 1;
	}
	game->kong.texture[3][0] = SDL_LoadBMP("./kong3.bmp");
	if (game->kong.texture[3][0] == NULL)
	{
		printf("No kong3 bitmap found: %s\n", SDL_GetError());
		return 1;
	}
	game->kong.texture[4][0] = SDL_LoadBMP("./kong4.bmp");
	if (game->kong.texture[4][0] == NULL)
	{
		printf("No kong4 bitmap found: %s\n", SDL_GetError());
		return 1;
	}
	//finish
	game->finish.texture[0][0] = SDL_LoadBMP("./princess.bmp");
	if (game->finish.texture[0][0] == NULL)
	{
		printf("No finish bitmap found: %s\n", SDL_GetError());
		return 1;
	}
}

void loadEmpty(game_t* game, player_t* player)
{
	player->position.x = SCREEN_WIDTH / 2;
	player->position.y = SCREEN_HEIGHT;
	xy_t none = { 0, 0 };
	player->speed = none;
	player->acceleration = none;
	for (int i = 0; i < MAX_NUMBER_OF_OBJECTS; i++)
	{
		game->barrel[i].active = 0;
		game->ladder[i].active = 0;
		game->platform[i].active = 0;
		game->coin[i].active = 0;
	}
	game->kong.active = 0;
	game->barrelDespawn.active = 0;
	game->finish.active = 0;
}

void loadOne(game_t* game, player_t* player)
{
	loadEmpty(game, player);
	player->position.x = SCREEN_WIDTH / 8;
	player->position.y = SCREEN_HEIGHT - PLAYER_HEIGHT - 2 * PLATFORM_HEIGHT;
	xy_t none = { 0, 0 };
	player->speed = none;
	player->acceleration = none;
	int k = 0;
	for (int i = 0; i < 12; i++)
	{
		game->platform[k].active = 1;
		game->platform[k].available = 0;
		game->platform[k].lean = 0;
		game->platform[k].position.x = PLATFORM_WIDTH * (1 + 2 * k);
		game->platform[k].position.y = SCREEN_HEIGHT - PLATFORM_HEIGHT;
		k++;
	}
	for (int i = 0; i < 4; i++)
	{
		game->platform[k].active = 1;
		game->platform[k].available = 0;
		game->platform[k].lean = LEFT;
		game->platform[k].position.x = PLATFORM_WIDTH * (1 + 2 * k);
		game->platform[k].position.y = SCREEN_HEIGHT - PLATFORM_HEIGHT - 2 * (i + 1);
		k++;
	}
	for (int i = 0; i < 13; i++)
	{
		game->platform[k].active = 1;
		game->platform[k].available = 0;
		game->platform[k].lean = RIGHT;
		game->platform[k].position.x = 500 - PLATFORM_WIDTH * (2 * i);
		game->platform[k].position.y = 369 - i * 2;
		k++;
	}
	for (int i = 0; i < 5; i++)
	{
		game->platform[k].active = 1;
		game->platform[k].available = 0;
		game->platform[k].lean = LEFT;
		game->platform[k].position.x = 60 + PLATFORM_WIDTH * (2 * i);
		game->platform[k].position.y = 255 - 2 * i;
		k++;
	}
	for (int i = 0; i < 10; i++)
	{
		game->platform[k].active = 1;
		game->platform[k].available = 0;
		game->platform[k].lean = 0;
		game->platform[k].position.x = 260 + PLATFORM_WIDTH * (2 * i);
		game->platform[k].position.y = 245;
		k++;
	}
	for (int i = 0; i < 6; i++)
	{
		game->platform[k].active = 1;
		game->platform[k].available = 0;
		game->platform[k].lean = 0;
		game->platform[k].position.x = 260 + PLATFORM_WIDTH * (2 * i);
		game->platform[k].position.y = 155;
		k++;
	}
	game->platform[18].available = 1;
	game->platform[31].available = 1;
	game->platform[45].available = 1;
	game->platform[48].available = 1;
	k = 0;
	for (int i = 0; i < 10; i++)
	{
		game->ladder[k].active = 1;
		game->ladder[k].position.x = 420;
		game->ladder[k].position.y = 465 - PLATFORM_HEIGHT * 2 * i;
		k++;
	}
	for (int i = 0; i < 10; i++)
	{
		game->ladder[k].active = 1;
		game->ladder[k].position.x = 140;
		game->ladder[k].position.y = 351 - PLATFORM_HEIGHT * 2 * i;
		k++;
	}
	for (int i = 0; i < 8; i++)
	{
		game->ladder[k].active = 1;
		game->ladder[k].position.x = 300;
		game->ladder[k].position.y = 235 - PLATFORM_HEIGHT * 2 * i;
		k++;
	}
	for (int i = 0; i < 8; i++)
	{
		game->ladder[k].active = 1;
		game->ladder[k].position.x = 420;
		game->ladder[k].position.y = 235 - PLATFORM_HEIGHT * 2 * i;
		k++;
	}
	game->kong.active = 1;
	game->kong.position.x = SCREEN_WIDTH - 3 * PLATFORM_WIDTH;;
	game->kong.position.y = 220;

	game->barrelDespawn.active = 1;
	game->barrelDespawn.position.x = BARREL_WIDTH;
	game->barrelDespawn.position.y = SCREEN_HEIGHT - BARREL_HEIGHT;

	game->finish.active = 1;
	game->finish.position.x = 360;
	game->finish.position.y = 130;

	game->coin[0].active = 1;
	game->coin[0].position.x = SCREEN_WIDTH - 3 * PLATFORM_WIDTH;
	game->coin[0].position.y = SCREEN_HEIGHT * 3 / 5;

	game->coin[1].active = 1;
	game->coin[1].position.x = game->finish.position.x;
	game->coin[1].position.y = game->finish.position.y + PLAYER_HEIGHT * 3;
}

void loadTwo(game_t* game, player_t* player)
{
	loadEmpty(game, player);
	player->position.x = SCREEN_WIDTH * 7 / 8;
	player->position.y = SCREEN_HEIGHT - PLAYER_HEIGHT - 2 * PLATFORM_HEIGHT;
	xy_t none = { 0, 0 };
	player->speed = none;
	player->acceleration = none;
	int k = 0;

	for (int i = 0; i < 16; i++)
	{
		game->platform[k].active = 1;
		game->platform[k].available = 0;
		game->platform[k].lean = 0;
		game->platform[k].position.x = PLATFORM_WIDTH * (1 + 2 * i);
		game->platform[k].position.y = SCREEN_HEIGHT - PLATFORM_HEIGHT;
		k++;
	}
	for (int i = 0; i < 16; i++)
	{
		game->platform[k].active = 1;
		game->platform[k].available = 0;
		game->platform[k].lean = 0;
		game->platform[k].position.x = PLATFORM_WIDTH * (1 + 2 * i);
		game->platform[k].position.y = SCREEN_HEIGHT - SCREEN_HEIGHT * 2 / 3;
		k++;
	}
	for (int i = 0; i < 16; i++)
	{
		game->platform[k].active = 1;
		game->platform[k].available = 0;
		game->platform[k].lean = 0;
		game->platform[k].position.x = PLATFORM_WIDTH * (1 + 2 * i);
		game->platform[k].position.y = SCREEN_HEIGHT - SCREEN_HEIGHT * 2 / 5;
		k++;
	}
	for (int i = 0; i < 6; i++)
	{
		game->platform[k].active = 1;
		game->platform[k].available = 0;
		game->platform[k].lean = 0;
		game->platform[k].position.x = PLATFORM_WIDTH * (13 + 2 * i);
		game->platform[k].position.y = SCREEN_HEIGHT * 4 / 5 - PLATFORM_HEIGHT;
		k++;
	}
	game->platform[34].available = 1;
	game->platform[42].available = 1;
	game->platform[23].active = 0;
	game->platform[24].active = 0;
	game->platform[38].active = 0;
	game->platform[39].active = 0;
	game->platform[40].active = 0;
	k = 0;
	for (int i = 0; i < 20; i++)
	{
		game->ladder[k].active = 1;
		game->ladder[k].position.x = PLATFORM_WIDTH * 5;
		game->ladder[k].position.y = SCREEN_HEIGHT - PLATFORM_HEIGHT * 2 * (i);
		k++;
	}
	for (int i = 10; i < 19; i++)
	{
		game->ladder[k].active = 1;
		game->ladder[k].position.x = PLATFORM_WIDTH * 21;
		game->ladder[k].position.y = SCREEN_HEIGHT - PLATFORM_HEIGHT * 2 * (i + 1);
		k++;
	}
	game->coin[0].active = 1;
	game->coin[0].position.x = SCREEN_WIDTH - 3 * PLATFORM_WIDTH;
	game->coin[0].position.y = SCREEN_HEIGHT * 2 / 3;

	game->kong.active = 1;
	game->kong.position.x = SCREEN_WIDTH - 3 * PLATFORM_WIDTH;
	game->kong.position.y = SCREEN_HEIGHT - SCREEN_HEIGHT * 2 / 3 - KONG_HEIGHT - PLATFORM_HEIGHT;

	game->barrelDespawn.active = 1;
	game->barrelDespawn.position.x = BARREL_WIDTH;
	game->barrelDespawn.position.y = SCREEN_HEIGHT - BARREL_HEIGHT;

	game->finish.active = 1;
	game->finish.position.x = SCREEN_WIDTH - 2 * FINISH_WIDTH;
	game->finish.position.y = SCREEN_HEIGHT - SCREEN_HEIGHT * 2 / 5 - 2 * FINISH_HEIGHT;
}

void loadThree(game_t* game, player_t* player)
{
	loadEmpty(game, player);
	player->position.x = 3 * PLATFORM_WIDTH;
	player->position.y = SCREEN_HEIGHT - PLAYER_HEIGHT - 2 * (PLATFORM_HEIGHT + 1);
	xy_t none = { 0, 0 };
	player->speed = none;
	player->acceleration = none;
	int k = 0;
	for (int i = 0; i < 16; i++)
	{
		game->platform[k].active = 1;
		game->platform[k].available = 0;
		game->platform[k].lean = LEFT;
		game->platform[k].position.x = PLATFORM_WIDTH * (1 + 2 * i);
		game->platform[k].position.y = SCREEN_HEIGHT - PLATFORM_HEIGHT;
		k++;
	}
	for (int i = 0; i < 12; i++)
	{
		game->platform[k].active = 1;
		game->platform[k].available = 0;
		game->platform[k].lean = RIGHT;
		game->platform[k].position.x = PLATFORM_WIDTH * (5 + 2 * i);
		game->platform[k].position.y = SCREEN_HEIGHT * 3 / 4 - PLATFORM_HEIGHT + (i - 7) * 2 + 1;
		k++;
	}
	for (int i = 0; i < 12; i++)
	{
		game->platform[k].active = 1;
		game->platform[k].available = 0;
		game->platform[k].lean = 0;
		game->platform[k].position.x = PLATFORM_WIDTH * (9 + 2 * i);
		game->platform[k].position.y = SCREEN_HEIGHT * 1 / 2 - PLATFORM_HEIGHT;
		k++;
	}
	for (int i = 0; i < 4; i++)
	{
		game->platform[k].active = 1;
		game->platform[k].available = 0;
		game->platform[k].lean = 0;
		game->platform[k].position.x = SCREEN_WIDTH * 3 / 4 + PLATFORM_WIDTH * (1 + 2 * i);
		game->platform[k].position.y = SCREEN_HEIGHT * 1 / 4 - PLATFORM_HEIGHT;
		k++;
	}
	game->platform[26].available = 1;
	game->platform[30].available = 1;
	k = 0;
	for (int i = 0; i < 12; i++)
	{
		game->ladder[k].active = 1;
		game->ladder[k].position.x = SCREEN_WIDTH - PLATFORM_WIDTH * 7;
		game->ladder[k].position.y = SCREEN_HEIGHT - PLATFORM_HEIGHT * (2 * i + 1);
		k++;
	}
	for (int i = 0; i < 11; i++)
	{
		game->ladder[k].active = 1;
		game->ladder[k].position.x = PLATFORM_WIDTH * 13;
		game->ladder[k].position.y = SCREEN_HEIGHT * 2 / 3 - PLATFORM_HEIGHT * 2 * (i - 2);
		k++;
	}

	game->kong.active = 1;
	game->kong.position.x = SCREEN_WIDTH - 3 * PLATFORM_WIDTH;;
	game->kong.position.y = SCREEN_HEIGHT * 1 / 4 - KONG_HEIGHT - 2 * PLATFORM_HEIGHT;

	game->barrelDespawn.active = 1;
	game->barrelDespawn.position.x = BARREL_WIDTH;
	game->barrelDespawn.position.y = SCREEN_HEIGHT - BARREL_HEIGHT;

	game->finish.active = 1;
	game->finish.position.x = SCREEN_WIDTH - 2 * FINISH_WIDTH;
	game->finish.position.y = SCREEN_HEIGHT * 1 / 2 - KONG_HEIGHT - 2 * PLATFORM_HEIGHT;

	game->coin[0].active = 1;
	game->coin[0].position.x = PLATFORM_WIDTH * 2;
	game->coin[0].position.y = SCREEN_HEIGHT * 2 / 5;
}

void loadNew(game_t* game, player_t* player, double* time)
{
	//loads new game
	loadOne(game, player);
	game->score = 0;
	game->stage = 1;
	game->scoreText.deathTime = 0;
	*time = 0;
}

void loadLevel(game_t* game, player_t* player)
{
	//loads current level
	if (game->stage == 1)loadOne(game, player);
	if (game->stage == 2)loadTwo(game, player);
	if (game->stage == 3)loadThree(game, player);
}