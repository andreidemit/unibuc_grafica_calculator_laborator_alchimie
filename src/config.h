/*
 * config.h - Configuratii pentru Laboratorul Alchimistului
 * Medieval Alchemist's Laboratory - OpenGL Scene
 */

#ifndef CONFIG_H
#define CONFIG_H

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <cmath>
#include <cstdlib>
#include <ctime>

// Constante matematice
const float PI = 3.141592653589793f;
const float TWO_PI = 6.283185307179586f;

// Dimensiuni fereastra
const int WINDOW_WIDTH = 1280;
const int WINDOW_HEIGHT = 720;

// Limiti pentru navigare camera
const float DIST_MIN = 3.0f;
const float DIST_MAX = 20.0f;
const float DIST_STEP = 0.3f;

// Dimensiuni camera (incapere)
const float ROOM_WIDTH = 20.0f;
const float ROOM_DEPTH = 20.0f;
const float ROOM_HEIGHT = 8.0f;

// Dimensiuni masa
const float DESK_WIDTH = 4.0f;
const float DESK_DEPTH = 2.0f;
const float DESK_HEIGHT = 1.2f;
const float DESK_TOP_THICKNESS = 0.1f;
const float DESK_LEG_SIZE = 0.15f;

// Numar obiecte
const int NUM_CANDLES = 4;
const int NUM_FLASKS = 8;
const int NUM_JARS = 6;
const int NUM_BOOKS = 5;
const int NUM_SCROLLS = 4;
const int NUM_HERBS = 8;
const int NUM_DUST_PARTICLES = 1000;

// Culori fluorescente pentru lichide
struct GlowColor {
    float r, g, b;
    float glowIntensity;
};

#endif // CONFIG_H
