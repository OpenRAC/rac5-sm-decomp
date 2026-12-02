/* USA LEVEL_16.REL:0x11F7B0, 48-byte display callback.
 * Pinned GNU EE -O2 -G0: all 48 bytes link exactly at this placement.
 * Four other USA copies link exactly with local address bindings.
 * Review the callback table contract and the parameter order of func_11E188
 * before adding these bindings to the public resolver.
 */
extern char *func_10F330(int key);
extern void func_11E188(char *text, int display_id, int *icon_ids);
extern int D_001B9238[4];

void func_11F7B0(void)
{
    func_11E188(func_10F330(0x6DA), 0x20, D_001B9238);
}
