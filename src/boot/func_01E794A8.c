/* USA SCUS_976.15, 0x01E794A8, 104-byte body.
 * Sets depth, stencil, color and texture state, then invalidates the
 * texture manager state.
 */
extern void DepthMask__Q34scee3Psp2Gub(unsigned char);
extern void Enable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(unsigned int);
extern void DepthOffset__Q34scee3Psp2Gui(int);
extern void StencilFunc__Q34scee3Psp2GuQ44scee3Psp2Gu13ETestFunctionUcUc(
    unsigned int, unsigned char, unsigned char);
extern void ColorFunc__Q34scee3Psp2GuQ44scee3Psp2Gu13ETestFunctionUiUi(
    unsigned int, unsigned int, unsigned int);
extern void TexWrap__Q34scee3Psp2GuQ44scee3Psp2Gu16ETextureWrapModeT1(
    unsigned int, unsigned int);
extern void TEXMGR_Soil__Fv(void);

void func_01E794A8(int mode)
{
    DepthMask__Q34scee3Psp2Gub(0);
    Enable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(5);
    DepthOffset__Q34scee3Psp2Gui(0);
    StencilFunc__Q34scee3Psp2GuQ44scee3Psp2Gu13ETestFunctionUcUc(1, 0, 0);
    ColorFunc__Q34scee3Psp2GuQ44scee3Psp2Gu13ETestFunctionUiUi(1, ~0u, ~0u);
    TexWrap__Q34scee3Psp2GuQ44scee3Psp2Gu16ETextureWrapModeT1(0, 0);
    TEXMGR_Soil__Fv();
}
