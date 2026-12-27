#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include "VolumeHU.hpp"
#include "SliceHU.hpp"
#include "Filters.hpp"

TEST_CASE("SliceHU initializes and stores values correctly", "[SliceHU]") {
    SliceHU slice(4, 4, -1000.0f);

    REQUIRE(slice.width() == 4);
    REQUIRE(slice.height() == 4);
    REQUIRE(slice.getHU(2, 2) == Catch::Approx(-1000.0f));

    slice.setHU(1, 3, 40.0f);
    REQUIRE(slice.getHU(1, 3) == Catch::Approx(40.0f));
}

TEST_CASE("Sobel returns zero gradient on a flat region", "[Filters]") {
    SliceHU flat(5, 5, 100.0f);
    SliceHU edges = applySobel(flat);

    // Interior pixel should have zero gradient
    REQUIRE(edges.getHU(2, 2) == Catch::Approx(0.0f));
}

TEST_CASE("Sobel detects a vertical edge with expected magnitude", "[Filters]") {
    // 5x5 image: left side (x < 2) is 0 HU, right side (x >= 2) is 800 HU
    SliceHU img(5, 5, 0.0f);
    for (int y = 0; y < 5; ++y) {
        for (int x = 2; x < 5; ++x) {
            img.setHU(x, y, 800.0f);
        }
    }

    SliceHU edges = applySobel(img);

    // At x = 2 (center of the 3x3 window covers x=1 [0], x=2 [800], x=3 [800]):
    // Gx = (-1*0 - 2*0 - 1*0) + (1*800 + 2*800 + 1*800) = 3200
    // Gy = 0
    REQUIRE(edges.getHU(2, 2) == Catch::Approx(3200.0f));
}

TEST_CASE("VolumeHU 3D indexing and axial extraction", "[volume]") {
    VolumeHU vol(3, 4, 5, -1000.0f, 0.7f, 0.7f, 2.5f);
    vol.setHU(2, 1, 4, 420.0f);

    REQUIRE(vol.getHU(2, 1, 4) == 420.0f);
    REQUIRE(vol.getHU(0, 0, 0) == -1000.0f);

    SliceHU axial = vol.extractAxialSlice(4);
    REQUIRE(axial.getHU(2, 1) == 420.0f);
    REQUIRE(axial.getHU(0, 0) == -1000.0f);
}