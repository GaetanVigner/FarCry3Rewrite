// Far Cry 3's XDK library functions done by Any360's host code (any360/host/xdk_natives.h), beside the C runtime
// functions and the D3D GPU wait step that any360_bind_xdk_crt finds on its own, XAPI's fibers
// (any360_bind_xapi_fibers) and D3DDevice_CreateTexture (any360_bind_d3d_textures; CMakeLists.txt). Each binding keeps
// the function's own code as its fallback; --any360_xdk_natives=false runs the functions' own code alone. Each
// address is the function Any360's tools/native_recognise.py matches, with the same instructions, to one another
// title binds (Any360's db/xdk.json).
// The D3D state setters read the device's fields through this runtime's layout (src/d3d_layout.h, generated from
// Any360's titles/farcry3/d3d_layout.json); every field the ones below read is mapped there.
#include "any360/host/xdk_natives.h"
#include "d3d_layout.h"

[[maybe_unused]] static const bool kD3dLayoutSet =
    (::any360::host::rexglue::xdk::SetD3dLayout(farcry3_d3d::kLayout), true);

// CRT
ANY360_XDK_BIND(83611B70, CrtWcslen)    // wcslen
ANY360_XDK_BIND(8361A2E0, CrtGetExp)    // _get_exp
ANY360_XDK_BIND(83611AA0, CrtStrrchr)   // strrchr
ANY360_XDK_BIND(83610FB0, CrtStrchr)    // strchr
ANY360_XDK_BIND(8360EF50, CrtIsnan)     // _isnan
static constexpr ::any360::xdk::CrtAtan2Build kAtan2{0x83E2BF80};
ANY360_XDK_BIND_WITH(83610588, CrtAtan2, kAtan2)   // atan2
// Native only with --any360_xdk_unchecked=true.
ANY360_XDK_BIND(83611D88, CrtFloorNative)   // floor

// XAPI
ANY360_XDK_BIND(82346D00, XapiGetLastError)
ANY360_XDK_BIND(82346CB0, XapiSetLastError)

// D3D resources
ANY360_XDK_BIND(83653CD0, D3dState<::any360::host::rexglue::xdk::d3d_state::ResourceType>)
ANY360_XDK_BIND(83655798, D3dState<::any360::host::rexglue::xdk::d3d_state::FormatBlock>)
ANY360_XDK_BIND(83655630, D3dState<::any360::host::rexglue::xdk::d3d_state::TextureDimensions>)

// D3D render state setters (the fields they read: src/d3d_layout.h)
ANY360_XDK_BIND(83660020, D3dState<::any360::host::rexglue::xdk::d3d_state::ViewportEnable>)
ANY360_XDK_BIND(8365EE88, D3dState<::any360::host::rexglue::xdk::d3d_state::BlendEnable>)
ANY360_XDK_BIND(8365F218, D3dState<::any360::host::rexglue::xdk::d3d_state::SeparateAlphaBlend>)
ANY360_XDK_BIND(8365EDF0, D3dState<::any360::host::rexglue::xdk::d3d_state::CullMode>)
ANY360_XDK_BIND(8365EE50, D3dState<::any360::host::rexglue::xdk::d3d_state::AlphaTestEnable>)
ANY360_XDK_BIND(8365F310, D3dState<::any360::host::rexglue::xdk::d3d_state::AlphaFunc>)
ANY360_XDK_BIND(8365F558, D3dState<::any360::host::rexglue::xdk::d3d_state::ZWriteEnable>)
ANY360_XDK_BIND(8365EE20, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kFillMode>>)
ANY360_XDK_BIND(8365FA68, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kMultiSampleAntiAlias>>)
ANY360_XDK_BIND(836603B0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kPrimitiveResetEnable>>)
ANY360_XDK_BIND(836603E0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kPrimitiveResetIndex>>)
ANY360_XDK_BIND(83660408, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kAlphaToMaskEnable>>)
ANY360_XDK_BIND(83660438, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kAlphaToMaskOffsets>>)
ANY360_XDK_BIND(8365F588, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kZFunc>>)
ANY360_XDK_BIND(8365F600, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kTwoSidedStencilMode>>)
ANY360_XDK_BIND(8365F638, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kStencilFunc>>)
ANY360_XDK_BIND(8365F668, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kStencilFail>>)
ANY360_XDK_BIND(8365F6A0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kStencilZFail>>)
ANY360_XDK_BIND(8365F6D8, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kStencilPass>>)
ANY360_XDK_BIND(8365F708, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kCcwStencilFunc>>)
ANY360_XDK_BIND(8365F738, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kCcwStencilFail>>)
ANY360_XDK_BIND(8365F770, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kCcwStencilZFail>>)
ANY360_XDK_BIND(8365F7A8, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kCcwStencilPass>>)
ANY360_XDK_BIND(8365FCC0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kWrap0>>)
ANY360_XDK_BIND(8365FDD0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kWrap7>>)
ANY360_XDK_BIND(836605E0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kHiZControlBit2>>)
ANY360_XDK_BIND(836605B0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kHiZControlBit3>>)
ANY360_XDK_BIND(83660610, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kHiZControlBit5>>)
ANY360_XDK_BIND(83660640, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kHiZControlByte1>>)
