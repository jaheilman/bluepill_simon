#ifndef TONEGEN_H
#define TONEGEN_H

#include <Arduino.h>

template <size_t numberOfTones>
class ToneGen {
public:
    ToneGen() {
        numTones = numberOfTones;
        // Initialize arrays if needed
        for (size_t i = 0; i < numTones; ++i) {
            frequencies[i] = 0;
            durations[i] = 0;
        }
    }

    void addTone(uint16_t freq, uint16_t duration) {
        if (currentIndex < numTones) {
            setTone(currentIndex, freq, duration);
            currentIndex++;
        }
    }
    void setTone(size_t index, uint16_t freq, uint16_t duration) {
        if (index < numTones) {
            frequencies[index] = freq;
            durations[index] = duration;
        }
    }

    void getTone(size_t index, uint16_t &freq, uint16_t &duration) {
        if (index < numTones) {
            freq = frequencies[index];
            duration = durations[index];
        }
    }

    size_t getNumTones() { return numTones_; }

    void playAll(uint8_t pin) {
        for (size_t i = 0; i < numTones; ++i) {
            if (frequencies[i] > 0 && durations[i] > 0) {
                tone(pin, frequencies[i], durations[i]);
                delay(durations[i]);
                noTone(pin);
            }
        }
    }

private:
    uint16_t frequencies[numTones];
    uint16_t durations[numTones];
    size_t currentIndex = 0;
    size_t numTones;
};

#endif // TONEGEN_H
