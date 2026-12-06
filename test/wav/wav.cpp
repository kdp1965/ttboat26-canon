// wav.cpp - the canon's PWM output as a 48 kHz WAV file:  Vcanon out.wav seconds
// (750 clocks of 36 MHz per sample; the sample is the number of clocks the pin was high)
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include "Vtt_um_MichaelBell_canon.h"

int main(int argc, char **argv) {
    const char *name = argc > 1 ? argv[1] : "out.wav";
    double secs = argc > 2 ? atof(argv[2]) : 10;
    Vtt_um_MichaelBell_canon *d = new Vtt_um_MichaelBell_canon;
    d->ena = 1; d->ui_in = 0; d->uio_in = 0; d->rst_n = 0;
    for (int i = 0; i < 8; i++) { d->clk = 0; d->eval(); d->clk = 1; d->eval(); }
    d->rst_n = 1;
    uint32_t n = (uint32_t)(secs * 48000);
    std::vector<int16_t> s(n);
    for (uint32_t k = 0; k < n; k++) {
        int high = 0;
        for (int i = 0; i < 750; i++) {
            d->clk = 0; d->eval(); d->clk = 1; d->eval();
            high += (d->uio_out >> 7) & 1;
        }
        s[k] = (int16_t)((high - 375) * 80);
    }
    FILE *f = fopen(name, "wb");
    uint32_t bytes = n * 2, u; uint16_t h;
    fwrite("RIFF", 1, 4, f); u = 36 + bytes; fwrite(&u, 4, 1, f); fwrite("WAVEfmt ", 1, 8, f);
    u = 16; fwrite(&u, 4, 1, f); h = 1; fwrite(&h, 2, 1, f); fwrite(&h, 2, 1, f);
    u = 48000; fwrite(&u, 4, 1, f); u = 96000; fwrite(&u, 4, 1, f); h = 2; fwrite(&h, 2, 1, f); h = 16; fwrite(&h, 2, 1, f);
    fwrite("data", 1, 4, f); fwrite(&bytes, 4, 1, f); fwrite(s.data(), 2, n, f); fclose(f);
    return 0;
}
