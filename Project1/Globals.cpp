#include "Globals.h"

// ==========================
// TIME SYSTEM
// ==========================

float deltaTime = 0.0f;
float lastFrame = 0.0f;

// ==========================
// CAMERA SYSTEM
// ==========================

float cameraAngleX = 20.0f;
float cameraAngleY = 35.0f;
float cameraDistance = 18.0f;

// ==========================
// MOUSE SYSTEM
// ==========================

int lastMouseX = 0;
int lastMouseY = 0;

bool mouseLeftDown = false;

// ==========================
// SIMULATION
// ==========================

bool fastMode = false;
bool lightingEnabled = true;
bool autoCameraEnabled = true;
int currentTexture = 1;