/* RAC5 role
 * Symbol: func_01E91EA8
 * Name: StoreLoadedBank
 * Kind: descriptive
 * Subsystem: Sound / Banks
 * Confidence: high
 * Behavior: Callback for the end of a sound bank load. Stores the loaded
 *   bank, or 0 after a failure, at the address that was passed as the user
 *   data of the load request.
 * Evidence: The loader
 *   SND_FixupSoundSignaturesIOP__FPUiPvPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADERb
 *   gives this address to snd_BankLoadFromIOP_CB together with the address of
 *   its result variable. The bank handle format is unknown.
 * Scope: SCUS_976.15, BOOT 0x01E91EA8, one placement
 */

/* USA boot 0x01E91EA8, 16 bytes. */
void func_01E91EA8(int bank, long data)
{
    *(int *)(int)data = bank;
}
