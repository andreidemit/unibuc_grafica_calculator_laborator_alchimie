/*
 * obiect.h - Header pentru obiectele laboratorului alchimistului
 */

#ifndef OBIECT_H
#define OBIECT_H

#include "config.h"

// Initializari
void initDustParticles();
void initFlaskBubbles();
void initCandleFlicker();

// Update animatii
void updateDustParticles(float dt);
void updateCandleFlicker(float dt);
void updateBubbles(float dt);

// Desenare camera (incapere)
void drawRoom();
void drawFloor();
void drawWalls();
void drawCeiling();
void drawWoodenBeams();

// Desenare mobilier
void drawDesk();
void drawDeskLeg(float x, float z);
void drawDeskDrawer(float x, float y, float z);
void drawShelf(float x, float y, float z, float w, float h, float d);
void drawBookshelf();

// Desenare obiecte de sticla
void drawFlask(float x, float y, float z, float scale, float r, float g, float b, float glowIntensity);
void drawRoundFlask(float x, float y, float z, float scale, float r, float g, float b);
void drawAlembic(float x, float y, float z, float scale, float r, float g, float b);
void drawRetort(float x, float y, float z, float scale, float r, float g, float b);
void drawTestTube(float x, float y, float z, float scale, float r, float g, float b);
void drawAllGlassware();

// Desenare lumanari
void drawCandle(float x, float y, float z, float height);
void drawCandleHolder(float x, float y, float z);
void drawFlame(float x, float y, float z, float flicker);
void drawAllCandles();

// Desenare carti si pergamente
void drawBook(float x, float y, float z, float rotY, float r, float g, float b, bool open);
void drawOpenGrimoire(float x, float y, float z, float rotY);
void drawScroll(float x, float y, float z, float rotY, bool unrolled);
void drawAllBooks();

// Desenare ingrediente
void drawJar(float x, float y, float z, float scale, float contentR, float contentG, float contentB);
void drawHerbBundle(float x, float y, float z, float rotZ);
void drawHangingHerbs();
void drawAllJars();

// Efecte atmosferice
void drawDustParticles();
void drawCandleGlow(float x, float y, float z, float intensity);
void drawVolumetricLight(float x, float y, float z, float intensity);

// Deseneaza tot laboratorul
void drawLaboratory();

// Desenare primitiva geometrica - sfera, cilindru, con
void drawSphere(float radius, int slices, int stacks);
void drawCylinder(float baseRadius, float topRadius, float height, int slices);
void drawCone(float baseRadius, float height, int slices);
void drawTorus(float innerRadius, float outerRadius, int sides, int rings);

// Setare materiale
void setMaterial(float r, float g, float b, float shininess, float emission = 0.0f);
void setGlassMaterial(float r, float g, float b, float alpha);
void setWoodMaterial(float darkness = 0.5f);
void setMetalMaterial(float r, float g, float b);

#endif // OBIECT_H
