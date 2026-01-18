/*
 * input.cpp - Implementare gestionare input
 */

#include "input.h"
#include "globals.h"
#include <iostream>

// Variabile externe din render.cpp
extern bool showFog;
extern bool animationsEnabled;
extern bool lightingEnabled;

void keyboard(unsigned char key, int x, int y) {
    (void)x; (void)y; // Evita warning unused parameter
    
    switch(key) {
        case 27: // ESC
            exit(0);
            break;
            
        case '+':
        case '=':
            // Zoom in
            if (dist > DIST_MIN) {
                dist -= DIST_STEP;
            }
            break;
            
        case '-':
        case '_':
            // Zoom out
            if (dist < DIST_MAX) {
                dist += DIST_STEP;
            }
            break;
            
        case 'w':
        case 'W':
            // Muta camera sus
            Refy += 0.1f;
            break;
            
        case 's':
        case 'S':
            // Muta camera jos
            Refy -= 0.1f;
            break;
            
        case 'a':
        case 'A':
            // Muta camera stanga
            Refx -= 0.1f;
            break;
            
        case 'd':
        case 'D':
            // Muta camera dreapta
            Refx += 0.1f;
            break;
            
        case ' ':
            // Toggle animatii
            animationsEnabled = !animationsEnabled;
            std::cout << "Animations: " << (animationsEnabled ? "ON" : "OFF") << std::endl;
            break;
            
        case 'f':
        case 'F':
            // Toggle ceata
            showFog = !showFog;
            if (showFog) glEnable(GL_FOG);
            else glDisable(GL_FOG);
            std::cout << "Volumetric Fog: " << (showFog ? "ON" : "OFF") << std::endl;
            break;
            
        case 'l':
        case 'L':
            // Toggle iluminare
            lightingEnabled = !lightingEnabled;
            std::cout << "Lighting: " << (lightingEnabled ? "ON" : "OFF") << std::endl;
            break;
    }
    
    glutPostRedisplay();
}

void processSpecialKeys(int key, int xx, int yy) {
    (void)xx; (void)yy; // Evita warning unused parameter
    
    switch (key) {
        case GLUT_KEY_LEFT:
            beta -= 0.05f;
            break;
        case GLUT_KEY_RIGHT:
            beta += 0.05f;
            break;
        case GLUT_KEY_UP:
            alpha += 0.05f;
            if (alpha > PI/2 - 0.1f) alpha = PI/2 - 0.1f;
            break;
        case GLUT_KEY_DOWN:
            alpha -= 0.05f;
            if (alpha < -PI/2 + 0.1f) alpha = -PI/2 + 0.1f;
            break;
    }
    
    glutPostRedisplay();
}
