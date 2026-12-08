#include "gta6/MenuSounds.h"

#include <windows.h>
#include <mmsystem.h>

#include <cmath>
#include <cstdint>
#include <vector>

namespace vicex::gta6 {

namespace {

constexpr int kRate = 22050;  // Hz, 16-bit mono: small WAVs, clean enough for beeps
constexpr double kLevel = 0.13;  // peak amplitude: a soft tick, not a beep

struct Note {
    float from;  // Hz at the start
    float to;    // Hz at the end
    int ms;      // length
};

// Each sound: a short run of notes, frequency gliding within each. Phase
// carries across notes so the joins don't click. Low and soft: these play
// over the game's own audio, where a loud high beep is harsh.
const std::vector<Note> kSounds[] = {
    /*Navigate*/ {{740.0f, 740.0f, 35}},
    /*Select*/   {{494.0f, 494.0f, 40}, {740.0f, 740.0f, 70}},
    /*Back*/     {{330.0f, 262.0f, 70}},
    /*ToggleOn*/ {{440.0f, 880.0f, 100}},
    /*ToggleOff*/{{880.0f, 440.0f, 100}},
};

void Put16(std::vector<std::uint8_t>& out, std::uint32_t value) {
    out.push_back(static_cast<std::uint8_t>(value));
    out.push_back(static_cast<std::uint8_t>(value >> 8));
}

void Put32(std::vector<std::uint8_t>& out, std::uint32_t value) {
    Put16(out, value & 0xFFFF);
    Put16(out, value >> 16);
}

// The sound as a WAV file image: RIFF header, PCM format, the samples.
std::vector<std::uint8_t> MakeWav(const std::vector<Note>& notes) {
    std::vector<std::int16_t> samples;
    double phase = 0.0;  // carries across notes, so the joins don't click
    for (const Note& note : notes) {
        const int count = kRate * note.ms / 1000;
        const std::size_t begin = samples.size();
        samples.resize(begin + static_cast<std::size_t>(count));
        for (int i = 0; i < count; ++i) {
            const float t = static_cast<float>(i) / count;
            const float freq = note.from + (note.to - note.from) * t;
            phase += 2.0 * 3.14159265358979323846 * freq / kRate;
            // 4 ms fade in, 25% fade out: no clicks at the edges.
            const float attack = std::min(1.0f, static_cast<float>(i) / (kRate * 0.004f));
            const float release = std::min(1.0f, static_cast<float>(count - i) / (count * 0.25f));
            const float envelope = attack * release;
            samples[begin + static_cast<std::size_t>(i)] = static_cast<std::int16_t>(
                std::sin(phase) * envelope * 32767.0 * kLevel);
        }
    }

    const std::uint32_t dataSize = static_cast<std::uint32_t>(samples.size() * sizeof(std::int16_t));
    std::vector<std::uint8_t> wav;
    wav.reserve(44 + dataSize);
    wav.insert(wav.end(), {'R', 'I', 'F', 'F'});
    Put32(wav, 36 + dataSize);
    wav.insert(wav.end(), {'W', 'A', 'V', 'E', 'f', 'm', 't', ' '});
    Put32(wav, 16);               // PCM format chunk size
    Put16(wav, 1);                // PCM
    Put16(wav, 1);                // mono
    Put32(wav, static_cast<std::uint32_t>(kRate));
    Put32(wav, static_cast<std::uint32_t>(kRate * 2));  // byte rate
    Put16(wav, 2);                // block align
    Put16(wav, 16);               // bits per sample
    wav.insert(wav.end(), {'d', 'a', 't', 'a'});
    Put32(wav, dataSize);
    const std::uint8_t* bytes = reinterpret_cast<const std::uint8_t*>(samples.data());
    wav.insert(wav.end(), bytes, bytes + dataSize);
    return wav;
}

const std::vector<std::uint8_t>& WavFor(UiSound sound) {
    static std::vector<std::vector<std::uint8_t>> wavs;
    const std::size_t index = static_cast<std::size_t>(sound);
    if (wavs.empty()) wavs.resize(std::size(kSounds));
    if (wavs[index].empty()) wavs[index] = MakeWav(kSounds[index]);
    return wavs[index];
}

}  // namespace

void PlayUiSound(UiSound sound) {
    const auto& wav = WavFor(sound);
    PlaySoundW(reinterpret_cast<LPCWSTR>(wav.data()), nullptr,
               SND_MEMORY | SND_ASYNC | SND_NODEFAULT);
}

}  // namespace vicex::gta6
