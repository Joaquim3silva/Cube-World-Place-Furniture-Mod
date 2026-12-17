#include "CWSDK/cwsdk.h"
#include <filesystem>
#include <fstream>
#include <vector>
#include <string>
#include <cmath>

namespace fs = std::filesystem;

struct VoxelColor { uint8_t r, g, b; };
struct ModeloCub {
    std::string nome;
    uint32_t sizeX, sizeY, sizeZ;
    std::vector<VoxelColor> voxels;
};

class ModMoveis : GenericMod {
    std::vector<ModeloCub> listaMoveis;
    int slotHotbar = 0;
    int paginaHotbar = 0;
    int rotacao = 0;
    int escala = 1;
    int filtroCor = 0;
    bool modoHotbar = false;

    void CarregarTodosCubs() {
        listaMoveis.clear();
        std::string pastaSprites = "sprites";
        if (!fs::exists(pastaSprites)) return;

        for (const auto& entry : fs::directory_iterator(pastaSprites)) {
            if (entry.path().extension() == ".cub") {
                std::ifstream arquivo(entry.path(), std::ios::binary);
                if (!arquivo.is_open()) continue;

                ModeloCub mod;
                mod.nome = entry.path().filename().string();
                arquivo.read(reinterpret_cast<char*>(&mod.sizeX), sizeof(uint32_t));
                arquivo.read(reinterpret_cast<char*>(&mod.sizeY), sizeof(uint32_t));
                arquivo.read(reinterpret_cast<char*>(&mod.sizeZ), sizeof(uint32_t));

                size_t total = mod.sizeX * mod.sizeY * mod.sizeZ;
                mod.voxels.resize(total);
                arquivo.read(reinterpret_cast<char*>(mod.voxels.data()), total * sizeof(VoxelColor));
                listaMoveis.push_back(mod);
            }
        }
    }

    virtual void Initialize() override {
        CarregarTodosCubs();
    }

    virtual int OnChat(std::wstring* message) override {
        if (*message == L"/moveis" || *message == L"/furniture") {
            modoHotbar = !modoHotbar;
            CarregarTodosCubs();
            return 1;
        }
        return 0;
    }

    virtual void OnGameTick(cube::Game* game) override {
        if (!modoHotbar || listaMoveis.empty()) return;

        HWND janelaAtual = GetForegroundWindow();
        DWORD pid = 0;
        GetWindowThreadProcessId(janelaAtual, &pid);
        if (pid != GetCurrentProcessId()) return;

        for (int i = 0; i < 9; ++i) {
            if (GetAsyncKeyState('1' + i) & 1) slotHotbar = i;
        }

        int totalPaginas = (static_cast<int>(listaMoveis.size()) + 8) / 9;
        if (GetAsyncKeyState(VK_PRIOR) & 1) paginaHotbar = (paginaHotbar + 1) % totalPaginas;
        if (GetAsyncKeyState(VK_NEXT) & 1) paginaHotbar = (paginaHotbar - 1 + totalPaginas) % totalPaginas;

        if (GetAsyncKeyState('R') & 1) rotacao = (rotacao + 1) % 4;
        if (GetAsyncKeyState(VK_OEM_PLUS) & 1) if (escala < 4) escala++;
        if (GetAsyncKeyState(VK_OEM_MINUS) & 1) if (escala > 1) escala--;
        if (GetAsyncKeyState('C') & 1) filtroCor = (filtroCor + 1) % 4;
    }
};

EXPORT Mod* MakeMod() { return new ModMoveis(); }
