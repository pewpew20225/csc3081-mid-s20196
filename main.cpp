#include <glut.h>
#include <math.h>
#include <SOIL2.h>
#include <stdio.h>



float M_PI = 3.1415926535;

//texture image
GLuint skyTexture;


void loadTexture() {
    skyTexture = SOIL_load_OGL_texture(
        "sky.jpg",
        SOIL_LOAD_AUTO,
        SOIL_CREATE_NEW_ID,
        SOIL_FLAG_MIPMAPS | SOIL_FLAG_INVERT_Y
    );

    if (!skyTexture) {
        printf("Texture loading failed: %s\n", SOIL_last_result());
    }
    else {
        printf("Texture loaded successfully.\n");
    }
}

// Camera and Scene Control Variables
// Camera position variables
GLfloat cameraPositionX = 0.0f;
GLfloat cameraPositionY = 1.0f;
GLfloat cameraPositionZ = 5.0f;

// Camera target (where the camera is looking)
GLfloat cameraLookAtX = 0.0f;
GLfloat cameraLookAtY = 0.0f;
GLfloat cameraLookAtZ = 0.0f;

// Scene rotation and translation
GLfloat sceneRotationY = 0.0f;
GLfloat sceneTranslationX = 0.0f;
GLfloat sceneTranslationY = 0.0f;
GLfloat sceneTranslationZ = 0.0f;

// Car object rotation and position
GLfloat carRotationY = 0.0f;
GLfloat carTranslationX = 0.0f;
GLfloat carTranslationZ = 0.0f;

// Variables to control the car's movement
float carSpeed = 0.05f;
float carSteering = 0.0f; // in degrees

void renderSky() {
    glPushMatrix();

    // Disable depth testing so the sky is always rendered in the background
    glDisable(GL_DEPTH_TEST);

    // Bind the sky texture
    glBindTexture(GL_TEXTURE_2D, skyTexture);

    // Draw a large cube for the sky
    glBegin(GL_QUADS);
    // Front face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-20.0f, 20.0f, -20.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(20.0f, 20.0f, -20.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(20.0f, -20.0f, -20.0f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-20.0f, -20.0f, -20.0f);



    // Top face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-20.0f, 20.0f, -20.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(20.0f, 20.0f, -20.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(20.0f, 20.0f, 20.0f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-20.0f, 20.0f, 20.0f);

    // Right face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(20.0f, 20.0f, -20.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(20.0f, 20.0f, 20.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(20.0f, -20.0f, 20.0f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(20.0f, -20.0f, -20.0f);

    // Left face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-20.0f, 20.0f, -20.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(-20.0f, 20.0f, 20.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(-20.0f, -20.0f, 20.0f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-20.0f, -20.0f, -20.0f);
    glEnd();

    glEnable(GL_DEPTH_TEST);  // Re-enable depth testing
    glPopMatrix();
}
GLuint floorTexture;  // Declare a variable for the floor texture

void loadFloorTexture() {
    floorTexture = SOIL_load_OGL_texture(
        "floor.jpg",
        SOIL_LOAD_AUTO,
        SOIL_CREATE_NEW_ID,
        SOIL_FLAG_MIPMAPS | SOIL_FLAG_INVERT_Y
    );

    if (!floorTexture) {
        printf("Floor texture loading failed: %s\n", SOIL_last_result());
    }
    else {
        printf("Floor texture loaded successfully.\n");
    }
}

void renderFloor() {
    glPushMatrix();

    // Move the floor up to give it a raised position in the scene
    glTranslatef(0.0f, -1.0f, 0.0f); // Raising the floor by -5.0f (adjust as needed)

    // Bind the floor texture (if applicable)
    glBindTexture(GL_TEXTURE_2D, floorTexture);

    // Render the floor as a large textured quad
    glBegin(GL_QUADS);

    // Define the vertices and texture coordinates for the floor quad
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-20.0f, 0.0f, -20.0f);  // Bottom-left corner
    glTexCoord2f(1.0f, 0.0f); glVertex3f(20.0f, 0.0f, -20.0f);   // Bottom-right corner
    glTexCoord2f(1.0f, 1.0f); glVertex3f(20.0f, 0.0f, 20.0f);    // Top-right corner
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-20.0f, 0.0f, 20.0f);   // Top-left corner

    glEnd();

    glPopMatrix();
}




// --- Car Component Rendering Functions ---

void renderCarRim() {
    // Set material properties
    glColor3f(0.8f, 0.8f, 0.8f);
    GLfloat rimSpecular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glMaterialfv(GL_FRONT, GL_SPECULAR, rimSpecular);
    glMaterialf(GL_FRONT, GL_SHININESS, 80.0f);

    // Define the shape of the rim as a series of connected quads
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= 360; i += 10) {
        float angle = i * 3.14159 / 180.0;
        float x = cos(angle);
        float y = sin(angle);

        // Define inner and outer vertices of the rim
        glVertex3f(x * 0.2f, y * 0.2f, 0.0f);
        glVertex3f(x * 0.45f, y * 0.45f, 0.0f);
    }
    glEnd();

    // Now add spokes using a loop and simple shapes (cubes or quads)
    glBegin(GL_QUADS);
    glColor3f(0.5f, 0.5f, 0.5f);
    glMaterialf(GL_FRONT, GL_SHININESS, 20.0f);

    for (int i = 0; i < 5; ++i) {
        float start_angle = i * 72.0f * 3.14159 / 180.0;
        float end_angle = (i * 72.0f + 10.0f) * 3.14159 / 180.0;

        // Vertices for a single spoke
        glVertex3f(0.2f * cos(start_angle), 0.2f * sin(start_angle), 0.0f);
        glVertex3f(0.45f * cos(start_angle), 0.45f * sin(start_angle), 0.0f);
        glVertex3f(0.45f * cos(end_angle), 0.45f * sin(end_angle), 0.0f);
        glVertex3f(0.2f * cos(end_angle), 0.2f * sin(end_angle), 0.0f);
    }
    glEnd();
}

void renderCarWheel() {
    glPushMatrix();

    // The tire (a black torus)
    glColor3f(0.1f, 0.1f, 0.1f);
    GLfloat tireSpecular[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT, GL_SPECULAR, tireSpecular);
    glMaterialf(GL_FRONT, GL_SHININESS, 0.0f);
    glutSolidTorus(0.2f, 0.5f, 20, 20);

    // The rim (a cylinder with spokes)
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -0.1f); // Adjust position to be in the center of the tire
    renderCarRim();
    glPopMatrix();

    glPopMatrix();

}


// Renders the entire car assembly
void renderCar() {
    glPushMatrix();

    // Apply object translation and rotation
    glTranslatef(carTranslationX, 0.0f, carTranslationZ);
    glRotatef(carRotationY, 0.0f, 1.0f, 0.0f);
    glScalef(1.2f, 1.0f, 1.2f); // scale slightly bigger

    // --- Material for Car Body (Shiny) ---
    GLfloat carAmbient[] = { 0.8f, 0.2f, 0.2f, 1.0f }; // Red color
    GLfloat carDiffuse[] = { 0.8f, 0.2f, 0.2f, 1.0f }; // Red color
    GLfloat carSpecular[] = { 1.0f, 1.0f, 1.0f, 1.0f }; // Strong white highlight
    GLfloat carShininess = 100.0f; // High shininess for a glossy finish

    glMaterialfv(GL_FRONT, GL_AMBIENT, carAmbient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, carDiffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, carSpecular);
    glMaterialf(GL_FRONT, GL_SHININESS, carShininess);

    // Use glColor3f as well for a quick color setting, but material properties are key
    glColor3f(0.8f, 0.2f, 0.2f); // Red body color

    // Main car chassis
    glPushMatrix();
    glScalef(2.0f, 0.8f, 4.0f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // Car cabin
    glPushMatrix();
    glTranslatef(0.0f, 0.6f, 0.0f);
    glScalef(1.5f, 0.8f, 2.0f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // --- Material for Wheels (Matte) ---
    GLfloat wheelAmbient[] = { 0.1f, 0.1f, 0.1f, 1.0f };
    GLfloat wheelDiffuse[] = { 0.1f, 0.1f, 0.1f, 1.0f };
    GLfloat wheelSpecular[] = { 0.0f, 0.0f, 0.0f, 1.0f }; // No specular reflection
    GLfloat wheelShininess = 0.0f; // Not shiny

    glMaterialfv(GL_FRONT, GL_AMBIENT, wheelAmbient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, wheelDiffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, wheelSpecular);
    glMaterialf(GL_FRONT, GL_SHININESS, wheelShininess);

    glColor3f(0.1f, 0.1f, 0.1f); // Black color

    // Place and render the wheels
    // (Existing code for all four wheels)
    glPushMatrix();
    glTranslatef(-1.0f, -0.4f, 1.5f);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    renderCarWheel();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(1.0f, -0.4f, 1.5f);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    renderCarWheel();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-1.0f, -0.4f, -1.5f);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    renderCarWheel();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(1.0f, -0.4f, -1.5f);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    renderCarWheel();
    glPopMatrix();

    glPopMatrix();
}

// --- Parametric sphere using latitude/longitude (mathematical equations) ---
static void drawParametricSphere(float r, int stacks, int slices) {
    for (int i = 0; i < stacks; ++i) {
        float v0 = (float)i / stacks;
        float v1 = (float)(i + 1) / stacks;
        float phi0 = (v0 - 0.5f) * (float)M_PI;      // [-?/2, ?/2]
        float phi1 = (v1 - 0.5f) * (float)M_PI;

        glBegin(GL_TRIANGLE_STRIP);
        for (int j = 0; j <= slices; ++j) {
            float u = (float)j / slices;
            float theta = u * 2.0f * (float)M_PI;    // [0, 2?]

            // first ring
            float x1 = cosf(phi1) * cosf(theta);
            float y1 = sinf(phi1);
            float z1 = cosf(phi1) * sinf(theta);
            glNormal3f(x1, y1, z1);
            glVertex3f(r * x1, r * y1, r * z1);

            // second ring
            float x0 = cosf(phi0) * cosf(theta);
            float y0 = sinf(phi0);
            float z0 = cosf(phi0) * sinf(theta);
            glNormal3f(x0, y0, z0);
            glVertex3f(r * x0, r * y0, r * z0);
        }
        glEnd();
    }
}

// --- Small helper to draw a scaled cube ---
static void drawBox(float sx, float sy, float sz) {
    glPushMatrix();
    glScalef(sx, sy, sz);
    glutSolidCube(1.0f);
    glPopMatrix();
}

//  street lamp 
// Params: poleHeight in world units, lightOn (0/1)
void DrawStreetLampAtOrigin(float poleHeight, int lightOn) {
    // Materials
    GLfloat metal_diff[] = { 0.35f, 0.35f, 0.38f, 1.0f };
    GLfloat metal_spec[] = { 0.6f, 0.6f, 0.6f, 1.0f };
    GLfloat no_emis[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    GLfloat bulb_diff[] = { 0.9f, 0.9f, 0.75f, 1.0f };
    GLfloat bulb_emis[] = { 0.8f, 0.8f, 0.6f, 1.0f }; // warm glow



    // Base
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, metal_diff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, metal_spec);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 64.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, no_emis);
    drawBox(0.4f, 0.2f, 0.6f);            // base cube centered at y=0

    // Pole (centered on y); move up by half of pole height + base half
    glPushMatrix();
    glTranslatef(0.0f, 0.2f / 2.0f + poleHeight / 2.0f, 0.0f);
    drawBox(0.12f, poleHeight, 0.12f);    // thin rectangular prism
    glPopMatrix();

    // Arm (L-shape): translate near the top of the pole
    float armY = 0.2f + poleHeight - 0.15f;
    glPushMatrix();
    glTranslatef(0.0f, armY, 0.0f);

    // Horizontal arm
    glPushMatrix();
    glTranslatef(0.35f / 2.0f, 0.05f, 0.0f);
    drawBox(0.35f, 0.06f, 0.06f);
    glPopMatrix();

    // Small vertical drop to lamp head
    glPushMatrix();
    glTranslatef(0.35f, -0.08f, 0.0f);
    drawBox(0.06f, 0.16f, 0.06f);
    glPopMatrix();

    // Lamp head (hood)
    glPushMatrix();
    glTranslatef(0.35f, -0.22f, 0.0f);
    drawBox(0.28f, 0.06f, 0.28f); // a thin rectangular “cap”
    glPopMatrix();


    // Bulb (PARAMETRIC SPHERE) under the hood
    glPushMatrix();
    glTranslatef(0.35f, -0.32f, 0.0f);

    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, bulb_diff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, no_emis);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 8.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, lightOn ? bulb_emis : no_emis);

    drawParametricSphere(0.08f, 18, 24); // radius, stacks, slices
    glPopMatrix();

    glPopMatrix();

    // Optional: attach a real light source for scene illumination when on
    if (lightOn) {
        GLfloat Lpos[] = { 0.35f, armY - 0.32f, 0.0f, 1.0f };
        GLfloat Ldiff[] = { 0.9f, 0.85f, 0.7f, 1.0f };
        GLfloat Lspec[] = { 0.6f, 0.55f, 0.45f, 1.0f };
        GLfloat Lambi[] = { 0.05f, 0.05f, 0.05f, 1.0f };

        glEnable(GL_LIGHT1);
        glLightfv(GL_LIGHT1, GL_POSITION, Lpos);
        glLightfv(GL_LIGHT1, GL_DIFFUSE, Ldiff);
        glLightfv(GL_LIGHT1, GL_SPECULAR, Lspec);
        glLightfv(GL_LIGHT1, GL_AMBIENT, Lambi);
        glLightf(GL_LIGHT1, GL_CONSTANT_ATTENUATION, 0.9f);
        glLightf(GL_LIGHT1, GL_LINEAR_ATTENUATION, 0.12f);
        glLightf(GL_LIGHT1, GL_QUADRATIC_ATTENUATION, 0.02f);
    }
    else {
        glDisable(GL_LIGHT1);
    }
}

// Convenience wrapper: place lamp at (x,z)
void DrawStreetLamp(float x, float z, float poleHeight, int lightOn) {
    glPushMatrix();
    glTranslatef(x, -1.0f, z); 
    DrawStreetLampAtOrigin(poleHeight, lightOn);
    glPopMatrix();
}


// Initialization 
void init(void) {


    glClearColor(0.1f, 0.1f, 0.1f, 1.0f); // Dark background
    glClearDepth(1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_NORMALIZE);  // helps with scaled cubes
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_TEXTURE_2D);  // Enable texturing globally
    glEnable(GL_COLOR_MATERIAL);
    glShadeModel(GL_SMOOTH);

    // Set up a simple light source
    GLfloat lightPos[] = { 10.0f, 10.0f, 10.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);

    GLfloat lightAmbient[] = { 0.2f, 0.2f, 0.2f, 1.0f };
    glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmbient);

    GLfloat lightDiffuse[] = { 0.8f, 0.8f, 0.8f, 1.0f };
    glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiffuse);

    GLfloat lightSpecular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_SPECULAR, lightSpecular);



    // Load and configure textures
    loadTexture();  // Load the sky texture
    loadFloorTexture();  // Load the floor texture

    // Set texture parameters for sky
    glBindTexture(GL_TEXTURE_2D, skyTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    // Set texture parameters for the floor
    glBindTexture(GL_TEXTURE_2D, floorTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
}



// Display callback function
void display(void) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Set the camera position and look at target
    gluLookAt(cameraPositionX, cameraPositionY, cameraPositionZ,
        cameraLookAtX, cameraLookAtY, cameraLookAtZ,
        0.0f, 1.0f, 0.0f);

    // Apply scene-level transformations
    glTranslatef(sceneTranslationX, sceneTranslationY, sceneTranslationZ);
    glRotatef(sceneRotationY, 0.0f, 1.0f, 0.0f);

    // The order of these calls is important for scene composition
    renderSky();
    renderFloor();
 
    renderCar();
    // Place lamps along the road (spaced apart)
DrawStreetLamp(-5.0f, -15.0f,3.0f, 0);   // left side, back
DrawStreetLamp( 5.0f, -5.0f, 3.5f, 0);    // right side
DrawStreetLamp(-5.0f,  5.0f, 3.5f, 0);    // left side
DrawStreetLamp( 5.0f, 15.0f, 3.5f, 0);    // right side, front
//DrawStreetLamp(-5.0f, -15.0f, 3.5f, 0);    // left side, far front



    glutSwapBuffers();
}

// Reshape callback function
void reshape(GLsizei width, GLsizei height) {
    if (height == 0) height = 1;
    GLfloat aspectRatio = (GLfloat)width / (GLfloat)height;

    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, aspectRatio, 1.0f, 100.0f);
    glMatrixMode(GL_MODELVIEW);
}

// --- Keyboard Interaction ---
// Handles keyboard input for camera and car control
void keyboard(unsigned char key, int x, int y) {
    float cameraMoveSpeed = 0.5f;
    float carSpeed = 0.2f;
    float rotationSpeed = 5.0f;

    switch (key) {
        // Camera Movement
    case 'w': // Move camera forward
        cameraPositionZ -= cameraMoveSpeed;
        break;
    case 's': // Move camera backward
        cameraPositionZ += cameraMoveSpeed;
        break;
    case 'a': // Move camera left
        cameraPositionX -= cameraMoveSpeed;
        break;
    case 'd': // Move camera right
        cameraPositionX += cameraMoveSpeed;
        break;
    case 'r': // Move camera up
        cameraPositionY += cameraMoveSpeed;
        break;
    case 'f': // Move camera down
        cameraPositionY -= cameraMoveSpeed;
        break;

        // Car Control
    case '4': // Turn left
        carRotationY += rotationSpeed;
        break;
    case '6': // Turn right
        carRotationY -= rotationSpeed;
        break;
    case '5':  // Reverse
        carTranslationX += carSpeed * sin(carRotationY * M_PI / 180.0f);
        carTranslationZ += carSpeed * cos(carRotationY * M_PI / 180.0f);
        break;
    case '8':// Drive forward
        carTranslationX -= carSpeed * sin(carRotationY * M_PI / 180.0f);
        carTranslationZ -= carSpeed * cos(carRotationY * M_PI / 180.0f);
        break;

    default:
        break;
    }
    glutPostRedisplay();
}

// Main function
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("3D Car");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}
