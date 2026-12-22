/* RAC5 role
 * Symbol: func_0B1620
 * Name: DrawTrackMapMarker
 * Kind: inferred
 * Subsystem: HUD / Map
 * Confidence: medium
 * Behavior: Draws a small square marker for a point inside a rectangle. The
 *   point is turned into two percentages of the rectangle D_001FC188, each
 *   limited to 0 through 100, and the marker is drawn 4 units right and 10
 *   units below them. The horizontal axis is mirrored when option bit 4 is
 *   set. The marker takes its color from the first argument and its opacity
 *   from D_001FC17C; without a rectangle nothing is drawn.
 * Evidence: LEVEL_01_0B1470 points D_001FC188 at a fixed rectangle only for
 *   the two skyboard race levels 0x16 and 0x17 and at null otherwise.
 *   func_02A3F0 tests one bit of the options word, and func_0AD4D8 forwards an
 *   object index (0x53 here), a position, a size of 4 by 4 and a color with
 *   opacity in the top byte. That the rectangle is the area of a track map is
 *   inferred.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0B1620; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0B1620 */
typedef struct {
    float xmin;
    float ymin;
    float xmax;
    float ymax;
} Rect;

extern "C" {
extern Rect *D_001FC188;
extern unsigned char D_001FC17C;

extern int func_02A3F0(unsigned int bit);
extern void func_0AD4D8(int index, short a, short b, unsigned short c, unsigned short d, unsigned int e);

void func_0B1620(unsigned int color, float fx, float fy);
}

template <class T> inline const T &Clamp(const T &value, const T &low, const T &high)
{
    return value < low ? low : high < value ? high : value;
}

template <class T> inline void Assign(T &target, const T &value)
{
    target = value;
}

void func_0B1620(unsigned int color, float fx, float fy)
{
    if (D_001FC188 != 0) {
        short x = 0;
        short y;

        if (func_02A3F0(4))
            x = (short)((D_001FC188->xmax - fx) * 100.0f / (D_001FC188->xmax - D_001FC188->xmin));
        else
            x = (short)((fx - D_001FC188->xmin) * 100.0f / (D_001FC188->xmax - D_001FC188->xmin));
        Assign<short>(x, Clamp<short>(x, 0, 100));
        y = (short)((fy - D_001FC188->ymin) * 100.0f / (D_001FC188->ymax - D_001FC188->ymin));
        y = Clamp<short>(y, 0, 100);
        func_0AD4D8(0x53, x + 4, y + 10, 4, 4, (color & 0xFFFFFF) | (D_001FC17C << 24));
    }
}
