/* USA boot, 0x01E81690. Adapted from the shared level implementation.
 * Local GNU replay reproduces 108 bytes with -mno-check-zero-division.
 * One zero word follows the return. The following 32 bytes stay in the baseline.
 */
void *sceGimPictureGetPalettePixels__FP13SceGimPictureii(const char *owner, int column, int frame)
{
    char *table;
    int width;
    int count;

    if (owner == 0)
        return 0;
    table = *(char **)(owner + 0x10);
    if (table == 0)
        return 0;
    width = *(unsigned short *)(table + 0x2a);
    count = *(unsigned short *)(table + 0x2e);
    if (column < 0 || column >= width)
        return 0;
    frame %= count;
    if (frame < 0)
        frame += count;
    return *(void **)(table + *(int *)(table + 0x18) + (width * frame + column) * 4);
}
