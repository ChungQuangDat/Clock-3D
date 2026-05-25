#ifndef CLOCK_H
#define CLOCK_H

//HÀM CẬP NHẬT & VẼ ĐỒNG HỒ 
void updateTimeAngles();
void drawSolidCylinder(float radius, float height, int slices);
void drawHand(float length, float width, float thickness, float angleDeg, float r, float g, float b);
void drawBeautifulGear(float radius, float angle, float r, float g, float b, int teeth);
void drawClockFace();
void drawClock();


#endif // CLOCK_H
