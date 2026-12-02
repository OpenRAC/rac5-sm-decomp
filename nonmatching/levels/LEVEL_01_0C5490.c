/* USA LEVEL_01.REL:0x0C5490, 608 bytes. Draws two passes of map markers for the active selection.
 * Pinned GCC -O2 -G0 with GNU EE as and SN ld: 608 linked bytes,
 * 106 differing words by position, first differing byte +0x0.
 * Reopen when the next source hypothesis can be tested. Verify the signed coordinate extension at the renderer boundary and separate the nested list and draw-state lifetimes.
 */

typedef struct Marker {
    unsigned short x, y;
    unsigned int texture;
    unsigned int reserved;
    int selection;
} Marker;

typedef struct MapRegion {
    int reserved_00;
    int type;
    unsigned char reserved_08[0x24];
    Marker **markers;
} MapRegion;

extern MapRegion *D_0032B5F0[];
extern unsigned int D_00200B20;
extern char D_00200B28[];
extern float D_00200B78;
extern Marker D_001F04B0;
extern int func_0A6A10(void);
extern int func_0B2AB8(char *theme);
extern void func_0C5120(short *x, short *y, float map_x, float map_y);
extern void func_0AD2E0(int texture, short x, short y, int c0, int c1, int c2, int c3,
                        float sx, float sy, float angle);

void func_0C5490(void)
{
    int selection = func_0A6A10();
    int theme = func_0B2AB8(D_00200B28);
    unsigned int region, index;

    for (region = 0; region < D_00200B20; region++) {
        for (index = 0; D_0032B5F0[region]->markers &&
                        D_0032B5F0[region]->markers[index]; index++) {
            MapRegion *map = D_0032B5F0[region];
            Marker *marker = map->markers[index];
            float angle = 0.0f;
            unsigned int texture;
            float scale;

            if (map->type == 0x3af && marker == &D_001F04B0)
                angle = 0.7853981633974483f;
            texture = marker->texture;
            if (texture && (texture < 5 || texture == 7))
                scale = D_00200B78 * 0.5f;
            else
                scale = D_00200B78;
            if (marker->selection == selection) {
                short x = 0, y = 0;
                int color;
                func_0C5120(&x, &y, (float)marker->x, (float)marker->y);
                func_0AD2E0(marker->texture, x + 1, y + 1, 0xff000000, 0xff000000,
                            0xff000000, 0xff000000, scale, scale, angle);
                color = marker->texture == 0x2d ? 0xe080ffff : theme;
                func_0AD2E0(marker->texture, x, y, color, color, color, color,
                            scale, scale, angle);
            }
        }
    }
}
