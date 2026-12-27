#include "VolumeHU.hpp"

#include <cstddef>

VolumeHU::VolumeHU(int width,
                   int height,
                   int depth,
                   float initialValue,
                   float spacingX,
                   float spacingY,
                   float spacingZ)
    : width_(width),
      height_(height),
      depth_(depth),
      spacingX_(spacingX),
      spacingY_(spacingY),
      spacingZ_(spacingZ),
      data_(static_cast<std::size_t>(width) * height * depth, initialValue) {}

int VolumeHU::width() const { return width_; }
int VolumeHU::height() const { return height_; }
int VolumeHU::depth() const { return depth_; }

float VolumeHU::spacingX() const { return spacingX_; }
float VolumeHU::spacingY() const { return spacingY_; }
float VolumeHU::spacingZ() const { return spacingZ_; }

float VolumeHU::getHU(int x, int y, int z) const {
    const std::size_t idx =
        static_cast<std::size_t>(z) * width_ * height_ +
        static_cast<std::size_t>(y) * width_ +
        static_cast<std::size_t>(x);
    return data_[idx];
}

void VolumeHU::setHU(int x, int y, int z, float value) {
    const std::size_t idx =
        static_cast<std::size_t>(z) * width_ * height_ +
        static_cast<std::size_t>(y) * width_ +
        static_cast<std::size_t>(x);
    data_[idx] = value;
}

SliceHU VolumeHU::extractAxialSlice(int z) const {
    SliceHU slice(width_, height_);
    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            slice.setHU(x, y, getHU(x, y, z));
        }
    }
    return slice;
}
