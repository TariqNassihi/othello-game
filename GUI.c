#include "GUI.h"
#include "board.h"

/*
 * De renderer wordt gebruikt om figuren of sprites te tekenen in het venster.
 * De renderer wordt geïnitialiseerd in de initialize_window-functie.
 */

static SDL_Renderer *renderer;

/*
 * Deze textures verwijst naar een van de BMP afbeeldingen die getekend kunnen worden.
 */
static SDL_Texture *black_stone_texture = NULL;
static SDL_Texture *white_stone_texture = NULL;
static SDL_Texture *empty_texture = NULL;

/*
 * Dit is het venster dat getoond zal worden en waarin het speelveld wordt weergegeven.
 * Dit venster wordt aangemaakt bij het initialiseren van de GUI en wordt weer afgebroken
 * wanneer het spel ten einde komt.
 */
static SDL_Window *window;

/*
 * ze houden de laatste positie bij waar de gebruiker geklikt heeft.
 */

int mouse_x = 0;
int mouse_y = 0;

/*
 * Geeft aan of de applicatie moet verdergaan.
 * Dit is waar zolang de gebruiker de applicatie niet wilt afsluiten door op het kruisje te klikken.
 */

int should_continue = 1;

char turn = white; // geeft aan welke speler een steen mag nu plaatsen

/*
 * SDL genereert heel veel gebruikersevents terwijl de applicatie wordt uitgevoerd,
 * maar veel van die events zijn helemaal niet belangrijk voor de rest van de applicatie.
 * Deze functie filtert de belangrijke van de niet-belangrijke events, zodat het behandelen
 * van de niet-belangrijke events de applicatie niet vertraagt.
 *
 * Controleert of het gegeven SDL event van belang is voor deze applicatie of niet.
 * Geeft een 1 terug als het gegeven event een muisklik-, een keypress,
 * of een quit-event (gebruiker sluit het venster af) is. Geeft een 0 terug als de
 * gegeven pointer NULL is of als het event waarnaar verwezen wordt niet belangrijk
 * is voor de applicatie.
 */

int is_relevant_event(SDL_Event *event)
{
	if (event == NULL)
	{
		return 0;
	}
	return (event->type == SDL_MOUSEBUTTONDOWN) ||
		   (event->type == SDL_KEYDOWN) ||
		   (event->type == SDL_QUIT);
}

void read_input() // Vangt de input uit de GUI op
{
	SDL_Event event;

	while (!SDL_PollEvent(&event) || !is_relevant_event(&event))
	{
	}
	// de mogelijke soorten input
	switch (event.type)
	{
	case SDL_KEYDOWN:
		switch (event.key.keysym.sym)
		{
		case SDLK_o:
			change_player(turn); // Op 'o' gedrukt, dus moet de beurt verandere
			break;
		case SDLK_q:
			should_continue = 0; // op 'q' gedrukt, game moet stoppen
			break;
		}
		break;
	case SDL_QUIT:
		should_continue = 0; // kruisje gedrukt
		break;

	case SDL_MOUSEBUTTONDOWN:

		mouse_x = event.button.x;
		mouse_y = event.button.y;

		int x = mouse_y / IMAGE_HEIGHT; // om de vakje te krijgen waar er werdt geklikt
		int y = mouse_x / IMAGE_WIDTH;

		if (test_valid(turn, x, y)) // controleer of je een steen in deze vakje kan steken
		{
			place_stone(turn, x, y); // Zoja, plaats de steen op deze positie en verander de beurt

			change_player(turn);
		}
		break;
	}
}

void change_player(char player) // geef de beurt aan de andere speler
{
	if (player == white)
	{
		turn = black;
	}
	else
	{
		turn = white;
	}
}

void clear_window()
{
	/*
	 * Maakt van wit de achtergrondkleur.
	 */
	SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
	/*
	 * Reset het venster en verandert het naar de kleur die op de lijn hierboven werd vastgelegd.
	 */
	SDL_RenderClear(renderer);
}

/*
 * Tekent de gegeven afbeelding, met als dimensies de gegeven breedte en hoogte, op de gegeven x-y positie.
 */
void draw_rectangle(SDL_Texture *image, int x, int y, int width, int height)
{
	SDL_Rect rectangle = {x, y, width, height};
	/* Tekent de afbeelding op die plaats. */
	SDL_RenderCopy(renderer, image, NULL, &rectangle);
}

/*
 * Tekent het volledige venster.
 */
void draw_window()
{
	clear_window();
	// Teken de afbeelding die overeenkomt met een zwarte steen op de positie waar de speler het laatst geklikt heeft.

	draw_board();
	printf("it's the turn of %c\n", turn);
	/*
	 * De volgende lijn moet zeker uitgevoerd worden op het einde van de functie.
	 * Wanneer aan de renderer gevraagd wordt om iets te tekenen, wordt het venster
	 * pas aangepast wanneer de SDL_RenderPresent-functie wordt aangeroepen.
	 */
	SDL_RenderPresent(renderer);
}

/*
 * Initialiseert het venster en alle andere structuren die gebruikt worden door de GUI.
 */
void initialize_window(const char *title)
{
	/*
	 * Code o.a. gebaseerd op http://lazyfoo.net/tutorials/SDL/02_getting_an_image_on_the_screen/index.php
	 */

	if (SDL_Init(SDL_INIT_VIDEO) < 0)
	{
		printf("Error while initializing SDL: %s\n", SDL_GetError());
		exit(1);
	}

	/*
	 * Maakt het venster aan met gevraagde dimensies.
	 * De titel van het venster zal overeenkomen met de waarde van de title-string.
	 */
	window = SDL_CreateWindow(title, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
	if (window == NULL)
	{
		printf("Error: %s\n", SDL_GetError());
		exit(1);
	}

	/* Initialiseert de renderer. */
	renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_PRESENTVSYNC);
}

/*
 * Laadt alle afbeeldingen die getoond moeten worden in.
 */
void initialize_textures()
{
	/*
	 * Laadt de afbeeldingen in. In deze minimalistische applicatie laden we slechts 1 afbeelding in.
	 * Indien de afbeelding niet kon geladen worden (bv. omdat het pad naar de afbeelding verkeerd is),
	 * geeft SDL_LoadBMP een NULL-pointer terug.
	 */

	SDL_Surface *black_stone_surface = SDL_LoadBMP("Images/black.bmp");
	SDL_Surface *white_stone_surface = SDL_LoadBMP("Images/white.bmp");
	SDL_Surface *empty_surface = SDL_LoadBMP("Images/empty.bmp");

	/*
	 * Zet deze afbeelding om naar een texture die getoond kan worden in het venster.
	 * Indien de texture niet kon omgezet worden, geeft de functie een NULL-pointer terug.
	 */
	black_stone_texture = SDL_CreateTextureFromSurface(renderer, black_stone_surface);
	white_stone_texture = SDL_CreateTextureFromSurface(renderer, white_stone_surface);
	empty_texture = SDL_CreateTextureFromSurface(renderer, empty_surface);

	/* Dealloceer het SDL_Surface dat werd aangemaakt. */
	SDL_FreeSurface(black_stone_surface);
	SDL_FreeSurface(white_stone_surface);
	SDL_FreeSurface(empty_surface);
}

void update_board(int x, int y, char player)
// Het bord wordt geüpdatet op basis van de huidige toestand van het spel, met de juiste kleuren voor stenen.
{
	if (player == white)
	{
		draw_rectangle(white_stone_texture, x, y, IMAGE_WIDTH, IMAGE_HEIGHT);
	}
	else
	{
		draw_rectangle(black_stone_texture, x, y, IMAGE_WIDTH, IMAGE_HEIGHT);
	}
}

void draw_board()
// Het bord wordt getekend
{
	for (int i = 0; i < size_row; i++)
	{
		for (int j = 0; j < size_column; j++)
		{
			int x = j * IMAGE_WIDTH;
			int y = i * IMAGE_HEIGHT;

			if (board[i][j] == white)
			{
				draw_rectangle(white_stone_texture, x, y, IMAGE_WIDTH, IMAGE_HEIGHT);
			}
			else if (board[i][j] == black)
			{
				draw_rectangle(black_stone_texture, x, y, IMAGE_WIDTH, IMAGE_HEIGHT);
			}
			else if (board[i][j] == empty)
			{
				draw_rectangle(empty_texture, x, y, IMAGE_WIDTH, IMAGE_HEIGHT);
			}
		}
	}
}

/*
 * Initialiseert onder het venster waarin het speelveld getoond zal worden, en de texture van de afbeelding die getoond zal worden.
 * Deze functie moet aangeroepen worden aan het begin van het spel, vooraleer je de spelwereld begint te tekenen.
 */
void initialize_gui()
{
	initialize_window("Othello");
	initialize_textures();
}

void free_gui()
{
	/* Dealloceert de ingeladen afbeelding. */

	SDL_DestroyTexture(black_stone_texture);
	SDL_DestroyTexture(white_stone_texture);
	SDL_DestroyTexture(empty_texture);

	/* Dealloceert de renderer. */

	SDL_DestroyRenderer(renderer);

	/* Dealloceert het venster. */

	SDL_DestroyWindow(window);

	/* Stopt SDL. */

	SDL_Quit();
}

void scan_file(const char *filename)
// status van het game in te lezen vanuit een tekstbestand en het bordt tekenen zoals het geven is
{
	FILE *file = fopen(filename, "r");

	int read_size_row, read_size_column;
	char current_player;

	if (fscanf(file, "%d %d %c", &read_size_row, &read_size_column, &current_player) == 3)
	// lees de 3 eerste elementen van het file en zet ze in de variables, als het niet
	// gelijk is aan 3 dan is er een fout in het inlezen van het tekstbestand
	{

		size_row = read_size_row;
		size_column = read_size_column;

		initializeBoard();

		turn = current_player;

		for (int i = 0; i < size_row; i++)
		{
			for (int j = 0; j < size_column; j++)
			{
				char position;
				if (fscanf(file, " %c", &position) == 1)
				{
					if (position == 'X')
					{
						board[i][j] = empty;
					}
					else if (position == 'W')
					{
						board[i][j] = white;
					}
					else if (position == 'B')
					{
						board[i][j] = black;
					}
				}
			}
		}
	}
	else
	{
		printf("Fout bij het lezen van gegevens uit het tekstbestand.\n");
	}

	fclose(file);
}
