// Build a multi-image Windows icon in the ignored build directory.
#include "../src/emblem.h"
#include <fstream>
#include <iostream>
#include <iterator>

int main(int argc, char** argv) {
    if (argc != 2)
        return 1;
    std::ofstream out(argv[1], std::ios::binary);
    auto word = [&](unsigned x) {
        out.put(char(x));
        out.put(char(x >> 8));
    };
    auto dword = [&](unsigned x) {
        word(x);
        word(x >> 16);
    };
    auto maskStride = [](int n) { return 4 * ((n + 31) / 32); };
    int offset = 6 + int(std::size(emblem::sizes)) * 16;
    word(0);
    word(1);
    word(unsigned(std::size(emblem::sizes)));
    for (int n : emblem::sizes) {
        out.put(char(n));
        out.put(char(n));
        word(0);
        word(1);
        word(32);
        int bytes = 40 + 4 * n * n + n * maskStride(n);
        dword(bytes);
        dword(offset);
        offset += bytes;
    }
    for (int n : emblem::sizes) {
        auto pixels = emblem::render(n, false, true);
        dword(40);
        dword(n);
        dword(2 * n);
        word(1);
        word(32);
        for (int i = 0; i < 6; ++i)
            dword(0);
        for (int y = n - 1; y >= 0; --y)
            for (int x = 0; x < n; ++x)
                dword(pixels[y * n + x]);
        for (int y = n - 1; y >= 0; --y)
            for (int b = 0; b < maskStride(n); ++b) {
                unsigned mask = 0;
                for (int k = 0; k < 8; ++k) {
                    int x = 8 * b + k;
                    if (x < n && !(pixels[y * n + x] >> 24))
                        mask |= 128 >> k;
                }
                out.put(char(mask));
            }
    }
    out.close();
    return out ? 0 : 1;
}
