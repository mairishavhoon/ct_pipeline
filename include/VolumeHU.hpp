#pragma once

#include <vector>
#include "SliceHU.hpp"

class VolumeHU {
public:
    VolumeHU(int width,
             int height,
             int depth,
             float initialValue = -1000.0f,
             float spacingX = 1.0f,
             float spacingY = 1.0f,
             float spacingZ = 1.0f);

    VolumeHU();

    VolumeHU(int width, int height, int depth);

    int width() const;
    int height() const;
    int depth() const;

    float spacingX() const;
    float spacingY() const;
    float spacingZ() const;

    float getHU(int x, int y, int z) const;
    void setHU(int x, int y, int z, float value);


    SliceHU extractAxialSlice(int z) const;

private:
    int width_;
    int height_;
    int depth_;
    float spacingX_;
    float spacingY_;
    float spacingZ_;
    std::vector<float> data_;
};