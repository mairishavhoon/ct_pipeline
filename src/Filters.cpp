#include "Filters.hpp"
#include <cmath>

SliceHU applyBoxBlur(const SliceHU& input) {
    SliceHU output(input.width(), input.height(), -1000.0f);

    // 2. Loop over interior pixels (skipping the 1-pixel outer border)
    for (int y = 1; y < input.height() - 1; ++y) {
        for (int x = 1; x < input.width() - 1; ++x) {
            float sum = 0.0f;

            // TODO: Nested loop over dy = -1..1 and dx = -1..1
            //       and add input.getHU(x + dx, y + dy) to sum
            for (int i = y-1; i <= y + 1; ++i) {
                for (int j = x-1; j <= x + 1; ++j) {
                    sum += input.getHU(j, i);
                }
            }

            // TODO: Compute the average (sum / 9.0f)
            float average = sum / 9.0f;

            // TODO: Write it to output with output.setHU(x, y, average)
            output.setHU(x, y, average);
        }
    }

    return output;
}

SliceHU applySobel(const SliceHU& input) {
    // Initialize with 0.0f since gradient magnitude is always >= 0
    SliceHU output(input.width(), input.height(), 0.0f);

    const int kx[3][3] = {
        {-1, 0, 1},
        {-2, 0, 2},
        {-1, 0, 1}
    };

    const int ky[3][3] = {
        {-1, -2, -1},
        { 0,  0,  0},
        { 1,  2,  1}
    };

    for (int y = 1; y < input.height() - 1; ++y) {
        for (int x = 1; x < input.width() - 1; ++x) {
            float gx = 0.0f;
            float gy = 0.0f;

            // TODO: Nested loop over dy = -1..1 and dx = -1..1
            //       1. Read float hu = input.getHU(x + dx, y + dy);
            //       2. Multiply hu by kx[dy + 1][dx + 1] and add to gx
            //       3. Multiply hu by ky[dy + 1][dx + 1] and add to gy
            for (int dy = -1; dy <= 1; ++dy) {
                for (int dx = -1; dx <= 1; ++dx) {
                    float hu = input.getHU(x + dx, y + dy);
                    gx += kx[dy + 1][dx + 1] * hu;
                    gy += ky[dy + 1][dx + 1] * hu;
                }
            }
            // TODO: Compute float magnitude = std::sqrt(gx * gx + gy * gy);
            float mag = std::sqrt(gx * gx + gy * gy);
            // TODO: output.setHU(x, y, magnitude);
            output.setHU(x, y, mag);
        }
    }
    return output;
}