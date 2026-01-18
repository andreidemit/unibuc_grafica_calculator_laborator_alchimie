/*
 * render.h - Header pentru functii de randare
 */

#ifndef RENDER_H
#define RENDER_H

#include "config.h"

// Functii principale GLUT
void display();
void reshape(int w, int h);
void idle();
void init();

// Functii auxiliare randare
void setupLighting();
void setupCamera();
void drawVolumetricFog();
void drawGlowEffects();

#endif // RENDER_H
