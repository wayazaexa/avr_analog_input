#include <stdio.h>
#include <avr/interrupt.h>
#include <stdbool.h>
#include "analogRead.h"
#include "uart.h"
#include "max72xx.h"

#define VERT_PIN 0
#define HORZ_PIN 1

#define BIT_SET(a, b) (a |= (1U << b))
#define BIT_CLEAR(a, b) (a &= ~(1U << b))
#define BIT_FLIP(a, b) (a ^= (1U << b))
#define BIT_CHECK(a, b) (a & (1U << b))

void clear(){
	for(int col = 3; col < 6; col++)
	{
		max7219b_clr(col, 3);
		max7219b_clr(col, 4);
		max7219b_clr(col, 5);
	}
}

void draw(int tal) {
	if(tal == 1) {
		max7219b_set(4, 4);
	}
	else if(tal == 2) {
		max7219b_set(3, 3);
		max7219b_set(5, 5);
	}
	else if(tal == 3) {
		max7219b_set(3, 3);
		max7219b_set(4, 4);
		max7219b_set(5, 5);
	}
	else if(tal == 4) {
		max7219b_set(3, 3);
		max7219b_set(3, 5);
		max7219b_set(5, 3);
		max7219b_set(5, 5);
	}
	else if(tal == 5) {
		max7219b_set(3, 3);
		max7219b_set(3, 5);
		max7219b_set(4, 4);
		max7219b_set(5, 3);
		max7219b_set(5, 5);
	}
	else if(tal == 6) {
		max7219b_set(3, 3);
		max7219b_set(3, 4);
		max7219b_set(3, 5);
		max7219b_set(5, 3);
		max7219b_set(5, 4);
		max7219b_set(5, 5);
	}
	max7219b_out();
}

int main()
{
	BIT_CLEAR(DDRC, VERT_PIN);
	BIT_CLEAR(DDRC, HORZ_PIN);

	init_serial();
	max7219_init();

	int tal = 1;
	bool hasChanged = false;
	bool shouldPrint = true;
	uint16_t oldhorz = 0;
	uint16_t oldvert = 0;

	while (1) {

		// Läs joystick
		uint16_t horz = analogRead(HORZ_PIN);
		uint16_t vert = analogRead(VERT_PIN);

		// Printa horz och vert, men bara om de ändrats
		if (horz != oldhorz) {
			printf("Horz: %u\n", horz);
			oldhorz = horz;
			hasChanged = true;
		}
		if (vert != oldvert) {
			printf("Vert: %u\n", vert);
			oldvert = vert;
			hasChanged = true;
		}

		// Kontrollera om vi läst en signal som innebär modifiering av tal.
		// LEFT: -1, RIGHT: +1, UP: +2, DOWN: -2
		if (hasChanged) {
			if (horz < 300) { // RIGHT
				shouldPrint = true;

				if (++tal == 7) {
					tal = 1;
				}
			}
			else if (horz > 700) { // LEFT
				shouldPrint = true;

				if (--tal == 0) {
					tal = 6;
				}
			}

			if (vert > 700) { // UP
				shouldPrint = true;
				tal += 2;

				if (tal > 6) {
					tal -= 6;
				}
			}
			else if (vert < 300) { // DOWN
				shouldPrint = true;
				tal -= 2;

				if (tal < 1) {
					tal += 6;
				}
			}
			hasChanged = false;
		}

		if (shouldPrint) {
			shouldPrint = false;
			clear();
			printf("tal: %d\n", tal);
			draw(tal);
		}
	}
	return 0;
}