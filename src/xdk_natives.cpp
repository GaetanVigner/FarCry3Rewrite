// Far Cry 3's XDK library functions done by Any360's host code (any360/host/xdk_natives.h), beside the C runtime
// functions and the D3D GPU wait step that any360_bind_xdk_crt finds on its own, XAPI's fibers
// (any360_bind_xapi_fibers) and D3DDevice_CreateTexture (any360_bind_d3d_textures; CMakeLists.txt). Each binding keeps
// the function's own code as its fallback; --any360_xdk_natives=false runs the functions' own code alone. Each
// address is the function Any360's tools/native_recognise.py matches, with the same instructions, to one another
// title binds (Any360's db/xdk.json).
// The D3D state setters read the device's fields through this runtime's layout (src/d3d_layout.h, generated from
// Any360's titles/farcry3/d3d_layout.json); every field the ones below read is mapped there.
#include "any360/host/d3d_draw.h"
#include "any360/host/xdk_cases.h"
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
ANY360_XDK_BIND(8361A2F8, CrtAddExp)    // _add_exp
ANY360_XDK_BIND(8361A330, CrtSptype)    // _sptype
// Native only with --any360_xdk_unchecked=true.
ANY360_XDK_BIND(83611AF8, CrtWcsstrNative)    // wcsstr
ANY360_XDK_BIND(83D48B60, CrtMemmoveSNative)  // memmove_s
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

ANY360_XDK_BIND(8365EF18, D3dState<::any360::host::rexglue::xdk::d3d_state::BlendField<::any360::xdk::D3dBlendField::kColorOperation>>)  // SetRenderState_BlendOp
ANY360_XDK_BIND(8365EFA8, D3dState<::any360::host::rexglue::xdk::d3d_state::BlendField<::any360::xdk::D3dBlendField::kColorSource>>)  // SetRenderState_SrcBlend
ANY360_XDK_BIND(8365F038, D3dState<::any360::host::rexglue::xdk::d3d_state::BlendField<::any360::xdk::D3dBlendField::kColorDestination>>)  // SetRenderState_DestBlend
ANY360_XDK_BIND(8365F0C8, D3dState<::any360::host::rexglue::xdk::d3d_state::BlendField<::any360::xdk::D3dBlendField::kAlphaOperation>>)  // SetRenderState_BlendOpAlpha
ANY360_XDK_BIND(8365F138, D3dState<::any360::host::rexglue::xdk::d3d_state::BlendField<::any360::xdk::D3dBlendField::kAlphaSource>>)  // SetRenderState_SrcBlendAlpha
ANY360_XDK_BIND(8365F1A8, D3dState<::any360::host::rexglue::xdk::d3d_state::BlendField<::any360::xdk::D3dBlendField::kAlphaDestination>>)  // SetRenderState_DestBlendAlpha
ANY360_XDK_BIND(8365F518, D3dState<::any360::host::rexglue::xdk::d3d_state::ZEnable>)  // SetRenderState_ZEnable
ANY360_XDK_BIND(8365F7D8, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kStencilRef>>)  // SetRenderState_StencilRef
ANY360_XDK_BIND(8365F7F8, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kStencilMask>>)  // SetRenderState_StencilMask
ANY360_XDK_BIND(8365F818, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kStencilWriteMask>>)  // SetRenderState_StencilWriteMask
ANY360_XDK_BIND(8365F838, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kCcwStencilRef>>)  // SetRenderState_CCW_StencilRef
ANY360_XDK_BIND(8365F858, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kCcwStencilMask>>)  // SetRenderState_CCW_StencilMask
ANY360_XDK_BIND(8365F878, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kCcwStencilWriteMask>>)  // SetRenderState_CCW_StencilWriteMask
ANY360_XDK_BIND(8365FCE0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kWrap1>>)  // SetRenderState_Wrap1
ANY360_XDK_BIND(8365FD08, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kWrap2>>)  // SetRenderState_Wrap2
ANY360_XDK_BIND(8365FD30, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kWrap3>>)  // SetRenderState_Wrap3
ANY360_XDK_BIND(8365FD58, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kWrap4>>)  // SetRenderState_Wrap4
ANY360_XDK_BIND(8365FD80, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kWrap5>>)  // SetRenderState_Wrap5
ANY360_XDK_BIND(8365FDA8, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kWrap6>>)  // SetRenderState_Wrap6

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
ANY360_D3D_CASE(f8365ef18, "D3DDevice_SetRenderState_BlendOp", __imp__sub_8365EF18, State<xs::BlendField<::any360::xdk::D3dBlendField::kColorOperation>, cs::Blend>);
ANY360_D3D_CASE(f8365efa8, "D3DDevice_SetRenderState_SrcBlend", __imp__sub_8365EFA8, State<xs::BlendField<::any360::xdk::D3dBlendField::kColorSource>, cs::Blend>);
ANY360_D3D_CASE(f8365f038, "D3DDevice_SetRenderState_DestBlend", __imp__sub_8365F038, State<xs::BlendField<::any360::xdk::D3dBlendField::kColorDestination>, cs::Blend>);
ANY360_D3D_CASE(f8365f0c8, "D3DDevice_SetRenderState_BlendOpAlpha", __imp__sub_8365F0C8, State<xs::BlendField<::any360::xdk::D3dBlendField::kAlphaOperation>, cs::Blend>);
ANY360_D3D_CASE(f8365f138, "D3DDevice_SetRenderState_SrcBlendAlpha", __imp__sub_8365F138, State<xs::BlendField<::any360::xdk::D3dBlendField::kAlphaSource>, cs::Blend>);
ANY360_D3D_CASE(f8365f1a8, "D3DDevice_SetRenderState_DestBlendAlpha", __imp__sub_8365F1A8, State<xs::BlendField<::any360::xdk::D3dBlendField::kAlphaDestination>, cs::Blend>);
ANY360_D3D_CASE(f8365f518, "D3DDevice_SetRenderState_ZEnable", __imp__sub_8365F518, State<xs::ZEnable, cs::RenderStateFields>);
ANY360_D3D_CASE(f8365f7d8, "D3DDevice_SetRenderState_StencilRef", __imp__sub_8365F7D8, State<xs::Field<::any360::xdk::d3d_fields::kStencilRef>, cs::FieldInputs<::any360::xdk::d3d_fields::kStencilRef>>);
ANY360_D3D_CASE(f8365f7f8, "D3DDevice_SetRenderState_StencilMask", __imp__sub_8365F7F8, State<xs::Field<::any360::xdk::d3d_fields::kStencilMask>, cs::FieldInputs<::any360::xdk::d3d_fields::kStencilMask>>);
ANY360_D3D_CASE(f8365f818, "D3DDevice_SetRenderState_StencilWriteMask", __imp__sub_8365F818, State<xs::Field<::any360::xdk::d3d_fields::kStencilWriteMask>, cs::FieldInputs<::any360::xdk::d3d_fields::kStencilWriteMask>>);
ANY360_D3D_CASE(f8365f838, "D3DDevice_SetRenderState_CCW_StencilRef", __imp__sub_8365F838, State<xs::Field<::any360::xdk::d3d_fields::kCcwStencilRef>, cs::FieldInputs<::any360::xdk::d3d_fields::kCcwStencilRef>>);
ANY360_D3D_CASE(f8365f858, "D3DDevice_SetRenderState_CCW_StencilMask", __imp__sub_8365F858, State<xs::Field<::any360::xdk::d3d_fields::kCcwStencilMask>, cs::FieldInputs<::any360::xdk::d3d_fields::kCcwStencilMask>>);
ANY360_D3D_CASE(f8365f878, "D3DDevice_SetRenderState_CCW_StencilWriteMask", __imp__sub_8365F878, State<xs::Field<::any360::xdk::d3d_fields::kCcwStencilWriteMask>, cs::FieldInputs<::any360::xdk::d3d_fields::kCcwStencilWriteMask>>);
ANY360_D3D_CASE(f8365fce0, "D3DDevice_SetRenderState_Wrap1", __imp__sub_8365FCE0, State<xs::Field<::any360::xdk::d3d_fields::kWrap1>, cs::FieldInputs<::any360::xdk::d3d_fields::kWrap1>>);
ANY360_D3D_CASE(f8365fd08, "D3DDevice_SetRenderState_Wrap2", __imp__sub_8365FD08, State<xs::Field<::any360::xdk::d3d_fields::kWrap2>, cs::FieldInputs<::any360::xdk::d3d_fields::kWrap2>>);
ANY360_D3D_CASE(f8365fd30, "D3DDevice_SetRenderState_Wrap3", __imp__sub_8365FD30, State<xs::Field<::any360::xdk::d3d_fields::kWrap3>, cs::FieldInputs<::any360::xdk::d3d_fields::kWrap3>>);
ANY360_D3D_CASE(f8365fd58, "D3DDevice_SetRenderState_Wrap4", __imp__sub_8365FD58, State<xs::Field<::any360::xdk::d3d_fields::kWrap4>, cs::FieldInputs<::any360::xdk::d3d_fields::kWrap4>>);
ANY360_D3D_CASE(f8365fd80, "D3DDevice_SetRenderState_Wrap5", __imp__sub_8365FD80, State<xs::Field<::any360::xdk::d3d_fields::kWrap5>, cs::FieldInputs<::any360::xdk::d3d_fields::kWrap5>>);
ANY360_D3D_CASE(f8365fda8, "D3DDevice_SetRenderState_Wrap6", __imp__sub_8365FDA8, State<xs::Field<::any360::xdk::d3d_fields::kWrap6>, cs::FieldInputs<::any360::xdk::d3d_fields::kWrap6>>);
ANY360_D3D_CASE(f8361a2f8, "_add_exp", __imp__sub_8361A2F8, CrtAddExpCase);
ANY360_D3D_CASE(f8361a330, "_sptype", __imp__sub_8361A330, CrtDoubleToR3<&::any360::xdk::CrtSptype>);
}  // namespace
