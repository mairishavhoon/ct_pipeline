#include "SliceHU.hpp"

#include <algorithm>
#include <fstream>
#include <stdexcept>

SliceHU::SliceHU(int width, int height, float initialValue)
    : width_(width), height_(height), data_(static_cast<size_t>(width) * height, initialValue) {}

int SliceHU::width() const { return width_; }
int SliceHU::height() const { return height_; }

float SliceHU::getHU(int x, int y) const {
    return data_[static_cast<size_t>(y) * width_ + x];
}

void SliceHU::setHU(int x, int y, float value) {
    data_[static_cast<size_t>(y) * width_ + x] = value;
}

void saveWindowedPPM(const SliceHU& slice, float center, float width, const std::string& filename) {
    std::ofstream out(filename);
    if (!out) {
        throw std::runtime_error("Failed to open output file: " + filename);
    }

    const float minHU = center - width / 2.0f;
    const float maxHU = center + width / 2.0f;

    out << "P3\n" << slice.width() << " " << slice.height() << "\n255\n";

    for (int y = 0; y < slice.height(); ++y) {
        for (int x = 0; x < slice.width(); ++x) {
            float hu = slice.getHU(x, y);
            float normalized = (hu - minHU) / (maxHU - minHU);
            int gray = static_cast<int>(std::clamp(normalized, 0.0f, 1.0f) * 255.0f);
            out << gray << " " << gray << " " << gray << " ";
        }
        out << "\n";
    }
}