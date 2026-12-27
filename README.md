# ct-pipeline

A C++20 medical image processing project built from scratch to learn how CT data, memory layout, and real software engineering tooling work under the hood.

## Why I'm Making This

Instead of just using black-box libraries or frameworks, I want to understand the fundamentals of C++ systems programming and medical imaging by building them step by step:
- How 2D slices and 3D CT volumes are stored in contiguous memory (`std::vector<float>`).
- How Hounsfield Units (HU), window/leveling, and spatial filters actually work mathematically.
- How to structure a real C++ project with target-based CMake, unit tests (Catch2/CTest), compiler warnings, and sanitizers (ASan/UBSan).

## What Works Right Now

- **`SliceHU` (2D):** Flat 1D row-major buffer storing CT slices in Hounsfield Units, with synthetic 512×512 phantom generation (air, soft tissue, lungs, bone, lesion).
- **Window/Leveling & Export:** DICOM-style windowing to export soft-tissue and bone views to `.ppm` images.
- **2D Spatial Filters:** Template-based 3×3 convolution supporting box blur and Sobel edge detection.
- **`VolumeHU` (3D):** Contiguous 3D volume container with anisotropic voxel spacing (`dx`, `dy`, `dz`), 3D-to-1D indexing, and axial slice extraction.
- **Build & Test Setup:** Modular CMake layout (`ct_core` static library linked into `ct_pipeline` and tests), Catch2 unit tests via CTest, and ASan/UBSan enabled in Debug builds.

## Build & Run Tests

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
ctest --test-dir build --output-on-failure
