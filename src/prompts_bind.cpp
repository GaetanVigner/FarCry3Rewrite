// The title's prompt functions bound to prompts.h: sub_836051C0 (a control id's name, for the QTE prompts) and
// sub_82679A68 (a text prompt's image from its action record's control name).
#include <cstring>

#include "prompts.h"

extern "C" void __imp__sub_836051C0(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82679A68(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_82341558(PPCContext& __restrict ctx, uint8_t* base);

namespace {

uint32_t Load32(const uint8_t* base, uint32_t address) {
  uint32_t v;
  std::memcpy(&v, base + address, sizeof(v));
  return __builtin_bswap32(v);
}

}  // namespace

extern "C" void sub_836051C0(PPCContext& __restrict ctx, uint8_t* base) {
  const uint32_t asked = ctx.r4.u32;
  const uint32_t id = farcry3::prompts::QteId(uint32_t(ctx.lr), asked);
  if (id != asked) ctx.r4.u64 = id;
  __imp__sub_836051C0(ctx, base);
}

// r5 is the caller's own copy of the action record (sub_8268ADC8 / sub_8268AFA0, through sub_82665D10); its name holder
// for r7 is set to the chosen id's name with the title's string assignment (sub_82341558) before the title builds the
// prompt.
extern "C" void sub_82679A68(PPCContext& __restrict ctx, uint8_t* base) {
  using namespace farcry3::prompts;
  const uint32_t which = ctx.r7.u32;
  if (which < 2) {
    const uint32_t holder = ctx.r5.u32 + kTextNameField[which];
    const uint32_t text = Load32(base, holder);
    if (text) {
      const uint32_t length = Load32(base, text + 4);
      if (length > 0 && length < 32) {
        const std::string_view name(reinterpret_cast<const char*>(base + text + 12), length);
        if (const std::optional<uint32_t> asked = ControlId(name)) {
          const uint32_t id = TextId(*asked);
          if (id != *asked && kNames[id].literal) {
            PPCContext assign = ctx;
            assign.r3.u64 = holder;
            assign.r4.u64 = kNames[id].literal;
            sub_82341558(assign, base);
          }
        }
      }
    }
  }
  __imp__sub_82679A68(ctx, base);
}
