// Far Cry 3's prompt adapter (src/prompts.h, src/prompts_bind.cpp) through the ABI the title calls it by: the
// bindings of sub_836051C0 and sub_82679A68 called with the title's registers, guest memory at the title's
// addresses, the title's own functions replaced by recorders. The glyphs come from Any360's host query
// (PlayerGlyph) with a bindings file swapping A and B.
#include <cstdio>
#include <cstring>
#include <iterator>
#include <string_view>
#include <tuple>
#include <vector>

#include "any360/host/players.h"
#include "any360/sys/input_bindings.h"
#include "prompts.h"

#ifdef _WIN32
#include <windows.h>
#else
#include <sys/mman.h>
#endif

using namespace farcry3::prompts;
using any360::sys::ControllerFamily;
using any360::sys::Glyph;
using any360::sys::XboxControl;

namespace {

int g_failures = 0;
#define CHECK(c)                                                                 \
  do {                                                                           \
    if (!(c)) {                                                                  \
      std::printf("farcry3_prompts_tests: FAILED line %d: %s\n", __LINE__, #c); \
      ++g_failures;                                                              \
    }                                                                            \
  } while (0)

struct Seen {
  int calls = 0;
  uint64_t r3 = 0, r4 = 0, r5 = 0, r7 = 0;
};
Seen g_name, g_text, g_assign;

// A glyph source of the test's own: A and B swapped, the left stick's axes swapped, on `g_family`.
ControllerFamily g_family = ControllerFamily::kXbox360;
Glyph Swapped(uint32_t, XboxControl control) {
  Glyph g{g_family, any360::sys::GlyphSet(g_family), ""};
  if (g_family == ControllerFamily::kKeyboardMouse) {
    g.control = control == XboxControl::kA ? "key:space" : "";
    return g;
  }
  switch (control) {
    case XboxControl::kA: g.control = "east"; break;
    case XboxControl::kB: g.control = "south"; break;
    case XboxControl::kLeftY: g.control = "right_y"; break;
    default: g.control = any360::sys::Name(any360::sys::OwnPlace(control)); break;
  }
  return g;
}

uint8_t* g_base = nullptr;
constexpr uint32_t kRecord = 0x70000000, kText = 0x70001000;

uint8_t* ReserveGuest() {
#ifdef _WIN32
  uint8_t* base = static_cast<uint8_t*>(VirtualAlloc(nullptr, 0x100000000ull, MEM_RESERVE, PAGE_NOACCESS));
  if (base && !VirtualAlloc(base + kRecord, 0x2000, MEM_COMMIT, PAGE_READWRITE)) return nullptr;
  return base;
#else
  void* p = mmap(nullptr, 0x100000000ull, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
  if (p == MAP_FAILED) return nullptr;
  uint8_t* base = static_cast<uint8_t*>(p);
  if (mprotect(base + kRecord, 0x2000, PROT_READ | PROT_WRITE)) return nullptr;
  return base;
#endif
}

void Store32(uint32_t address, uint32_t v) {
  v = __builtin_bswap32(v);
  std::memcpy(g_base + address, &v, 4);
}

void PutName(uint32_t field, std::string_view name) {
  std::memset(g_base + kRecord, 0, 0x40);
  std::memset(g_base + kText, 0, 0x40);
  Store32(kRecord + field, name.empty() ? 0 : kText);
  Store32(kText + 4, uint32_t(name.size()));
  std::memcpy(g_base + kText + 12, name.data(), name.size());
}

}  // namespace

extern "C" void sub_836051C0(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_82679A68(PPCContext& __restrict ctx, uint8_t* base);

extern "C" void __imp__sub_836051C0(PPCContext& __restrict ctx, uint8_t*) {
  ++g_name.calls;
  g_name.r3 = ctx.r3.u64;
  g_name.r4 = ctx.r4.u64;
}
extern "C" void __imp__sub_82679A68(PPCContext& __restrict ctx, uint8_t*) {
  ++g_text.calls;
  g_text.r5 = ctx.r5.u64;
  g_text.r7 = ctx.r7.u64;
}
extern "C" void sub_82341558(PPCContext& __restrict ctx, uint8_t*) {
  ++g_assign.calls;
  g_assign.r3 = ctx.r3.u64;
  g_assign.r4 = ctx.r4.u64;
}

namespace {

void TableTests() {
  for (uint32_t id = 1; id < std::size(kNames); ++id) {
    if (id == 21) {
      CHECK(!Table().Control(id) && !ControlId(kNames[id].name));
      continue;
    }
    CHECK(ControlId(kNames[id].name) == id);
    const auto c = Table().Control(id);
    CHECK(c && Table().Id({c->control, c->direction}) == id);
  }
  CHECK(ControlId("button2") == 2u && !ControlId("Button") && !ControlId("") && !ControlId("Qte_Button1"));
  CHECK(Table().ArtFor(ControllerFamily::kPs5) == 0 && Table().ArtFor(ControllerFamily::kKeyboardMouse) == -1);
}

void QteTests() {
  g_family = ControllerFamily::kXbox360;
  for (uint32_t lr : kQteDrawReturns) {
    CHECK(QteId(lr, 1, &Swapped) == 2 && QteId(lr, 2, &Swapped) == 1 && QteId(lr, 3, &Swapped) == 3);
    CHECK(QteId(lr, 17, &Swapped) == 18 && QteId(lr, 19, &Swapped) == 20);
  }
  // The QTE's input action names: the title's own ids.
  CHECK(QteId(0x835E668C, 1, &Swapped) == 1 && QteId(0x836061D0, 1, &Swapped) == 1);
  CHECK(QteId(0, 1, &Swapped) == 1);
  g_family = ControllerFamily::kPs5;
  CHECK(QteId(0x83606458, 1, &Swapped) == 2);
  g_family = ControllerFamily::kKeyboardMouse;
  CHECK(QteId(0x83606458, 1, &Swapped) == 1 && TextId(1, &Swapped) == 1);
  g_family = ControllerFamily::kXbox360;
  CHECK(TextId(1, &Swapped) == 2 && TextId(21, &Swapped) == 21 && TextId(99, &Swapped) == 99);
}

// Through the bindings, with the host's own glyph query.
void AbiTests() {
  any360::host::rexglue::SetPlayerBindings(any360::sys::InputBindings::Parse(
      R"({"version": 1, "profiles": {"gamepad": {"xbox:a": ["east"], "xbox:b": ["south"]}}})"));
  const bool swapped = any360::host::rexglue::PlayerGlyph(0, XboxControl::kA).control == "east";
  CHECK(swapped);
  PPCContext ctx{};
  ctx.r3.u64 = 0x7000F000;
  ctx.r4.u64 = 1;
  ctx.lr = 0x83606458;
  sub_836051C0(ctx, g_base);
  CHECK(g_name.calls == 1 && g_name.r4 == 2 && g_name.r3 == 0x7000F000);
  ctx.r4.u64 = 1;
  ctx.lr = 0x835E668C;
  sub_836051C0(ctx, g_base);
  CHECK(g_name.calls == 2 && g_name.r4 == 1);

  // A text prompt's record: its name holder for r7 set to the swapped name with the title's assignment.
  PutName(0x10, "Button1");
  ctx = PPCContext{};
  ctx.r5.u64 = kRecord;
  ctx.r7.u64 = 0;
  sub_82679A68(ctx, g_base);
  CHECK(g_assign.calls == 1 && g_assign.r3 == kRecord + 0x10 && g_assign.r4 == kNames[2].literal);
  CHECK(g_text.calls == 1 && g_text.r5 == kRecord && g_text.r7 == 0);
  PutName(0x18, "Button2");
  ctx.r7.u64 = 1;
  sub_82679A68(ctx, g_base);
  CHECK(g_assign.calls == 2 && g_assign.r3 == kRecord + 0x18 && g_assign.r4 == kNames[1].literal);
  // Left as the title has it: a control the bindings keep, another name, no name, the other holder, another `which`.
  for (const auto& [field, name, which] : std::vector<std::tuple<uint32_t, std::string_view, uint64_t>>{
           {0x10, "Button3", 0}, {0x10, "Qte_Button1", 0}, {0x10, "", 0}, {0x18, "Button1", 0}, {0x10, "Button1", 2}}) {
    PutName(field, name);
    ctx.r7.u64 = which;
    const int before = g_assign.calls, text_before = g_text.calls;
    sub_82679A68(ctx, g_base);
    CHECK(g_assign.calls == before && g_text.calls == text_before + 1);
  }
}

}  // namespace

int main() {
  g_base = ReserveGuest();
  CHECK(g_base != nullptr);
  TableTests();
  QteTests();
  if (g_base) AbiTests();
  std::printf("farcry3_prompts_tests: %d failing checks\n", g_failures);
  return g_failures ? 1 : 0;
}
