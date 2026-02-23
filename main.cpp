#include <GL/osmesa.h>
#include <GL/gl.h>
#include <cmath>
#include <iostream>
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stbi_image_write.h" // Replit-এ সাধারণত এই নামে থাকে

int main() {
    int w = 400, h = 400;
    unsigned char* buffer = new unsigned char[w * h * 4];
    OSMesaContext ctx = OSMesaCreateContext(OSMESA_RGBA, NULL);
    OSMesaMakeCurrent(ctx, buffer, GL_UNSIGNED_BYTE, w, h);

    system("mkdir -p frames");

    for (int i = 0; i < 30; i++) {
        glClearColor(1, 1, 1, 1);
        glClear(GL_COLOR_BUFFER_BIT);

        // কার্টুন ফেস
        glColor3f(1, 0.8, 0);
        glBegin(GL_POLYGON);
        for(int j=0; j<100; j++) {
            float t = 2 * 3.14159 * j / 100;
            glVertex2f(0.5 * cos(t), 0.5 * sin(t));
        }
        glEnd();

        char fn[50];
        sprintf(fn, "frames/frame_%04d.png", i);
        stbi_write_png(fn, w, h, 4, buffer, w * 4);
    }
    std::cout << "Frames Rendered Successfully!" << std::endl;
    return 0;
}
