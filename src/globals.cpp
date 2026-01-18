/*
 * globals.cpp - Definitii variabile globale
 */

#include "globals.h"

// Punctul de referinta (centrul mesei)
float Refx = 0.0f, Refy = DESK_HEIGHT + 0.5f, Refz = 0.0f;

// Unghiuri pentru survolare camera
float alpha = 0.35f;   // unghi vertical (privire usor de sus)
float beta = -0.5f;    // unghi orizontal
float dist = 6.0f;     // distanta de la punct referinta

// Pozitia observatorului
float Obsx, Obsy, Obsz;

// Timp pentru animatii
float globalTime = 0.0f;
float deltaTime = 0.0f;
int lastTime = 0;

// Animatie lumanari (flame flicker)
float candleFlicker[NUM_CANDLES] = {0.0f};
float candlePhase[NUM_CANDLES] = {0.0f};

// Animatie lichide (bubble)
float bubblePhase[NUM_FLASKS] = {0.0f};

// Particule praf
DustParticle dustParticles[NUM_DUST_PARTICLES];

// Pozitii lumanari - amplasate strategic
CandlePos candlePositions[NUM_CANDLES] = {
    { -1.2f, DESK_HEIGHT + DESK_TOP_THICKNESS, -0.5f, 1.0f },   // Stanga-spate masa
    {  1.4f, DESK_HEIGHT + DESK_TOP_THICKNESS, -0.6f, 0.85f },  // Dreapta-spate masa
    { -0.3f, DESK_HEIGHT + DESK_TOP_THICKNESS,  0.7f, 0.9f },   // Centru-fata masa
    {  2.5f, 0.0f, -3.5f, 0.7f }                                 // Pe podea, colt
};

// Functii utilitar
void initRandomSeed() {
    srand(static_cast<unsigned int>(time(nullptr)));
}

float randomFloat(float min, float max) {
    return min + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / (max - min)));
}
