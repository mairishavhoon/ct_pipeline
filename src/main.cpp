#include "Filters.hpp"
#include "SliceHU.hpp"

void drawCircle(SliceHU& slice, float cx, float cy, float radius, float hu) {
    for (int y = 0; y < slice.height(); ++y) {
        for (int x = 0; x < slice.width(); ++x) {
            float dx = static_cast<float>(x) - cx;
            float dy = static_cast<float>(y) - cy;
            if (dx * dx + dy * dy <= radius * radius) {
                slice.setHU(x, y, hu);
            }
        }
    }
}

int main() {
    SliceHU phantom(512, 512); // 512x512 slice filled with -1000.0f (air)
    drawCircle(phantom, 256, 256, 180, 40.0f);
    drawCircle(phantom, 166, 256, 50, -700.0f);
    drawCircle(phantom, 346, 256, 50, -700.0f);
    drawCircle(phantom, 256, 360, 30, 800.0f);
    drawCircle(phantom, 256.0f, 175.0f, 18.0f, 100.0f);

    SliceHU blurred = applyBoxBlur(phantom);
    SliceHU sobel = applySobel(phantom);

    saveWindowedPPM(phantom, 40.0f, 400.0f, "soft_tissue.ppm");
    saveWindowedPPM(phantom, 400.0f, 1800.0f, "bone.ppm");
    saveWindowedPPM(blurred, 40.0f, 400.0f, "soft_tissue_blur.ppm");
    saveWindowedPPM(sobel, 500.0f, 1000.0f, "edges.ppm");

    return 0;
}