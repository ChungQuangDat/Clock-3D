#include "Texture.h"
#include "Globals.h"
#include <cmath>

//HÀM TẠO TEXTURE 
GLuint createProceduralTexture(int type) {
    GLuint texID;
    int width = 512, height = 512;
    unsigned char* data = new unsigned char[width * height * 3];

    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            int index = (j * width + i) * 3;

            if (type == 1) {  // GỖ VÂN XOÁY
                float x = i / 30.0f;
                float y = j / 30.0f;

                float swirl = sin(x * 2.0f) * cos(y * 2.0f);
                swirl += sin((x * x + y * y) * 1.5f) * 0.3f;
                swirl = (swirl + 1.0f) / 2.0f;

                int r = 90 + (int)(80 * swirl);
                int g = 50 + (int)(45 * swirl);
                int b = 30 + (int)(25 * swirl);

                data[index] = (unsigned char)r;
                data[index + 1] = (unsigned char)g;
                data[index + 2] = (unsigned char)b;
            }
            else if (type == 2) { // Kim loại bạc
                int metal = (i + j) % 64;
                data[index] = 180 + metal;
                data[index + 1] = 190 + metal;
                data[index + 2] = 220 + metal;
            }
            else { // Mặt số cổ điển
                float dx = (i - width / 2) / (width / 2.0f);
                float dy = (j - height / 2) / (height / 2.0f);
                float r = sqrt(dx * dx + dy * dy);
                int spiral = (int)((atan2(dy, dx) * 8 + r * 30) * 20);
                data[index] = 210 + (spiral % 30);
                data[index + 1] = 180 + (spiral % 20);
                data[index + 2] = 140 + (spiral % 15);
            }
        }
    }

    glGenTextures(1, &texID);
    glBindTexture(GL_TEXTURE_2D, texID);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    delete[] data;
    return texID;
}

void initTextures() {
    woodTexture = createProceduralTexture(1);
    metalTexture = createProceduralTexture(2);
    dialTexture = createProceduralTexture(3);
    currentBodyTexture = woodTexture;
}
