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

struct BlocoAlterado {
    int x, y, z;
    cube::Block blocoAnterior;
};

struct MovelColocado {
    std::vector<BlocoAlterado> blocos;
};

class ModMoveis : GenericMod {
    std::vector<ModeloCub> listaMoveis;
    std::vector<MovelColocado> moveisNoMundo;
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

    void ObterPosicaoMira(cube::Game* game, int& outX, int& outY, int& outZ) {
        auto player = game->GetPlayer();
        float yawRad = (player->entity_data.rotation.z + 90.0f) * (3.14159265f / 180.0f);
        float distBlocos = 4.0f;

        outX = static_cast<int>((player->entity_data.position.x / 65536.0f) + std::cos(yawRad) * distBlocos);
        outY = static_cast<int>((player->entity_data.position.y / 65536.0f) + std::sin(yawRad) * distBlocos);
        outZ = static_cast<int>(player->entity_data.position.z / 65536.0f);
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

        int totalPaginas = (listaMoveis.size() + 8) / 9;
        if (GetAsyncKeyState(VK_PRIOR) & 1) paginaHotbar = (paginaHotbar + 1) % totalPaginas;
        if (GetAsyncKeyState(VK_NEXT) & 1) paginaHotbar = (paginaHotbar - 1 + totalPaginas) % totalPaginas;

        if (GetAsyncKeyState('R') & 1) rotacao = (rotacao + 1) % 4;
        if (GetAsyncKeyState(VK_OEM_PLUS) & 1) if (escala < 4) escala++;
        if (GetAsyncKeyState(VK_OEM_MINUS) & 1) if (escala > 1) escala--;
        if (GetAsyncKeyState('C') & 1) filtroCor = (filtroCor + 1) % 4;

        int indiceReal = (paginaHotbar * 9) + slotHotbar;
        if (indiceReal >= listaMoveis.size()) indiceReal = listaMoveis.size() - 1;

        if (GetAsyncKeyState(VK_RBUTTON) & 1) {
            PosicionarNoMundo(game, listaMoveis[indiceReal]);
        }

        if (GetAsyncKeyState(VK_LBUTTON) & 1) {
            DestruirMovelNaMira(game);
        }
    }

    VoxelColor AplicarFiltroCor(VoxelColor cor) {
        if (filtroCor == 1) return { static_cast<uint8_t>(cor.r * 0.6), static_cast<uint8_t>(cor.g * 0.4), static_cast<uint8_t>(cor.b * 0.3) };
        if (filtroCor == 2) { uint8_t cinza = (cor.r + cor.g + cor.b) / 3; return { cinza, cinza, cinza }; }
        if (filtroCor == 3) return { 255, static_cast<uint8_t>(cor.g * 0.8 + 40), 30 };
        return cor;
    }

    void PosicionarNoMundo(cube::Game* game, const ModeloCub& modelo) {
        if (!game->GetPlayer()) return;

        int baseX, baseY, baseZ;
        ObterPosicaoMira(game, baseX, baseY, baseZ);

        MovelColocado novoMovel;

        for (uint32_t z = 0; z < modelo.sizeZ; ++z) {
            for (uint32_t y = 0; y < modelo.sizeY; ++y) {
                for (uint32_t x = 0; x < modelo.sizeX; ++x) {
                    VoxelColor cor = modelo.voxels[x + y * modelo.sizeX + z * modelo.sizeX * modelo.sizeY];
                    if (cor.r == 0 && cor.g == 0 && cor.b == 0) continue;

                    cor = AplicarFiltroCor(cor);
                    int rx = x, ry = y;
                    if (rotacao == 1) { rx = -y; ry = x; }
                    else if (rotacao == 2) { rx = -x; ry = -y; }
                    else if (rotacao == 3) { rx = y; ry = -x; }

                    for (int sz = 0; sz < escala; ++sz) {
                        for (int sy = 0; sy < escala; ++sy) {
                            for (int sx = 0; sx < escala; ++sx) {
                                int wx = baseX + (rx * escala) + sx;
                                int wy = baseY + (ry * escala) + sy;
                                int wz = baseZ + (z * escala) + sz;

                                cube::Block* atual = game->world->GetBlock(wx, wy, wz);
                                if (atual) novoMovel.blocos.push_back({ wx, wy, wz, *atual });

                                cube::Block block;
                                block.red = cor.r;
                                block.green = cor.g;
                                block.blue = cor.b;
                                block.type = cube::Block::Solid;
                                game->world->SetBlock(wx, wy, wz, block);
                            }
                        }
                    }
                }
            }
        }
        if (!novoMovel.blocos.empty()) {
            moveisNoMundo.push_back(novoMovel);
        }
    }

    void DestruirMovelNaMira(cube::Game* game) {
        if (!game->GetPlayer() || moveisNoMundo.empty()) return;

        int miraX, miraY, miraZ;
        ObterPosicaoMira(game, miraX, miraY, miraZ);

        for (int i = moveisNoMundo.size() - 1; i >= 0; --i) {
            for (const auto& b : moveisNoMundo[i].blocos) {
                if (std::abs(b.x - miraX) <= 4 && std::abs(b.y - miraY) <= 4 && std::abs(b.z - miraZ) <= 4) {
                    for (const auto& restaurar : moveisNoMundo[i].blocos) {
                        game->world->SetBlock(restaurar.x, restaurar.y, restaurar.z, restaurar.blocoAnterior);
                    }
                    moveisNoMundo.erase(moveisNoMundo.begin() + i);
                    return;
                }
            }
        }
    }
};

EXPORT Mod* MakeMod() { return new ModMoveis(); }
