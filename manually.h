
// This file is used during compilation, if you're not using the Python script.
// Edit the parameters of this file before compilation.

constexpr int colors = 2;
constexpr std::array<int, colors> avoidSizes {3,5};
constexpr std::array<AvoidType, colors> avoidTypes {CLIQUE, ALMOST_CLIQUE};
constexpr OutputOptions outputOptions = OutputOptions::FIRSTFOLK;

struct MySettings{
    constexpr static int ordering = 1;
    constexpr static bool printSplit = false;
};
