/* RAC5 role
 * Symbol: func_09F480
 * Name: DrawTrackMapMarker
 * Kind: inferred
 * Subsystem: HUD / Map
 * Confidence: medium
 * Behavior: Draws a small square marker for a point inside a rectangle. The
 *   point is turned into two percentages of the rectangle D_0019D7C8, each
 *   limited to 0 through 100, and the marker is drawn 4 units right and 10
 *   units below them. The horizontal axis is mirrored when option bit 4 is
 *   set. The marker takes its color from the first argument and its opacity
 *   from D_0019D7BC; without a rectangle nothing is drawn.
 * Evidence: LEVEL_01_0B1470 points D_0019D7C8 at a fixed rectangle only for
 *   the two skyboard race levels 0x16 and 0x17 and at null otherwise.
 *   func_0277B8 tests one bit of the options word, and func_09B0C0 forwards an
 *   object index (0x53 here), a position, a size of 4 by 4 and a color with
 *   opacity in the top byte. That the rectangle is the area of a track map is
 *   inferred.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x09F480; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x09F480 */
typedef struct {
    float xmin;
    float ymin;
    float xmax;
    float ymax;
} Rect;

extern "C" {
extern Rect *D_0019D7C8;
extern unsigned char D_0019D7BC;

extern int func_0277B8(unsigned int bit);
extern void func_09B0C0(int index, short a, short b, unsigned short c, unsigned short d, unsigned int e);

void func_09F480(unsigned int color, float fx, float fy);
}

template <class T> inline const T &Clamp(const T &value, const T &low, const T &high)
{
    return value < low ? low : high < value ? high : value;
}

template <class T> inline void Assign(T &target, const T &value)
{
    target = value;
}

void func_09F480(unsigned int color, float fx, float fy)
{
    if (D_0019D7C8 != 0) {
        short x = 0;
        short y;

        if (func_0277B8(4))
            x = (short)((D_0019D7C8->xmax - fx) * 100.0f / (D_0019D7C8->xmax - D_0019D7C8->xmin));
        else
            x = (short)((fx - D_0019D7C8->xmin) * 100.0f / (D_0019D7C8->xmax - D_0019D7C8->xmin));
        Assign<short>(x, Clamp<short>(x, 0, 100));
        y = (short)((fy - D_0019D7C8->ymin) * 100.0f / (D_0019D7C8->ymax - D_0019D7C8->ymin));
        y = Clamp<short>(y, 0, 100);
        func_09B0C0(0x53, x + 4, y + 10, 4, 4, (color & 0xFFFFFF) | (D_0019D7BC << 24));
    }
}
