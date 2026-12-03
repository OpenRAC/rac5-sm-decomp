/* Draw the multiplayer display text for localization key 0x6DA and its icons. */
extern char *func_10F330(int key);
extern void func_11E188(void *text, int display_id, int *icon_ids);
extern int D_001B9238[4];

void func_11F7B0(void)
{
    func_11E188(func_10F330(0x6DA), 0x20, D_001B9238);
}
