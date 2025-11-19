#include <GL/glut.h>
#include <cmath>
#include <vector>
#include <string>
#include <cstdio>
#include <cstdlib>
#include <ctime>

const int WIDTH = 1400;
const int HEIGHT = 900;

struct Planet {
    std::string name;
    float orbitRadius;
    float size;
    float speed;
    float angle;
    float r, g, b;
    std::string info;
};

struct Asteroid {
    float angle;
    float radius;
    float speed;
    float size;
};

std::vector<Planet> planets;
std::vector<Asteroid> asteroids;

bool isPaused = false;
bool showLabels = true;
bool showOrbits = true;
float orbitSpeed = 1.0f;
int selectedPlanet = -1;
float zoomLevel = 1.0f;
float targetZoom = 1.0f;
float cameraX = 0.0f;
float cameraY = 0.0f;
float targetCameraX = 0.0f;
float targetCameraY = 0.0f;

// Mouse tracking
int mouseX = 0, mouseY = 0;
bool showInfo = false;
int hoveredPlanet = -1;

void initPlanets() {
    planets.clear();

    // Sun (at center, not moving)
    Planet sun = {"Sun", 0, 30, 0, 0, 1.0f, 0.9f, 0.2f,
                  "The Sun\nMass: 1.989 × 10^30 kg\nRadius: 696,340 km\nAge: 4.6 billion years"};
    planets.push_back(sun);

    // Mercury
    Planet mercury = {"Mercury", 80, 6, 4.15f, 0, 0.7f, 0.7f, 0.7f,
                      "Mercury\nRadius: 2,439 km\nOrbit: 88 days\nTemp: -173°C to 427°C\nClosest to Sun"};
    planets.push_back(mercury);

    // Venus
    Planet venus = {"Venus", 120, 10, 1.62f, 45, 0.9f, 0.7f, 0.4f,
                    "Venus\nRadius: 6,052 km\nOrbit: 225 days\nTemp: 462°C average\nHottest planet"};
    planets.push_back(venus);

    // Earth
    Planet earth = {"Earth", 160, 11, 1.0f, 90, 0.2f, 0.5f, 0.9f,
                    "Earth\nRadius: 6,371 km\nOrbit: 365 days\nTemp: -88°C to 58°C\nOur home planet"};
    planets.push_back(earth);

    // Mars
    Planet mars = {"Mars", 200, 8, 0.53f, 135, 0.9f, 0.4f, 0.2f,
                   "Mars\nRadius: 3,390 km\nOrbit: 687 days\nTemp: -87°C to -5°C\nThe Red Planet"};
    planets.push_back(mars);

    // Jupiter
    Planet jupiter = {"Jupiter", 280, 25, 0.08f, 180, 0.9f, 0.7f, 0.5f,
                      "Jupiter\nRadius: 69,911 km\nOrbit: 12 years\nTemp: -108°C\nLargest planet"};
    planets.push_back(jupiter);

    // Saturn
    Planet saturn = {"Saturn", 360, 22, 0.03f, 225, 0.9f, 0.8f, 0.6f,
                     "Saturn\nRadius: 58,232 km\nOrbit: 29 years\nTemp: -139°C\nFamous for rings"};
    planets.push_back(saturn);

    // Uranus
    Planet uranus = {"Uranus", 420, 16, 0.01f, 270, 0.5f, 0.8f, 0.9f,
                     "Uranus\nRadius: 25,362 km\nOrbit: 84 years\nTemp: -197°C\nRotates sideways"};
    planets.push_back(uranus);

    // Neptune
    Planet neptune = {"Neptune", 470, 15, 0.006f, 315, 0.3f, 0.4f, 0.9f,
                      "Neptune\nRadius: 24,622 km\nOrbit: 165 years\nTemp: -201°C\nWindiest planet"};
    planets.push_back(neptune);

    // Create asteroid belt between Mars and Jupiter
    asteroids.clear();
    for (int i = 0; i < 300; i++) {
        Asteroid ast;
        ast.angle = (rand() % 360) * M_PI / 180.0f;
        ast.radius = 220 + (rand() % 50);
        ast.speed = 0.3f + (rand() % 100) / 1000.0f;
        ast.size = 1.0f + (rand() % 20) / 10.0f;
        asteroids.push_back(ast);
    }
}

void drawText(float x, float y, const std::string& text, void* font = GLUT_BITMAP_HELVETICA_12) {
    glRasterPos2f(x, y);
    for (char c : text) {
        if (c == '\n') {
            y += 15;
            glRasterPos2f(x, y);
        } else {
            glutBitmapCharacter(font, c);
        }
    }
}

void drawCircle(float x, float y, float radius, bool filled = true) {
    int segments = 50;
    if (filled) {
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y);
    } else {
        glBegin(GL_LINE_LOOP);
    }

    for (int i = 0; i <= segments; i++) {
        float angle = 2.0f * M_PI * i / segments;
        glVertex2f(x + cos(angle) * radius, y + sin(angle) * radius);
    }
    glEnd();
}

void drawPlanet(const Planet& planet, float x, float y) {
    // Draw planet
    glColor3f(planet.r, planet.g, planet.b);
    drawCircle(x, y, planet.size * zoomLevel);

    // Draw glow effect
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    for (int i = 1; i <= 3; i++) {
        glColor4f(planet.r, planet.g, planet.b, 0.1f / i);
        drawCircle(x, y, planet.size * zoomLevel * (1.0f + i * 0.2f));
    }
    glDisable(GL_BLEND);

    // Saturn's rings
    if (planet.name == "Saturn") {
        glColor3f(0.8f, 0.7f, 0.5f);
        glLineWidth(3.0f);
        drawCircle(x, y, planet.size * zoomLevel * 1.5f, false);
        drawCircle(x, y, planet.size * zoomLevel * 1.7f, false);
        glLineWidth(1.0f);
    }
}

void updateCamera() {
    // Smooth camera interpolation
    cameraX += (targetCameraX - cameraX) * 0.1f;
    cameraY += (targetCameraY - cameraY) * 0.1f;
    zoomLevel += (targetZoom - zoomLevel) * 0.1f;
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    glPushMatrix();

    // Apply camera transformations
    glTranslatef(WIDTH / 2.0f + cameraX, HEIGHT / 2.0f + cameraY, 0);
    glScalef(zoomLevel, zoomLevel, 1.0f);

    // Draw orbits
    if (showOrbits) {
        glColor3f(0.3f, 0.3f, 0.4f);
        glLineWidth(1.0f);
        for (size_t i = 1; i < planets.size(); i++) {
            drawCircle(0, 0, planets[i].orbitRadius, false);
        }
    }

    // Draw asteroid belt
    glColor3f(0.5f, 0.5f, 0.5f);
    for (const auto& ast : asteroids) {
        float x = cos(ast.angle) * ast.radius;
        float y = sin(ast.angle) * ast.radius;
        drawCircle(x, y, ast.size, true);
    }

    // Draw planets
    for (size_t i = 0; i < planets.size(); i++) {
        const auto& planet = planets[i];
        float x = cos(planet.angle) * planet.orbitRadius;
        float y = sin(planet.angle) * planet.orbitRadius;

        // Highlight selected or hovered planet
        if ((int)i == selectedPlanet || (int)i == hoveredPlanet) {
            glColor3f(1.0f, 1.0f, 0.0f);
            glLineWidth(3.0f);
            drawCircle(x, y, planet.size * zoomLevel + 5, false);
            glLineWidth(1.0f);
        }

        drawPlanet(planet, x, y);

        // Draw labels
        if (showLabels) {
            glColor3f(1.0f, 1.0f, 1.0f);
            drawText(x + planet.size * zoomLevel + 5, y, planet.name);
        }
    }

    glPopMatrix();

    // Draw UI elements (not affected by camera)
    glColor3f(1.0f, 1.0f, 1.0f);
    drawText(10, 20, "Controls:", GLUT_BITMAP_HELVETICA_18);
    drawText(10, 40, "Click planet: Zoom in");
    drawText(10, 55, "SPACE: Play/Pause");
    drawText(10, 70, "L: Toggle Labels");
    drawText(10, 85, "O: Toggle Orbits");
    drawText(10, 100, "+/-: Speed");
    drawText(10, 115, "R: Reset View");
    drawText(10, 130, "ESC: Exit");

    char speedText[50];
    sprintf(speedText, "Speed: %.1fx %s", orbitSpeed, isPaused ? "(PAUSED)" : "");
    drawText(10, 160, speedText);

    if (selectedPlanet >= 0) {
        sprintf(speedText, "Viewing: %s", planets[selectedPlanet].name.c_str());
        drawText(10, 180, speedText);
    }

    // Show planet info on hover
    if (hoveredPlanet >= 0 && showInfo) {
        glColor4f(0.0f, 0.0f, 0.0f, 0.8f);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glBegin(GL_QUADS);
        glVertex2f(mouseX + 10, mouseY - 10);
        glVertex2f(mouseX + 250, mouseY - 10);
        glVertex2f(mouseX + 250, mouseY + 80);
        glVertex2f(mouseX + 10, mouseY + 80);
        glEnd();
        glDisable(GL_BLEND);

        glColor3f(1.0f, 1.0f, 0.0f);
        drawText(mouseX + 15, mouseY + 5, planets[hoveredPlanet].info);
    }

    glutSwapBuffers();
}

void update(int value) {
    if (!isPaused) {
        // Update planet positions
        for (size_t i = 1; i < planets.size(); i++) {
            planets[i].angle += planets[i].speed * orbitSpeed * 0.01f;
            if (planets[i].angle > 2 * M_PI) {
                planets[i].angle -= 2 * M_PI;
            }
        }

        // Update asteroids
        for (auto& ast : asteroids) {
            ast.angle += ast.speed * orbitSpeed * 0.01f;
            if (ast.angle > 2 * M_PI) {
                ast.angle -= 2 * M_PI;
            }
        }
    }

    updateCamera();
    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, WIDTH, HEIGHT, 0);
    glMatrixMode(GL_MODELVIEW);
}

int getPlanetAtPosition(int x, int y) {
    // Convert screen coordinates to world coordinates
    float worldX = (x - WIDTH / 2.0f - cameraX) / zoomLevel;
    float worldY = (y - HEIGHT / 2.0f - cameraY) / zoomLevel;

    for (size_t i = 0; i < planets.size(); i++) {
        float px = cos(planets[i].angle) * planets[i].orbitRadius;
        float py = sin(planets[i].angle) * planets[i].orbitRadius;
        float dist = sqrt((worldX - px) * (worldX - px) + (worldY - py) * (worldY - py));

        if (dist < planets[i].size) {
            return i;
        }
    }
    return -1;
}

void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        int planet = getPlanetAtPosition(x, y);
        if (planet >= 0) {
            selectedPlanet = planet;

            // Zoom to planet
            if (planet == 0) {
                targetZoom = 1.0f;
                targetCameraX = 0;
                targetCameraY = 0;
            } else {
                targetZoom = 2.0f;
                targetCameraX = -cos(planets[planet].angle) * planets[planet].orbitRadius * targetZoom;
                targetCameraY = -sin(planets[planet].angle) * planets[planet].orbitRadius * targetZoom;
            }
        }
    }
}

void motion(int x, int y) {
    mouseX = x;
    mouseY = y;
    hoveredPlanet = getPlanetAtPosition(x, y);
    showInfo = (hoveredPlanet >= 0);
}

void keyboard(unsigned char key, int x, int y) {
    switch(key) {
        case ' ':
            isPaused = !isPaused;
            break;
        case 'l':
        case 'L':
            showLabels = !showLabels;
            break;
        case 'o':
        case 'O':
            showOrbits = !showOrbits;
            break;
        case '+':
        case '=':
            orbitSpeed += 0.5f;
            if (orbitSpeed > 10.0f) orbitSpeed = 10.0f;
            break;
        case '-':
        case '_':
            orbitSpeed -= 0.5f;
            if (orbitSpeed < 0.1f) orbitSpeed = 0.1f;
            break;
        case 'r':
        case 'R':
            selectedPlanet = -1;
            targetZoom = 1.0f;
            targetCameraX = 0;
            targetCameraY = 0;
            orbitSpeed = 1.0f;
            break;
        case 27: // ESC
            exit(0);
            break;
    }
}

int main(int argc, char** argv) {
    srand(time(0));

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WIDTH, HEIGHT);
    glutCreateWindow("Interactive 2D Solar System");

    glClearColor(0.05f, 0.05f, 0.1f, 1.0f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    initPlanets();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMouseFunc(mouse);
    glutPassiveMotionFunc(motion);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(0, update, 0);

    printf("=== Interactive 2D Solar System ===\n");
    printf("Click on planets to zoom in and view details\n");
    printf("Hover over planets to see information\n");
    printf("Have fun exploring!\n\n");

    glutMainLoop();
    return 0;
}
