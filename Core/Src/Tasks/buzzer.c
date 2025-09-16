/*
 * buzzer.c
 *
 *  Created on: Sep 15, 2025
 *      Author: italo
 */


#include "buzzer.h"
#include <stdlib.h>
#include <string.h>

static void play_baroes_da_pisadinha(void);

void buzzer(void *pvParameters) {
	dataFrame_t received_frame;
	TIM3->PSC = 5;
	const char msg[] = "Ai...\r\n";
	HAL_UART_Transmit(&huart2, (uint8_t*)msg, strlen(msg), HAL_MAX_DELAY);

	HAL_TIM_PWM_Start(&htim3,TIM_CHANNEL_1);

	play_baroes_da_pisadinha();

	while(1) {
		xQueueReceive(data_queue, &received_frame, portMAX_DELAY);
		if((received_frame.buttons & (1 << 1)) != 0) {
			play_baroes_da_pisadinha();
		}
	}
}

static void play_baroes_da_pisadinha(void) {
	// change this to make the song slower or faster
	int tempo = 180;

	int melody[] = {
		// Trompete Bb – trecho da imagem (como ESCRITO, não em som de concerto)
		// compasso 1
		CS5,16, CS5,16, CS5,16, CS5,16,  CS5,16, CS5,16, E5,16, E5,16,
		// compasso 2
		CS5,4,  REST,8, REST,8,

		// compasso 3
		CS5,16, CS5,16, CS5,16, CS5,16,  CS5,16, CS5,16, E5,16, E5,16,
		// compasso 4
		FS5,16, FS5,16, E5,8, B4,8,  REST,8,

		// compasso 5
		CS5,16, CS5,16, CS5,16, CS5,16,  CS5,16, CS5,16, E5,16, E5,16,
		// compasso 6
		FS5,16, FS5,16, E5,8, B4,8,  REST,8,

		// Compasso 7
		B4, 16, A4, 16, B4, 8, B4, 16, A4, 16, B4, 16, CS4, 16,
		// Compasso 8
	        D6, 16, CS5, 16, A4, 8, F3, 8, REST, 8
	};

	// sizeof gives the number of bytes, each int value is composed of two bytes (16 bits)
	// there are two values per note (pitch and duration), so for each note there are four bytes
	int notes = sizeof(melody) / sizeof(melody[0]) / 2;

	// this calculates the duration of a whole note in ms
	int wholenote = (60000 * 4) / tempo;

	int divider = 0, noteDuration = 0;

	  // iterate over the notes of the melody.
	  // Remember, the array is twice the number of notes (notes + durations)
	  for (int thisNote = 0; thisNote < notes * 2; thisNote = thisNote + 2) {

	    // calculates the duration of each note
	    divider = melody[thisNote + 1];
	    if (divider > 0) {
	      // regular note, just proceed
	      noteDuration = (wholenote) / divider;
	    } else if (divider < 0) {
	      // dotted notes are represented with negative durations!!
	      noteDuration = (wholenote) / abs(divider);
	      noteDuration *= 1.5; // increases the duration in half for dotted notes
	    }

	    // we only play the note for 90% of the duration, leaving 10% as a pause
//	    tone(buzzer, melody[thisNote], noteDuration * 0.9);
	    TIM3->ARR = melody[thisNote]/5;
	    TIM3->CCR1 = TIM3->ARR/2;

	    vTaskDelay(noteDuration * 0.9);

	    TIM3->ARR = REST/5;
		TIM3->CCR1 = TIM3->ARR/2;

	    vTaskDelay(noteDuration);

	    // Wait for the specief duration before playing the next note.
//	    vTaskDelay(1000);

	    // stop the waveform generation before the next note.
//	    noTone(buzzer);

	  }
}
