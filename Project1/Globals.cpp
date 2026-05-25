#include "Globals.h"

// CẤU HÌNH & BIẾN TOÀN CỤC 

//  Camera (Orbit)
float cameraRadius = 8.0f;
float cameraAngleX = 0.0f;
float cameraAngleY = 0.5f;
float cameraTargetX = 0.0f, cameraTargetY = 0.0f, cameraTargetZ = 0.0f;

//  Mouse control
int lastMouseX = 0, lastMouseY = 0;
bool mouseLeftDown = false;

//  Time & animation 
bool isFastMode = false;
bool isLightingOn = true;
int currentTexture = 1;

//  Góc quay của kim 
float secondAngle = 0.0f;
float minuteAngle = 0.0f;
float hourAngle = 0.0f;

//  Góc quay bánh răng 
float gearAngle = 0.0f;

//  Texture IDs 
GLuint woodTexture = 0;
GLuint metalTexture = 0;
GLuint dialTexture = 0;
GLuint currentBodyTexture = 0;
