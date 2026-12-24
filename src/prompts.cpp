#include "prompts.h"

#include <algorithm>
#include <cctype>
#include <iterator>

namespace farcry3::prompts {

namespace {

using any360::sys::ControllerFamily;
using any360::sys::PromptControl;
using any360::sys::PromptTable;
using any360::sys::XboxControl;

PromptTable MakeTable() {
  using F = ControllerFamily;
  using X = XboxControl;
  return PromptTable(
      {
          {1, X::kA},       {2, X::kB},       {3, X::kX},          {4, X::kY},
          {5, X::kRt},      {6, X::kLt},      {7, X::kLb},         {8, X::kRb},
          {9, X::kUp},      {10, X::kDown},   {11, X::kLeft},      {12, X::kRight},
          {13, X::kLeftX, -1}, {14, X::kRightX, -1}, {15, X::kLeftX, 1}, {16, X::kRightX, 1},
          {17, X::kLeftY, 1},  {18, X::kRightY, 1},  {19, X::kLeftY, -1}, {20, X::kRightY, -1},
          {22, X::kRs},     {23, X::kLs},
      },
      {{"xenon",
        {F::kXbox360, F::kXboxOne, F::kGeneric, F::kPs3, F::kPs4, F::kPs5, F::kSwitch, F::kSteamController,
         F::kSteamDeck}}});
}

bool SameName(std::string_view a, std::string_view b) {
  return a.size() == b.size() && std::equal(a.begin(), a.end(), b.begin(), [](char x, char y) {
           return std::tolower(static_cast<unsigned char>(x)) == std::tolower(static_cast<unsigned char>(y));
         });
}

any360::host::rexglue::PromptIdBinding Binding(any360::host::rexglue::PromptGlyphSource glyphs) {
  return {&Table(), 4, 0, glyphs, 0};
}

}  // namespace

const PromptTable& Table() {
  static const PromptTable table = MakeTable();
  return table;
}

std::optional<uint32_t> ControlId(std::string_view name) {
  if (name.empty()) return std::nullopt;
  for (uint32_t id = 1; id < std::size(kNames); ++id)
    if (!kNames[id].name.empty() && SameName(kNames[id].name, name)) return id;
  return std::nullopt;
}

bool DrawsQte(uint32_t return_address) {
  return std::find(std::begin(kQteDrawReturns), std::end(kQteDrawReturns), return_address) !=
         std::end(kQteDrawReturns);
}

uint32_t QteId(uint32_t return_address, uint32_t asked, any360::host::rexglue::PromptGlyphSource glyphs) {
  return DrawsQte(return_address) ? any360::host::rexglue::PromptId(Binding(glyphs), asked) : asked;
}

uint32_t TextId(uint32_t asked, any360::host::rexglue::PromptGlyphSource glyphs) {
  return any360::host::rexglue::PromptId(Binding(glyphs), asked);
}

}  // namespace farcry3::prompts
