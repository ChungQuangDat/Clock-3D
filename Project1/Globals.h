#ifndef GLOBALS_H
#define GLOBALS_H

#include <GL/glut.h>

// CẤU HÌNH & BIẾN TOÀN CỤC 

// Camera (Orbit) 
extern float cameraRadius;
extern float cameraAngleX;
extern float cameraAngleY;
extern float cameraTargetX, cameraTargetY, cameraTargetZ;

//  Mouse control
extern int lastMouseX, lastMouseY;
extern bool mouseLeftDown;

//  Time & animation 
extern bool isFastMode;
extern bool isLightingOn;
extern int currentTexture;

//  Góc quay của kim 
extern float secondAngle;
extern float minuteAngle;
extern float hourAngle;

//  Góc quay bánh răng 
extern float gearAngle;

//  Texture IDs 
extern GLuint woodTexture;
extern GLuint metalTexture;
extern GLuint dialTexture;
extern GLuint currentBodyTexture;



#endif // GLOBALS_H
