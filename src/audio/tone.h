#ifndef AUDIO_TONE_H
#define AUDIO_TONE_H

/* Square-wave tone on TONE_PIN, frequency in Hz. */
void tone_set(unsigned int freqHz);

/* Silences whatever tone_set() last started - detaches the ticker so it
 * stops toggling and leaves the pin low. */
void tone_stop();

#endif /* AUDIO_TONE_H */
