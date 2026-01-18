/*
 * globals.h - Variabile globale pentru Laboratorul Alchimistului
 */

#ifndef GLOBALS_H
#define GLOBALS_H

#include "config.h"

// Punctul de referinta (centrul mesei)
extern float Refx, Refy, Refz;

// Unghiuri pentru survolare camera
extern float alpha;  // unghi vertical
extern float beta;   // unghi orizontal
extern float dist;   // distanta de la punct referinta

// Pozitia observatorului
extern float Obsx, Obsy, Obsz;

// Timp pentru animatii
extern float globalTime;
extern float deltaTime;
extern int lastTime;

// Animatie lumanari (flame flicker)
extern float candleFlicker[NUM_CANDLES];
extern float candlePhase[NUM_CANDLES];

// Animatie lichide (bubble)
extern float bubblePhase[NUM_FLASKS];

// Particule praf
struct DustParticle {
    float x, y, z;
    float vx, vy, vz;
    float size;
    float alpha;
    float lifetime;
};
extern DustParticle dustParticles[NUM_DUST_PARTICLES];

// Pozitii lumanari
struct CandlePos {
    float x, y, z;
    float intensity;
};
extern CandlePos candlePositions[NUM_CANDLES];

// Functii utilitar
float randomFloat(float min, float max);
void initRandomSeed();

#endif // GLOBALS_H
