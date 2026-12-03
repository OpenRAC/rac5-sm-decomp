/* Draw the multiplayer display text for localization key 0x6DC and its icons. */
extern char *func_10F330(int key);
extern void func_11E188(void *text, int display_id, int *icon_ids);
extern int D_001B9248[4];

void func_11F938(void)
{
    func_11E188(func_10F330(0x6DC), 0x20, D_001B9248);
}
