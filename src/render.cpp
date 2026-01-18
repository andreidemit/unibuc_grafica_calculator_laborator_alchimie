/*
 * render.cpp - Implementare sistem de randare
 */

#include "render.h"
#include "globals.h"
#include "obiect.h"
#include <iostream>

// Variabile control randare
bool showFog = true;
bool animationsEnabled = true;
bool lightingEnabled = true;

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
    
    setupCamera();
    setupLighting();
    
    // Randare scena principala
    drawLaboratory();
    
    // Randare efecte transparente (trebuie randate la final)
    if (showFog) {
        drawVolumetricFog();
    }
    
    // Particule praf
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glDepthMask(GL_FALSE);
    
    for(int i=0; i<NUM_DUST_PARTICLES; i++) {
        glPushMatrix();
        glTranslatef(dustParticles[i].x, dustParticles[i].y, dustParticles[i].z);
        glColor4f(0.8f, 0.8f, 0.7f, dustParticles[i].alpha);
        glutSolidSphere(dustParticles[i].size, 4, 4);
        glPopMatrix();
    }
    
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    
    glutSwapBuffers();
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    float ratio = (float)w / (float)h;
    
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glViewport(0, 0, w, h);
    gluPerspective(60.0f, ratio, 0.1f, 100.0f);
    
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void idle() {
    if (!animationsEnabled) return;
    
    int currentTime = glutGet(GLUT_ELAPSED_TIME);
    deltaTime = (currentTime - lastTime) / 1000.0f;
    lastTime = currentTime;
    globalTime += deltaTime;
    
    updateDustParticles(deltaTime);
    updateCandleFlicker(deltaTime);
    updateBubbles(deltaTime);
    
    glutPostRedisplay();
}

void init() {
    glClearColor(0.05f, 0.05f, 0.08f, 1.0f); // Fundal foarte intunecat
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_NORMALIZE);
    glShadeModel(GL_SMOOTH);
    
    // Iluminare
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0); // Lumina ambientala generala (luna)
    
    // Lumini punctiforme pentru lumanari
    glEnable(GL_LIGHT1);
    glEnable(GL_LIGHT2);
    glEnable(GL_LIGHT3);
    glEnable(GL_LIGHT4);
    
    // Ceata
    glEnable(GL_FOG);
    GLfloat fogColor[] = { 0.05f, 0.05f, 0.08f, 1.0f }; // Culoare ceata asemanatoare cu fundalul
    glFogfv(GL_FOG_COLOR, fogColor);
    glFogi(GL_FOG_MODE, GL_EXP2); // Ceata exponentiala
    glFogf(GL_FOG_DENSITY, 0.08f); // Densitate ceata
    glHint(GL_FOG_HINT, GL_NICEST); // Cel mai bun efect de ceata
    
    lastTime = glutGet(GLUT_ELAPSED_TIME);
}

void setupCamera() {
    // Pozitia observatorului
    Obsx = Refx + dist * cos(alpha) * cos(beta);
    Obsy = Refy + dist * sin(alpha);
    Obsz = Refz + dist * cos(alpha) * sin(beta);
    
    // Limite camera sa nu intre sub podea
    if (Obsy < 0.5f) Obsy = 0.5f;
    
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(Obsx, Obsy, Obsz, Refx, Refy, Refz, 0.0f, 1.0f, 0.0f);
}

void setupLighting() {
    if (!lightingEnabled) {
        glDisable(GL_LIGHTING);
        return;
    }
    glEnable(GL_LIGHTING);
    
    // Lumina ambientala globala (mai puternica pentru debug)
    GLfloat global_ambient[] = { 0.3f, 0.3f, 0.35f, 1.0f };
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, global_ambient);
    glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_TRUE);
    
    // LIGHT0 - Lumina lunii (albastruie, directionala)
    GLfloat moon_pos[] = { -5.0f, 10.0f, -5.0f, 0.0f }; // Directionala
    GLfloat moon_diffuse[] = { 0.2f, 0.2f, 0.4f, 1.0f };
    GLfloat moon_specular[] = { 0.3f, 0.3f, 0.5f, 1.0f };
    
    glLightfv(GL_LIGHT0, GL_POSITION, moon_pos);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, moon_diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, moon_specular);
    
    // Lumini lumanari (calde, punctiforme, atenuare patratica)
    // Configuram luminile dinamice bazate pe pozitiile lumanarilor
    
    GLfloat candle_diffuse[] = { 1.0f, 0.6f, 0.2f, 1.0f }; // Portocaliu
    GLfloat candle_specular[] = { 1.0f, 0.8f, 0.4f, 1.0f };
    
    // Setam atenuarea pentru lumini punctiforme realiste
    glLightf(GL_LIGHT1, GL_CONSTANT_ATTENUATION, 1.0f);
    glLightf(GL_LIGHT1, GL_LINEAR_ATTENUATION, 0.2f);
    glLightf(GL_LIGHT1, GL_QUADRATIC_ATTENUATION, 0.1f);
    
    glLightf(GL_LIGHT2, GL_CONSTANT_ATTENUATION, 1.0f);
    glLightf(GL_LIGHT2, GL_LINEAR_ATTENUATION, 0.2f);
    glLightf(GL_LIGHT2, GL_QUADRATIC_ATTENUATION, 0.1f);
    
    // Pozitionam luminile la lumanari
    // Lumanare 1
    GLfloat pos1[] = { candlePositions[0].x, candlePositions[0].y + 0.4f, candlePositions[0].z, 1.0f };
    float intensity1 = candlePositions[0].intensity * candleFlicker[0];
    GLfloat diff1[] = { candle_diffuse[0]*intensity1, candle_diffuse[1]*intensity1, candle_diffuse[2]*intensity1, 1.0f };
    glLightfv(GL_LIGHT1, GL_POSITION, pos1);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, diff1);
    glLightfv(GL_LIGHT1, GL_SPECULAR, candle_specular);
    
    // Lumanare 2
    GLfloat pos2[] = { candlePositions[1].x, candlePositions[1].y + 0.4f, candlePositions[1].z, 1.0f };
    float intensity2 = candlePositions[1].intensity * candleFlicker[1];
    GLfloat diff2[] = { candle_diffuse[0]*intensity2, candle_diffuse[1]*intensity2, candle_diffuse[2]*intensity2, 1.0f };
    glLightfv(GL_LIGHT2, GL_POSITION, pos2);
    glLightfv(GL_LIGHT2, GL_DIFFUSE, diff2);
    glLightfv(GL_LIGHT2, GL_SPECULAR, candle_specular);
    
    // Lumanare 3 (centru)
    GLfloat pos3[] = { candlePositions[2].x, candlePositions[2].y + 0.4f, candlePositions[2].z, 1.0f };
    float intensity3 = candlePositions[2].intensity * candleFlicker[2];
    GLfloat diff3[] = { candle_diffuse[0]*intensity3, candle_diffuse[1]*intensity3, candle_diffuse[2]*intensity3, 1.0f };
    glLightfv(GL_LIGHT3, GL_POSITION, pos3);
    glLightfv(GL_LIGHT3, GL_DIFFUSE, diff3);
    
    // Glow de la lichide fluorescente (simulat prin LIGHT4 pozitionat langa un vas)
    GLfloat glow_pos[] = { -0.5f, DESK_HEIGHT + 0.5f, 0.0f, 1.0f };
    GLfloat glow_col[] = { 0.0f, 0.8f, 0.2f, 1.0f }; // Verde neon
    glLightfv(GL_LIGHT4, GL_POSITION, glow_pos);
    glLightfv(GL_LIGHT4, GL_DIFFUSE, glow_col);
    glLightf(GL_LIGHT4, GL_LINEAR_ATTENUATION, 0.5f);
    glLightf(GL_LIGHT4, GL_QUADRATIC_ATTENUATION, 0.5f);
}

void drawVolumetricFog() {
    // Simulare simpla de "god rays" sau atmosfera densa
    // Desenam conuri transparente foarte subtile de la sursele de lumina
    
    glPushAttrib(GL_ALL_ATTRIB_BITS);
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glDepthMask(GL_FALSE);
    
    // Conuri de lumina de la lumanari
    for(int i=0; i<NUM_CANDLES; i++) {
        glPushMatrix();
        glTranslatef(candlePositions[i].x, candlePositions[i].y + 0.4f, candlePositions[i].z);
        
        // Culoare galbuie, foarte transparenta
        glColor4f(0.8f, 0.6f, 0.2f, 0.05f * candleFlicker[i]);
        
        // Orientat in sus
        glRotatef(-90, 1, 0, 0);
        glutSolidCone(0.5f, 1.5f, 16, 4);
        
        // Halou in jurul flacarii
        glColor4f(1.0f, 0.8f, 0.4f, 0.1f * candleFlicker[i]);
        glutSolidSphere(0.15f, 16, 16);
        
        glPopMatrix();
    }
    
    // Glow in jurul vaselor fluorescente
    glPushMatrix();
    glTranslatef(-0.5f, DESK_HEIGHT + 0.4f, 0.0f);
    glColor4f(0.0f, 1.0f, 0.2f, 0.08f); // Verde
    glutSolidSphere(0.6f, 20, 20);
    glPopMatrix();
    
    glDepthMask(GL_TRUE);
    glPopAttrib();
}
