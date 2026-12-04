/* USA LEVEL_01.REL:0x1847D8.
 *
 * Interpolate the submitted value and scale the three input color channels.
 * The pinned route links 276 bytes for the 272-byte body, with eight
 * differing words from +0xF4. Recover the final color packing schedule.
 */
extern void func_08CD10(void *record, unsigned int color, float value);

void func_1847D8(void *record, unsigned int color, float start, float end, float t)
{
    float value = (end - start) * t + start;
    int r = (int)((float)(color & 0xFF) * t);
    int g = (int)((float)((color >> 8) & 0xFF) * t);
    int b = (int)((float)((color >> 16) & 0xFF) * t);

    func_08CD10(record, 0xFF000000U | ((unsigned int)b << 16) |
                ((unsigned int)g << 8) | (unsigned int)r, value);
}
