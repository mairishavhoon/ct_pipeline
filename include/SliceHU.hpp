#pragma once

#include <string>
#include <vector>

class SliceHU {
public:
    SliceHU(int width, int height, float initialValue = -1000.0f);

    int width() const;
    int height() const;

    float getHU(int x, int y) const;
    void setHU(int x, int y, float value);

private:
    int width_;
    int height_;
    std::vector<float> data_;
};

// Free helper for exporting windowed slices to PPM
void saveWindowedPPM(const SliceHU& slice, float center, float width, const std::string& filename);