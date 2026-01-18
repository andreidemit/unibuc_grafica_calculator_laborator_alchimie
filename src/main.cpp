/*
 * main.cpp - Punct de intrare pentru Laboratorul Alchimistului Medieval
 * 
 * O scena 3D complexa reprezentand un laborator de alchimist medieval
 * cu obiecte de sticla, lumanari, carti, ierburi si efecte atmosferice.
 * 
 * Controale:
 *   - Sageti stanga/dreapta: rotatie orizontala camera
 *   - Sageti sus/jos: rotatie verticala camera
 *   - +/-: modifica distanta camera
 *   - W/S: muta punctul de referinta pe Y
 *   - A/D: muta punctul de referinta pe X
 *   - SPACE: toggle animatii
 *   - F: toggle ceata volumetrica
 *   - ESC: iesire
 */

#include <iostream>
#include "config.h"
#include "globals.h"
#include "render.h"
#include "input.h"
#include "obiect.h"

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH | GLUT_STENCIL);
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutInitWindowPosition(50, 50);
    glutCreateWindow("Medieval Alchemist's Laboratory - OpenGL");
    
    initRandomSeed();
    init();
    initDustParticles();
    initFlaskBubbles();
    initCandleFlicker();
    
    glutReshapeFunc(reshape);
    glutDisplayFunc(display);
    glutIdleFunc(idle);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(processSpecialKeys);
    
    std::cout << "=========================================" << std::endl;
    std::cout << "  MEDIEVAL ALCHEMIST'S LABORATORY" << std::endl;
    std::cout << "  OpenGL 3D Scene" << std::endl;
    std::cout << "=========================================" << std::endl;
    std::cout << std::endl;
    std::cout << "Scene elements:" << std::endl;
    std::cout << "  - Heavy wooden desk with drawers" << std::endl;
    std::cout << "  - Glass retorts, alembics & flasks" << std::endl;
    std::cout << "  - Glowing fluorescent liquids" << std::endl;
    std::cout << "  - Flickering candles with shadows" << std::endl;
    std::cout << "  - Ancient grimoires & scrolls" << std::endl;
    std::cout << "  - Dried herbs on wooden beams" << std::endl;
    std::cout << "  - Ingredient jars" << std::endl;
    std::cout << "  - Dusty atmosphere" << std::endl;
    std::cout << std::endl;
    std::cout << "CONTROLS:" << std::endl;
    std::cout << "  Arrow Keys : Rotate camera" << std::endl;
    std::cout << "  +/- Keys   : Zoom in/out" << std::endl;
    std::cout << "  W/S        : Move view up/down" << std::endl;
    std::cout << "  A/D        : Move view left/right" << std::endl;
    std::cout << "  SPACE      : Toggle animations" << std::endl;
    std::cout << "  F          : Toggle volumetric fog" << std::endl;
    std::cout << "  L          : Toggle lighting mode" << std::endl;
    std::cout << "  ESC        : Exit" << std::endl;
    std::cout << "=========================================" << std::endl;
    
    glutMainLoop();
    return 0;
}
