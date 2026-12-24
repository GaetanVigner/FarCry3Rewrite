// Far Cry 3's XDK library functions done by Any360's host code (any360/host/xdk_natives.h), beside the C runtime
// functions and the D3D GPU wait step that any360_bind_xdk_crt finds on its own, XAPI's fibers
// (any360_bind_xapi_fibers) and D3DDevice_CreateTexture (any360_bind_d3d_textures; CMakeLists.txt). Each binding keeps
// the function's own code as its fallback; --any360_xdk_natives=false runs the functions' own code alone. Each
// address is the function Any360's tools/native_recognise.py matches, with the same instructions, to one another
// title binds (Any360's db/xdk.json).
// The D3D state setters read the device's fields through this runtime's layout (src/d3d_layout.h, generated from
// Any360's titles/farcry3/d3d_layout.json); every field the ones below read is mapped there.
#include "any360/host/d3d_draw.h"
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

// D3D resources' reference counts and vertex buffer unlock, the upload of the dirty shader constants of a word, the
// shaders' link (this build's arguments: r3-r6).
ANY360_D3D_BIND(83653FF8, ResourceAddRefOrOriginal)    // D3DResource_AddRef
ANY360_D3D_BIND(83654E48, ResourceReleaseOrOriginal)   // D3DResource_Release
ANY360_XDK_BIND(836541A0, D3dState<::any360::host::rexglue::xdk::d3d_state::VertexBufferUnlock>)  // D3DVertexBuffer_Unlock
ANY360_XDK_BIND_WITH(83667A38, D3dDirtyWords, farcry3_d3d::kLayout.command_cursor)   // D3D dirty words
ANY360_D3D_BIND(836686D0, LinkShadersOrOriginal)       // D3D_LinkShaders

// The function D3DResource_Release calls on a resource whose count reached 0.
extern "C" void sub_83654BA0(PPCContext& __restrict ctx, uint8_t* base);
[[maybe_unused]] static const bool kDestroyResourceSet =
    (::any360::host::rexglue::d3d_draw::g_runtime.destroy_resource = &sub_83654BA0, true);

// The self-test's cases of the D3D replacements above (any360_d3d_selftest): the title's own code and the
// replacement on generated inputs, on a copy of the device.
#include "any360/host/d3d_cases.h"
namespace {
namespace xs = ::any360::host::rexglue::xdk::d3d_state;
namespace cs = ::any360::host::rexglue::d3d::state;
using namespace ::any360::host::rexglue::d3d;
ANY360_D3D_CASE(f83653cd0, "D3DResource_GetType", __imp__sub_83653CD0, State<xs::ResourceType, cs::ResourceTypes>);
ANY360_D3D_CASE(f83655798, "D3D_GpuFormatBlock", __imp__sub_83655798, State<xs::FormatBlock, cs::FormatBlocks>);
ANY360_D3D_CASE(f83655630, "D3D_TextureDimensions", __imp__sub_83655630, State<xs::TextureDimensions, cs::TextureDimensionInputs>);
ANY360_D3D_CASE(f83660020, "D3DDevice_SetRenderState_ViewportEnable", __imp__sub_83660020, State<xs::ViewportEnable, cs::ViewportEnable>);
ANY360_D3D_CASE(f8365ee88, "D3DDevice_SetRenderState_AlphaBlendEnable", __imp__sub_8365EE88, State<xs::BlendEnable, cs::Blend>);
ANY360_D3D_CASE(f8365f218, "D3DDevice_SetRenderState_SeparateAlphaBlendEnable", __imp__sub_8365F218, State<xs::SeparateAlphaBlend, cs::Blend>);
ANY360_D3D_CASE(f8365edf0, "D3DDevice_SetRenderState_CullMode", __imp__sub_8365EDF0, State<xs::CullMode, cs::RenderStateFields>);
ANY360_D3D_CASE(f8365ee50, "D3DDevice_SetRenderState_AlphaTestEnable", __imp__sub_8365EE50, State<xs::AlphaTestEnable, cs::RenderStateFields>);
ANY360_D3D_CASE(f8365f310, "D3DDevice_SetRenderState_AlphaFunc", __imp__sub_8365F310, State<xs::AlphaFunc, cs::RenderStateFields>);
ANY360_D3D_CASE(f8365f558, "D3DDevice_SetRenderState_ZWriteEnable", __imp__sub_8365F558, State<xs::ZWriteEnable, cs::RenderStateFields>);
ANY360_D3D_CASE(f8365ee20, "D3DDevice_SetRenderState_FillMode", __imp__sub_8365EE20, State<xs::Field<::any360::xdk::d3d_fields::kFillMode>, cs::FieldInputs<::any360::xdk::d3d_fields::kFillMode>>);
ANY360_D3D_CASE(f8365fa68, "D3DDevice_SetRenderState_MultiSampleAntiAlias", __imp__sub_8365FA68, State<xs::Field<::any360::xdk::d3d_fields::kMultiSampleAntiAlias>, cs::FieldInputs<::any360::xdk::d3d_fields::kMultiSampleAntiAlias>>);
ANY360_D3D_CASE(f836603b0, "D3DDevice_SetRenderState_PrimitiveResetEnable", __imp__sub_836603B0, State<xs::Field<::any360::xdk::d3d_fields::kPrimitiveResetEnable>, cs::FieldInputs<::any360::xdk::d3d_fields::kPrimitiveResetEnable>>);
ANY360_D3D_CASE(f836603e0, "D3DDevice_SetRenderState_PrimitiveResetIndex", __imp__sub_836603E0, State<xs::Field<::any360::xdk::d3d_fields::kPrimitiveResetIndex>, cs::FieldInputs<::any360::xdk::d3d_fields::kPrimitiveResetIndex>>);
ANY360_D3D_CASE(f83660408, "D3DDevice_SetRenderState_AlphaToMaskEnable", __imp__sub_83660408, State<xs::Field<::any360::xdk::d3d_fields::kAlphaToMaskEnable>, cs::FieldInputs<::any360::xdk::d3d_fields::kAlphaToMaskEnable>>);
ANY360_D3D_CASE(f83660438, "D3DDevice_SetRenderState_AlphaToMaskOffsets", __imp__sub_83660438, State<xs::Field<::any360::xdk::d3d_fields::kAlphaToMaskOffsets>, cs::FieldInputs<::any360::xdk::d3d_fields::kAlphaToMaskOffsets>>);
ANY360_D3D_CASE(f8365f588, "D3DDevice_SetRenderState_ZFunc", __imp__sub_8365F588, State<xs::Field<::any360::xdk::d3d_fields::kZFunc>, cs::FieldInputs<::any360::xdk::d3d_fields::kZFunc>>);
ANY360_D3D_CASE(f8365f600, "D3DDevice_SetRenderState_TwoSidedStencilMode", __imp__sub_8365F600, State<xs::Field<::any360::xdk::d3d_fields::kTwoSidedStencilMode>, cs::FieldInputs<::any360::xdk::d3d_fields::kTwoSidedStencilMode>>);
ANY360_D3D_CASE(f8365f638, "D3DDevice_SetRenderState_StencilFunc", __imp__sub_8365F638, State<xs::Field<::any360::xdk::d3d_fields::kStencilFunc>, cs::FieldInputs<::any360::xdk::d3d_fields::kStencilFunc>>);
ANY360_D3D_CASE(f8365f668, "D3DDevice_SetRenderState_StencilFail", __imp__sub_8365F668, State<xs::Field<::any360::xdk::d3d_fields::kStencilFail>, cs::FieldInputs<::any360::xdk::d3d_fields::kStencilFail>>);
ANY360_D3D_CASE(f8365f6a0, "D3DDevice_SetRenderState_StencilZFail", __imp__sub_8365F6A0, State<xs::Field<::any360::xdk::d3d_fields::kStencilZFail>, cs::FieldInputs<::any360::xdk::d3d_fields::kStencilZFail>>);
ANY360_D3D_CASE(f8365f6d8, "D3DDevice_SetRenderState_StencilPass", __imp__sub_8365F6D8, State<xs::Field<::any360::xdk::d3d_fields::kStencilPass>, cs::FieldInputs<::any360::xdk::d3d_fields::kStencilPass>>);
ANY360_D3D_CASE(f8365f708, "D3DDevice_SetRenderState_CcwStencilFunc", __imp__sub_8365F708, State<xs::Field<::any360::xdk::d3d_fields::kCcwStencilFunc>, cs::FieldInputs<::any360::xdk::d3d_fields::kCcwStencilFunc>>);
ANY360_D3D_CASE(f8365f738, "D3DDevice_SetRenderState_CcwStencilFail", __imp__sub_8365F738, State<xs::Field<::any360::xdk::d3d_fields::kCcwStencilFail>, cs::FieldInputs<::any360::xdk::d3d_fields::kCcwStencilFail>>);
ANY360_D3D_CASE(f8365f770, "D3DDevice_SetRenderState_CcwStencilZFail", __imp__sub_8365F770, State<xs::Field<::any360::xdk::d3d_fields::kCcwStencilZFail>, cs::FieldInputs<::any360::xdk::d3d_fields::kCcwStencilZFail>>);
ANY360_D3D_CASE(f8365f7a8, "D3DDevice_SetRenderState_CcwStencilPass", __imp__sub_8365F7A8, State<xs::Field<::any360::xdk::d3d_fields::kCcwStencilPass>, cs::FieldInputs<::any360::xdk::d3d_fields::kCcwStencilPass>>);
ANY360_D3D_CASE(f8365fcc0, "D3DDevice_SetRenderState_Wrap0", __imp__sub_8365FCC0, State<xs::Field<::any360::xdk::d3d_fields::kWrap0>, cs::FieldInputs<::any360::xdk::d3d_fields::kWrap0>>);
ANY360_D3D_CASE(f8365fdd0, "D3DDevice_SetRenderState_Wrap7", __imp__sub_8365FDD0, State<xs::Field<::any360::xdk::d3d_fields::kWrap7>, cs::FieldInputs<::any360::xdk::d3d_fields::kWrap7>>);
ANY360_D3D_CASE(f836605e0, "D3DDevice_SetRenderState_HiZControlBit2", __imp__sub_836605E0, State<xs::Field<::any360::xdk::d3d_fields::kHiZControlBit2>, cs::FieldInputs<::any360::xdk::d3d_fields::kHiZControlBit2>>);
ANY360_D3D_CASE(f836605b0, "D3DDevice_SetRenderState_HiZControlBit3", __imp__sub_836605B0, State<xs::Field<::any360::xdk::d3d_fields::kHiZControlBit3>, cs::FieldInputs<::any360::xdk::d3d_fields::kHiZControlBit3>>);
ANY360_D3D_CASE(f83660610, "D3DDevice_SetRenderState_HiZControlBit5", __imp__sub_83660610, State<xs::Field<::any360::xdk::d3d_fields::kHiZControlBit5>, cs::FieldInputs<::any360::xdk::d3d_fields::kHiZControlBit5>>);
ANY360_D3D_CASE(f83660640, "D3DDevice_SetRenderState_HiZControlByte1", __imp__sub_83660640, State<xs::Field<::any360::xdk::d3d_fields::kHiZControlByte1>, cs::FieldInputs<::any360::xdk::d3d_fields::kHiZControlByte1>>);
ANY360_D3D_CASE(f83653ff8, "D3DResource_AddRef", __imp__sub_83653FF8, state::ResourceRefCountCase<false>);
ANY360_D3D_CASE(f83654e48, "D3DResource_Release", __imp__sub_83654E48, state::ResourceRefCountCase<true>);
ANY360_D3D_CASE(f836541a0, "D3DVertexBuffer_Unlock", __imp__sub_836541A0, State<xs::VertexBufferUnlock, cs::VertexBufferUnlocks>);
ANY360_D3D_CASE(f83667a38, "D3D dirty words (PM4)", __imp__sub_83667A38, DirtyUpload<48, true>);
ANY360_D3D_CASE(f83667a38_records, "D3D dirty words (records)", __imp__sub_83667A38, DirtyUpload<48, true, true>);
ANY360_D3D_CASE(f836686d0, "D3D_LinkShaders", __imp__sub_836686D0, state::ShaderLink);
}  // namespace
