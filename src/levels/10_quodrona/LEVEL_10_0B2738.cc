/* RAC5 role
 * Symbol: func_0B2738
 * Name: DrawTrackMapMarker
 * Kind: inferred
 * Subsystem: HUD / Map
 * Confidence: medium
 * Behavior: Draws a small square marker for a point inside a rectangle. The
 *   point is turned into two percentages of the rectangle D_00205188, each
 *   limited to 0 through 100, and the marker is drawn 4 units right and 10
 *   units below them. The horizontal axis is mirrored when option bit 4 is
 *   set. The marker takes its color from the first argument and its opacity
 *   from D_0020517C; without a rectangle nothing is drawn.
 * Evidence: LEVEL_01_0B1470 points D_00205188 at a fixed rectangle only for
 *   the two skyboard race levels 0x16 and 0x17 and at null otherwise.
 *   func_02A1C8 tests one bit of the options word, and func_0AE5F0 forwards an
 *   object index (0x53 here), a position, a size of 4 by 4 and a color with
 *   opacity in the top byte. That the rectangle is the area of a track map is
 *   inferred.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0B2738; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0B2738 */
typedef struct {
    float xmin;
    float ymin;
    float xmax;
    float ymax;
} Rect;

extern "C" {
extern Rect *D_00205188;
extern unsigned char D_0020517C;

extern int func_02A1C8(unsigned int bit);
extern void func_0AE5F0(int index, short a, short b, unsigned short c, unsigned short d, unsigned int e);

void func_0B2738(unsigned int color, float fx, float fy);
}

template <class T> inline const T &Clamp(const T &value, const T &low, const T &high)
{
    return value < low ? low : high < value ? high : value;
}

template <class T> inline void Assign(T &target, const T &value)
{
    target = value;
}

void func_0B2738(unsigned int color, float fx, float fy)
{
    if (D_00205188 != 0) {
        short x = 0;
        short y;

        if (func_02A1C8(4))
            x = (short)((D_00205188->xmax - fx) * 100.0f / (D_00205188->xmax - D_00205188->xmin));
        else
            x = (short)((fx - D_00205188->xmin) * 100.0f / (D_00205188->xmax - D_00205188->xmin));
        Assign<short>(x, Clamp<short>(x, 0, 100));
        y = (short)((fy - D_00205188->ymin) * 100.0f / (D_00205188->ymax - D_00205188->ymin));
        y = Clamp<short>(y, 0, 100);
        func_0AE5F0(0x53, x + 4, y + 10, 4, 4, (color & 0xFFFFFF) | (D_0020517C << 24));
    }
}
