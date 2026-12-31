// Writes on PengVIn's overlay with the player's own fonts (Fonts.h). Each
// letter is drawn once, onto a sheet that PengVIn keeps, and a text is one
// drawing made of pieces of it.
#pragma once

#include <array>
#include <atomic>
#include <cstdint>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

#include "core/Brand.h"
#include "pengvin/Fonts.h"
#include "pengvin_mod.h"

namespace vicex::pengvin {

class Letters {
public:
    Letters() = default;
    ~Letters();
    Letters(const Letters&) = delete;
    Letters& operator=(const Letters&) = delete;

    // Looks for the fonts of these languages, on a thread of its own.
    void Load(std::vector<std::string> languages);
    bool Loading() const { return !loaded_.load(std::memory_order_acquire); }
    const std::string& Trouble() const { return why_; }  // once loaded; empty: none

    void Language(const std::string& code);  // whose fonts come first
    bool Can(const std::string& text);       // whether the fonts have all its letters
    static bool HostCan(const std::string& text);  // the same of PengVIn's own font

    static bool Works(const pengvin_overlay_t& surface);  // whether this PengVIn can draw pieces of a sheet
    void Begin();                                         // a new picture
    float Width(const std::string& text, float pixels);   // in pixels; `pixels`: the letters' height
    void Draw(const pengvin_overlay_t& surface, const std::string& text, float x, float y, float pixels, brand::Rgba color);
    void Flush(const pengvin_overlay_t& surface);  // what Draw has gathered

private:
    static constexpr int kSheet = 1024, kSheets = 6;

    struct Placed {
        int sheet = -1;  // nothing to draw: a space
        int x = 0, y = 0, width = 0, height = 0, left = 0, top = 0;
    };
    struct Sheet {
        std::uint32_t canvas = 0;
        int x = 0, y = 0, row = 0;  // where the next letter goes, and how tall this row is
        std::vector<pengvin_mesh_vertex_t> corners;
        std::vector<std::uint32_t> order;
    };

    const Placed* Place(const pengvin_overlay_t& surface, const Letter& letter, int size);
    bool Room(const pengvin_overlay_t& surface, int width, int height, Placed& at);

    std::thread finder_;
    std::atomic<bool> loaded_{false};
    std::string why_;
    FontLists lists_;
    Fonts fonts_;

    std::array<Sheet, kSheets> sheets_;
    int current_ = 0;
    std::unordered_map<std::uint64_t, Placed> placed_;
    std::vector<std::uint8_t> pixels_;
    double spentMs_ = 0.0;
};

}  // namespace vicex::pengvin
