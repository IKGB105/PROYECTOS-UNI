#include <cstdint>
#include <vector>
#include <iostream>

#include <SDL2/SDL.h>
#include <verilated.h>
#include "VVGA.h"

static constexpr int H_VISIBLE = 640;
static constexpr int V_VISIBLE = 480;
static constexpr int SCALE = 2;

int main(int argc, char** argv) {
    Verilated::commandArgs(argc, argv);

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "SDL_Init error: " << SDL_GetError() << "\n";
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "VGA Virtual Monitor (Verilator)",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        H_VISIBLE * SCALE,
        V_VISIBLE * SCALE,
        SDL_WINDOW_SHOWN
    );
    if (!window) {
        std::cerr << "SDL_CreateWindow error: " << SDL_GetError() << "\n";
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        std::cerr << "SDL_CreateRenderer error: " << SDL_GetError() << "\n";
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    SDL_Texture* texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_ARGB8888,
        SDL_TEXTUREACCESS_STREAMING,
        H_VISIBLE,
        V_VISIBLE
    );
    if (!texture) {
        std::cerr << "SDL_CreateTexture error: " << SDL_GetError() << "\n";
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    std::vector<uint32_t> framebuffer(H_VISIBLE * V_VISIBLE, 0xFF000000u);

    VVGA dut;
    dut.clk = 0;
    dut.rst = 1;
    dut.filter_enable = 0;
    dut.eval();

    bool running = true;
    bool prevAtOrigin = false;
    uint64_t ticks = 0;
    uint64_t frames = 0;

    auto drawFrame = [&]() {
        SDL_UpdateTexture(texture, nullptr, framebuffer.data(), H_VISIBLE * sizeof(uint32_t));
        SDL_RenderClear(renderer);
        SDL_RenderCopy(renderer, texture, nullptr, nullptr);
        SDL_RenderPresent(renderer);
    };

    while (running && !Verilated::gotFinish()) {
        SDL_Event ev;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) running = false;
            if (ev.type == SDL_KEYDOWN) {
                if (ev.key.keysym.sym == SDLK_ESCAPE) {
                    running = false;
                } else if (ev.key.keysym.sym == SDLK_1) {
                    dut.filter_enable = 0;
                    std::cout << "Filtro: 1 = Normal\n";
                } else if (ev.key.keysym.sym == SDLK_2) {
                    dut.filter_enable = 1;
                    std::cout << "Filtro: 2 = Invertido\n";
                } else if (ev.key.keysym.sym == SDLK_3) {
                    dut.filter_enable = 2;
                    std::cout << "Filtro: 3 = Grayscale\n";
                } else if (ev.key.keysym.sym == SDLK_4) {
                    dut.filter_enable = 3;
                    std::cout << "Filtro: 4 = Threshold\n";
                }
            }
        }

        if (ticks > 10) {
            dut.rst = 0;
        }

        dut.clk = 0;
        dut.eval();

        dut.clk = 1;
        dut.eval();

        uint16_t x = static_cast<uint16_t>(dut.x);
        uint16_t y = static_cast<uint16_t>(dut.y);

        if (x < H_VISIBLE && y < V_VISIBLE) {
            uint8_t rr = static_cast<uint8_t>(dut.r & 0xFF);
            uint8_t gg = static_cast<uint8_t>(dut.g & 0xFF);
            uint8_t bb = static_cast<uint8_t>(dut.b & 0xFF);
            framebuffer[y * H_VISIBLE + x] =
                0xFF000000u | (static_cast<uint32_t>(rr) << 16) |
                (static_cast<uint32_t>(gg) << 8) | static_cast<uint32_t>(bb);
        }

        bool atOrigin = (x == 0 && y == 0);
        if (atOrigin && !prevAtOrigin && dut.rst == 0) {
            drawFrame();
            frames++;
            if ((frames % 60) == 0) {
                std::cout << "Frames: " << frames << "\n";
            }
            SDL_Delay(1);
        }
        prevAtOrigin = atOrigin;

        ticks++;
    }

    dut.final();
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
