#ifndef ROTA_SPEAKER_H
#define ROTA_SPEAKER_H

#include <stdint.h>

#define DEFAULT_SPEAKER_HERTZ 1193180

void set_speaker_hertz(uint16_t hertz);
void start_speaker();
void stop_speaker();

#endif //ROTA_SPEAKER_H
