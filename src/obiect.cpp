/*
 * obiect.cpp - Implementarea obiectelor din laborator
 */

#include "obiect.h"
#include "globals.h"
#include <iostream>

// === INITIALIZARI ===

void initDustParticles() {
    for (int i = 0; i < NUM_DUST_PARTICLES; i++) {
        dustParticles[i].x = randomFloat(-ROOM_WIDTH/2 + 1.0f, ROOM_WIDTH/2 - 1.0f);
        dustParticles[i].y = randomFloat(0.5f, ROOM_HEIGHT - 0.5f);
        dustParticles[i].z = randomFloat(-ROOM_DEPTH/2 + 1.0f, ROOM_DEPTH/2 - 1.0f);
        
        dustParticles[i].vx = randomFloat(-0.05f, 0.05f);
        dustParticles[i].vy = randomFloat(-0.02f, 0.02f);
        dustParticles[i].vz = randomFloat(-0.05f, 0.05f);
        
        dustParticles[i].size = randomFloat(0.01f, 0.03f);
        dustParticles[i].alpha = randomFloat(0.1f, 0.4f);
        dustParticles[i].lifetime = randomFloat(5.0f, 15.0f);
    }
}

void initFlaskBubbles() {
    for (int i = 0; i < NUM_FLASKS; i++) {
        bubblePhase[i] = randomFloat(0.0f, TWO_PI);
    }
}

void initCandleFlicker() {
    for (int i = 0; i < NUM_CANDLES; i++) {
        candlePhase[i] = randomFloat(0.0f, TWO_PI);
        candleFlicker[i] = 1.0f;
    }
}

// === UPDATE ANIMATII ===

void updateDustParticles(float dt) {
    for (int i = 0; i < NUM_DUST_PARTICLES; i++) {
        dustParticles[i].x += dustParticles[i].vx * dt;
        dustParticles[i].y += dustParticles[i].vy * dt;
        dustParticles[i].z += dustParticles[i].vz * dt;
        
        // Reset daca iese din camera
        if (dustParticles[i].x < -ROOM_WIDTH/2 || dustParticles[i].x > ROOM_WIDTH/2 ||
            dustParticles[i].y < 0 || dustParticles[i].y > ROOM_HEIGHT ||
            dustParticles[i].z < -ROOM_DEPTH/2 || dustParticles[i].z > ROOM_DEPTH/2) {
            
            dustParticles[i].x = randomFloat(-ROOM_WIDTH/2 + 1.0f, ROOM_WIDTH/2 - 1.0f);
            dustParticles[i].y = randomFloat(0.5f, ROOM_HEIGHT - 0.5f);
            dustParticles[i].z = randomFloat(-ROOM_DEPTH/2 + 1.0f, ROOM_DEPTH/2 - 1.0f);
        }
    }
}

void updateCandleFlicker(float dt) {
    for (int i = 0; i < NUM_CANDLES; i++) {
        candlePhase[i] += dt * randomFloat(5.0f, 15.0f);
        // Flicker sinusoidal combinat cu zgomot aleator
        float flicker = 0.8f + 0.2f * sin(candlePhase[i]) + randomFloat(-0.1f, 0.1f);
        // Clamp intre 0.7 si 1.1
        if (flicker < 0.7f) flicker = 0.7f;
        if (flicker > 1.1f) flicker = 1.1f;
        candleFlicker[i] = flicker;
    }
}

void updateBubbles(float dt) {
    for (int i = 0; i < NUM_FLASKS; i++) {
        bubblePhase[i] += dt * 2.0f;
        if (bubblePhase[i] > TWO_PI) bubblePhase[i] -= TWO_PI;
    }
}

// === MATERIALE ===

void setMaterial(float r, float g, float b, float shininess, float emission) {
    GLfloat mat_ambient[] = { r * 0.2f, g * 0.2f, b * 0.2f, 1.0f };
    GLfloat mat_diffuse[] = { r, g, b, 1.0f };
    GLfloat mat_specular[] = { 0.5f, 0.5f, 0.5f, 1.0f };
    GLfloat mat_shininess[] = { shininess };
    GLfloat mat_emission[] = { emission * r, emission * g, emission * b, 1.0f };
    
    glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);
    glMaterialfv(GL_FRONT, GL_EMISSION, mat_emission);
}

void setGlassMaterial(float r, float g, float b, float alpha) {
    GLfloat mat_ambient[] = { r * 0.1f, g * 0.1f, b * 0.1f, alpha };
    GLfloat mat_diffuse[] = { r * 0.3f, g * 0.3f, b * 0.3f, alpha };
    GLfloat mat_specular[] = { 0.9f, 0.9f, 0.9f, alpha };
    GLfloat mat_shininess[] = { 100.0f };
    GLfloat mat_emission[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    
    glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);
    glMaterialfv(GL_FRONT, GL_EMISSION, mat_emission);
}

void setWoodMaterial(float darkness) {
    setMaterial(0.4f * darkness, 0.26f * darkness, 0.13f * darkness, 10.0f);
}

void setMetalMaterial(float r, float g, float b) {
    GLfloat mat_ambient[] = { r * 0.2f, g * 0.2f, b * 0.2f, 1.0f };
    GLfloat mat_diffuse[] = { r * 0.6f, g * 0.6f, b * 0.6f, 1.0f };
    GLfloat mat_specular[] = { 0.8f, 0.8f, 0.8f, 1.0f };
    GLfloat mat_shininess[] = { 80.0f };
    
    glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);
}

// === PRIMITIVE ===

void drawSphere(float radius, int slices, int stacks) {
    glutSolidSphere(radius, slices, stacks);
}

void drawCylinder(float baseRadius, float topRadius, float height, int slices) {
    GLUquadric* quad = gluNewQuadric();
    gluQuadricNormals(quad, GLU_SMOOTH);
    gluCylinder(quad, baseRadius, topRadius, height, slices, 1);
    
    // Capace
    glPushMatrix();
    glScalef(1, 1, -1);
    gluDisk(quad, 0, baseRadius, slices, 1);
    glPopMatrix();
    
    glPushMatrix();
    glTranslatef(0, 0, height);
    gluDisk(quad, 0, topRadius, slices, 1);
    glPopMatrix();
    
    gluDeleteQuadric(quad);
}

void drawCone(float baseRadius, float height, int slices) {
    glutSolidCone(baseRadius, height, slices, 1);
}

void drawTorus(float innerRadius, float outerRadius, int sides, int rings) {
    glutSolidTorus(innerRadius, outerRadius, sides, rings);
}

// === OBIECTE LABORATOR ===

void drawDesk() {
    // Blat masa
    glPushMatrix();
    setWoodMaterial(1.0f);
    glTranslatef(0.0f, DESK_HEIGHT, 0.0f);
    glScalef(DESK_WIDTH, DESK_TOP_THICKNESS, DESK_DEPTH);
    glutSolidCube(1.0f);
    glPopMatrix();
    
    // Picioare masa
    float legOffsetX = DESK_WIDTH / 2.0f - DESK_LEG_SIZE;
    float legOffsetZ = DESK_DEPTH / 2.0f - DESK_LEG_SIZE;
    
    drawDeskLeg(-legOffsetX, -legOffsetZ);
    drawDeskLeg(legOffsetX, -legOffsetZ);
    drawDeskLeg(-legOffsetX, legOffsetZ);
    drawDeskLeg(legOffsetX, legOffsetZ);
    
    // Sertare
    drawDeskDrawer(0.0f, DESK_HEIGHT - 0.2f, DESK_DEPTH/2.0f);
    drawDeskDrawer(-1.0f, DESK_HEIGHT - 0.2f, DESK_DEPTH/2.0f);
    drawDeskDrawer(1.0f, DESK_HEIGHT - 0.2f, DESK_DEPTH/2.0f);
}

void drawDeskLeg(float x, float z) {
    glPushMatrix();
    setWoodMaterial(0.9f);
    glTranslatef(x, DESK_HEIGHT / 2.0f, z);
    glScalef(DESK_LEG_SIZE, DESK_HEIGHT, DESK_LEG_SIZE);
    glutSolidCube(1.0f);
    glPopMatrix();
}

void drawDeskDrawer(float x, float y, float z) {
    glPushMatrix();
    setWoodMaterial(1.1f);
    glTranslatef(x, y, z);
    glScalef(0.8f, 0.25f, 0.1f);
    glutSolidCube(1.0f);
    
    // Maner
    setMetalMaterial(0.8f, 0.7f, 0.2f); // Auriu
    glTranslatef(0.0f, 0.0f, 0.5f);
    glutSolidSphere(0.1f, 8, 8);
    glPopMatrix();
}

void drawCandle(float x, float y, float z, float height) {
    glPushMatrix();
    glTranslatef(x, y, z);
    
    // Suport lumanare
    drawCandleHolder(0, 0, 0);
    
    // Corp lumanare
    setMaterial(0.9f, 0.9f, 0.8f, 10.0f); // Ceara
    glPushMatrix();
    glTranslatef(0, 0.05f, 0);
    glRotatef(-90, 1, 0, 0);
    drawCylinder(0.04f, 0.035f, height, 12);
    glPopMatrix();
    
    // Fitil
    setMaterial(0.1f, 0.1f, 0.1f, 0.0f);
    glPushMatrix();
    glTranslatef(0, 0.05f + height, 0);
    glRotatef(-90, 1, 0, 0);
    drawCylinder(0.005f, 0.005f, 0.02f, 4);
    glPopMatrix();
    
    // Flacara
    // Gasim indexul lumanarii bazat pe pozitie (aproximativ)
    int candleIdx = 0;
    for(int i=0; i<NUM_CANDLES; i++) {
        if(abs(candlePositions[i].x - x) < 0.1f && abs(candlePositions[i].z - z) < 0.1f) {
            candleIdx = i;
            break;
        }
    }
    
    drawFlame(0, 0.05f + height + 0.02f, 0, candleFlicker[candleIdx]);
    
    glPopMatrix();
}

void drawCandleHolder(float x, float y, float z) {
    glPushMatrix();
    glTranslatef(x, y, z);
    setMetalMaterial(0.3f, 0.3f, 0.35f); // Fier vechi
    
    // Baza
    glPushMatrix();
    glRotatef(-90, 1, 0, 0);
    drawCylinder(0.1f, 0.05f, 0.02f, 12);
    glPopMatrix();
    
    // Cupa
    glPushMatrix();
    glTranslatef(0, 0.02f, 0);
    glRotatef(-90, 1, 0, 0);
    drawCylinder(0.05f, 0.05f, 0.03f, 12);
    glPopMatrix();
    
    glPopMatrix();
}

void drawFlame(float x, float y, float z, float flicker) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(flicker, flicker * 1.2f, flicker);
    
    // Interior flacara (alb-galben)
    setMaterial(1.0f, 1.0f, 0.5f, 0.0f, 1.0f);
    glutSolidSphere(0.015f, 8, 8);
    
    // Exterior flacara (portocaliu)
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    setMaterial(1.0f, 0.5f, 0.0f, 0.0f, 0.8f);
    glTranslatef(0, 0.01f, 0);
    glScalef(1.0f, 2.0f, 1.0f);
    glutSolidSphere(0.025f, 8, 8);
    glDisable(GL_BLEND);
    
    glPopMatrix();
}

void drawRoundFlask(float x, float y, float z, float scale, float r, float g, float b) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(scale, scale, scale);
    
    // Lichid
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    setMaterial(r, g, b, 50.0f, 0.5f); // Lichid stralucitor
    glutSolidSphere(0.28f, 16, 16);
    glDisable(GL_BLEND);
    
    // Sticla
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    setGlassMaterial(0.8f, 0.9f, 1.0f, 0.3f);
    glutSolidSphere(0.3f, 20, 20);
    
    // Gat
    glPushMatrix();
    glTranslatef(0, 0.25f, 0);
    glRotatef(-90, 1, 0, 0);
    drawCylinder(0.08f, 0.1f, 0.3f, 16);
    glPopMatrix();
    
    // Buza
    glPushMatrix();
    glTranslatef(0, 0.55f, 0);
    glRotatef(-90, 1, 0, 0);
    glutSolidTorus(0.02f, 0.1f, 8, 16);
    glPopMatrix();
    
    glDisable(GL_BLEND);
    glPopMatrix();
}

void drawAlembic(float x, float y, float z, float scale, float r, float g, float b) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(scale, scale, scale);
    
    // Baza sferica
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    // Lichid
    setMaterial(r, g, b, 50.0f, 0.4f);
    glutSolidSphere(0.28f, 16, 16);
    
    // Sticla
    setGlassMaterial(0.8f, 0.9f, 1.0f, 0.3f);
    glutSolidSphere(0.3f, 20, 20);
    
    // Gat lung curbat (aproximat prin cilindri rotiti)
    glPushMatrix();
    glTranslatef(0, 0.25f, 0);
    glRotatef(-15, 0, 0, 1);
    glRotatef(-90, 1, 0, 0);
    drawCylinder(0.08f, 0.06f, 0.4f, 16);
    
    glTranslatef(0, 0, 0.4f);
    glRotatef(45, 0, 1, 0);
    drawCylinder(0.06f, 0.04f, 0.3f, 16);
    
    glTranslatef(0, 0, 0.3f);
    glRotatef(30, 0, 1, 0);
    drawCylinder(0.04f, 0.02f, 0.2f, 16);
    glPopMatrix();
    
    glDisable(GL_BLEND);
    glPopMatrix();
}

void drawBook(float x, float y, float z, float rotY, float r, float g, float b, bool open) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(rotY, 0, 1, 0);
    
    if (open) {
        // Carte deschisa
        setMaterial(r, g, b, 10.0f); // Coperta
        
        // Coperta stanga
        glPushMatrix();
        glTranslatef(-0.15f, 0.02f, 0);
        glRotatef(-10, 0, 0, 1);
        glScalef(0.3f, 0.02f, 0.4f);
        glutSolidCube(1.0f);
        glPopMatrix();
        
        // Coperta dreapta
        glPushMatrix();
        glTranslatef(0.15f, 0.02f, 0);
        glRotatef(10, 0, 0, 1);
        glScalef(0.3f, 0.02f, 0.4f);
        glutSolidCube(1.0f);
        glPopMatrix();
        
        // Pagini (alb-galbui)
        setMaterial(0.9f, 0.85f, 0.7f, 5.0f);
        
        glPushMatrix();
        glTranslatef(-0.14f, 0.04f, 0);
        glRotatef(-10, 0, 0, 1);
        glScalef(0.28f, 0.03f, 0.38f);
        glutSolidCube(1.0f);
        glPopMatrix();
        
        glPushMatrix();
        glTranslatef(0.14f, 0.04f, 0);
        glRotatef(10, 0, 0, 1);
        glScalef(0.28f, 0.03f, 0.38f);
        glutSolidCube(1.0f);
        glPopMatrix();
        
    } else {
        // Carte inchisa
        setMaterial(r, g, b, 10.0f); // Coperta
        glScalef(0.3f, 0.05f, 0.4f);
        glutSolidCube(1.0f);
        
        // Pagini pe margini
        setMaterial(0.9f, 0.85f, 0.7f, 5.0f);
        glScalef(0.95f, 0.8f, 0.95f);
        glutSolidCube(1.0f);
    }
    
    glPopMatrix();
}

void drawScroll(float x, float y, float z, float rotY, bool unrolled) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(rotY, 0, 1, 0);
    
    setMaterial(0.9f, 0.85f, 0.7f, 5.0f); // Hartie veche
    
    if (unrolled) {
        // Pergament desfasurat
        glPushMatrix();
        glScalef(0.4f, 0.01f, 0.6f);
        glutSolidCube(1.0f);
        glPopMatrix();
        
        // Rulouri la capete
        glPushMatrix();
        glTranslatef(0, 0.02f, -0.3f);
        glRotatef(90, 0, 1, 0);
        drawCylinder(0.03f, 0.03f, 0.4f, 12);
        glPopMatrix();
        
        glPushMatrix();
        glTranslatef(0, 0.02f, 0.3f);
        glRotatef(90, 0, 1, 0);
        drawCylinder(0.03f, 0.03f, 0.4f, 12);
        glPopMatrix();
    } else {
        // Pergament rulat
        glRotatef(90, 0, 0, 1);
        drawCylinder(0.04f, 0.04f, 0.4f, 12);
    }
    
    glPopMatrix();
}

void drawHerbBundle(float x, float y, float z, float rotZ) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(rotZ, 0, 0, 1);
    
    // Tulpini
    setMaterial(0.4f, 0.5f, 0.2f, 2.0f); // Verde uscat
    
    for(int i=0; i<5; i++) {
        glPushMatrix();
        glRotatef(i * 72, 0, 1, 0);
        glRotatef(10, 1, 0, 0);
        glRotatef(-90, 1, 0, 0);
        drawCylinder(0.01f, 0.005f, 0.4f, 6);
        glPopMatrix();
    }
    
    // Frunze
    setMaterial(0.3f, 0.4f, 0.1f, 2.0f);
    for(int i=0; i<8; i++) {
        glPushMatrix();
        glTranslatef(0, -0.1f - (float)i*0.03f, 0);
        glRotatef(i * 45, 0, 1, 0);
        glScalef(0.1f, 0.05f, 0.01f);
        glutSolidSphere(1.0f, 6, 6);
        glPopMatrix();
    }
    
    // Sfoara
    setMaterial(0.6f, 0.5f, 0.3f, 2.0f);
    glPushMatrix();
    glTranslatef(0, 0.05f, 0);
    glRotatef(-90, 1, 0, 0);
    glutSolidTorus(0.01f, 0.03f, 6, 12);
    glPopMatrix();
    
    glPopMatrix();
}

void drawRoom() {
    // Podea
    glPushMatrix();
    setMaterial(0.3f, 0.25f, 0.2f, 10.0f); // Lemn inchis
    glTranslatef(0, -0.1f, 0);
    glScalef(ROOM_WIDTH, 0.2f, ROOM_DEPTH);
    glutSolidCube(1.0f);
    glPopMatrix();
    
    // Pereti (doar spate si laterale partiale pentru a vedea inauntru)
    setMaterial(0.4f, 0.4f, 0.45f, 5.0f); // Piatra
    
    // Perete spate
    glPushMatrix();
    glTranslatef(0, ROOM_HEIGHT/2, -ROOM_DEPTH/2);
    glScalef(ROOM_WIDTH, ROOM_HEIGHT, 0.5f);
    glutSolidCube(1.0f);
    glPopMatrix();
    
    // Perete stanga
    glPushMatrix();
    glTranslatef(-ROOM_WIDTH/2, ROOM_HEIGHT/2, 0);
    glScalef(0.5f, ROOM_HEIGHT, ROOM_DEPTH);
    glutSolidCube(1.0f);
    glPopMatrix();
    
    // Perete dreapta
    glPushMatrix();
    glTranslatef(ROOM_WIDTH/2, ROOM_HEIGHT/2, 0);
    glScalef(0.5f, ROOM_HEIGHT, ROOM_DEPTH);
    glutSolidCube(1.0f);
    glPopMatrix();
    
    // Grinzi tavan
    drawWoodenBeams();
}

void drawWoodenBeams() {
    setWoodMaterial(0.6f);
    
    // Grinzi transversale
    for(float z = -ROOM_DEPTH/2 + 2.0f; z < ROOM_DEPTH/2; z += 3.0f) {
        glPushMatrix();
        glTranslatef(0, ROOM_HEIGHT - 0.3f, z);
        glScalef(ROOM_WIDTH, 0.4f, 0.4f);
        glutSolidCube(1.0f);
        glPopMatrix();
        
        // Ierburi atarnate de grinzi
        drawHerbBundle(-2.0f, ROOM_HEIGHT - 0.5f, z, 180);
        drawHerbBundle(1.5f, ROOM_HEIGHT - 0.5f, z, 180);
    }
}

void drawAllGlassware() {
    // Pe masa
    drawRoundFlask(-0.5f, DESK_HEIGHT + DESK_TOP_THICKNESS/2 + 0.3f, 0.0f, 1.0f, 0.0f, 1.0f, 0.2f); // Verde neon
    drawAlembic(0.8f, DESK_HEIGHT + DESK_TOP_THICKNESS/2 + 0.3f, 0.2f, 1.2f, 0.0f, 0.5f, 1.0f); // Albastru
    drawRoundFlask(1.2f, DESK_HEIGHT + DESK_TOP_THICKNESS/2 + 0.25f, -0.5f, 0.8f, 1.0f, 0.4f, 0.0f); // Portocaliu
    
    // Pe rafturi sau podea
    drawRoundFlask(-2.5f, 0.3f, 2.0f, 1.5f, 0.8f, 0.0f, 0.8f); // Mov (pe podea)
}

void drawAllCandles() {
    for(int i=0; i<NUM_CANDLES; i++) {
        drawCandle(candlePositions[i].x, candlePositions[i].y, candlePositions[i].z, 0.3f);
    }
}

void drawAllBooks() {
    // Grimoar deschis pe masa
    drawBook(0.0f, DESK_HEIGHT + DESK_TOP_THICKNESS/2 + 0.05f, 0.5f, 15.0f, 0.4f, 0.1f, 0.1f, true);
    
    // Carti stivuite
    drawBook(-1.5f, DESK_HEIGHT + DESK_TOP_THICKNESS/2 + 0.05f, -0.5f, 10.0f, 0.2f, 0.2f, 0.5f, false);
    drawBook(-1.55f, DESK_HEIGHT + DESK_TOP_THICKNESS/2 + 0.15f, -0.5f, 15.0f, 0.3f, 0.1f, 0.1f, false);
    
    // Pergamente
    drawScroll(0.5f, DESK_HEIGHT + DESK_TOP_THICKNESS/2 + 0.02f, 0.6f, 30.0f, true);
    drawScroll(1.5f, DESK_HEIGHT + DESK_TOP_THICKNESS/2 + 0.05f, 0.5f, 45.0f, false);
}

void drawLaboratory() {
    drawRoom();
    drawDesk();
    drawAllGlassware();
    drawAllCandles();
    drawAllBooks();
    
    // Particule praf (daca sunt activate in render)
    // drawDustParticles(); // Apelat separat pentru transparenta corecta
}
