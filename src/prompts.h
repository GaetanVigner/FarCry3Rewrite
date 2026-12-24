// Far Cry 3's button prompts on Any360's declared prompt functions (glyph mechanism C, Any360's docs/GLYPHS.md):
// Dunia's control ids, the names sub_836051C0 gives them, and which of the title's calls draw a prompt.
// docs/GLYPHS.md in this repository has the evidence for every address.
#pragma once

#include <cstdint>
#include <optional>
#include <string_view>

#include "any360/host/prompts.h"

namespace farcry3::prompts {

struct ControlName {
  std::string_view name;
  uint32_t literal = 0;  // the name's C string in the image
};

// Ids 1..23; id 21 has no name.
inline constexpr ControlName kNames[24] = {
    {},
    {"Button1", 0x82045160},
    {"Button2", 0x82045158},
    {"Button3", 0x8210C344},
    {"Button4", 0x8210C33C},
    {"ShoulderRight2", 0x8210C2FC},
    {"ShoulderLeft2", 0x8210C31C},
    {"ShoulderLeft1", 0x8210C32C},
    {"ShoulderRight1", 0x8210C30C},
    {"PadUp", 0x8210C2B8},
    {"PadDown", 0x8210C2B0},
    {"PadLeft", 0x8210C2A8},
    {"PadRight", 0x8210C29C},
    {"ThumbstickLeft_Left", 0x82145C3C},
    {"ThumbstickRight_Left", 0x82145BE4},
    {"ThumbstickLeft_Right", 0x82145C24},
    {"ThumbstickRight_Right", 0x82145BCC},
    {"ThumbstickLeft_Up", 0x82145C10},
    {"ThumbstickRight_Up", 0x82145BB8},
    {"ThumbstickLeft_Down", 0x82145BFC},
    {"ThumbstickRight_Down", 0x82145BA0},
    {},
    {"RightStickPress", 0x8210C2C4},
    {"LeftStickPress", 0x8210C2D4},
};

// The ids as places on the Xbox pad, and the one art set the title draws (UI\Common\Textures\Buttons\xenon).
const any360::sys::PromptTable& Table();

// The id a name gives (sub_83604BE8, case-sensitive here); nullopt for any other name.
std::optional<uint32_t> ControlId(std::string_view name);

// The return addresses of the calls to sub_836051C0 that build a QTE prompt's image (sub_83606408, sub_835E67A8).
// Its other two callers (sub_835E6640, sub_83606198) build the QTE's input action name, which stays the title's.
inline constexpr uint32_t kQteDrawReturns[] = {0x83606458, 0x835E681C, 0x835E68CC, 0x835E6994};
bool DrawsQte(uint32_t return_address);

// The id the title draws for `asked`: Any360's choice when the call draws a prompt, else `asked`.
uint32_t QteId(uint32_t return_address, uint32_t asked, any360::host::rexglue::PromptGlyphSource glyphs = nullptr);
uint32_t TextId(uint32_t asked, any360::host::rexglue::PromptGlyphSource glyphs = nullptr);

// sub_82679A68's record: the name holders it reads for its `which` (r7: 0 primary, 1 alternate).
inline constexpr uint32_t kTextNameField[2] = {0x10, 0x18};

}  // namespace farcry3::prompts
