/* Restore the transition texture, depth and GU settings in their original order. */
extern void TexScale__Q34scee3Psp2Guff(float, float);
extern void TexFilter__Q34scee3Psp2GuQ44scee3Psp2Gu18ETextureFilterModeT1(unsigned int, unsigned int);
extern void Enable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(unsigned int);
extern void Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(unsigned int);
extern void TexFunc__Q34scee3Psp2GuQ44scee3Psp2Gu16ETextureFunctionQ44scee3Psp2Gu22ETextureColorComponent(unsigned int, unsigned int);
extern void DepthOffset__Q34scee3Psp2Gui(int);

void func_01E66F80(void)
{
    TexScale__Q34scee3Psp2Guff(1.0f, 1.0f);
    TexFilter__Q34scee3Psp2GuQ44scee3Psp2Gu18ETextureFilterModeT1(1, 1);
    Enable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(9);
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(10);
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(11);
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(12);
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(13);
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(14);
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(0);
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(1);
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(4);
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(5);
    TexFunc__Q34scee3Psp2GuQ44scee3Psp2Gu16ETextureFunctionQ44scee3Psp2Gu22ETextureColorComponent(0, 1);
    DepthOffset__Q34scee3Psp2Gui(0);
}
