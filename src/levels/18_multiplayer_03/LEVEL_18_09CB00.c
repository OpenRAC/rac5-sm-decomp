/* RAC5 role
 * Symbol: func_09CB00
 * Name: DrawBankItemAt
 * Kind: descriptive
 * Subsystem: HUD / Sprite bank
 * Confidence: high
 * Behavior: Draws one item of the loaded sprite bank. It looks up the record
 *   of the item and then draws a filled rectangle, follows a link to another
 *   item, or draws every colored or textured part of a shape with the given
 *   scale, rotation and tint. With bit 0 of the mode the given position
 *   replaces the one stored in the item.
 * Evidence: D_001AB24C points to the bank and D_001AB236 says that its words
 *   carry extra links. Kind 2 goes through func_09B8B0 to func_099BB0, kind 3
 *   calls the function itself with bit 0 of the mode set, the others turn the
 *   factors into fixed point with eleven fraction bits and call the drawing
 *   routines func_09AC80, func_09AC98, func_09ACB0 and func_09B2C8.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x09CB00; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x09CB00 */
extern unsigned int D_001A6604;
extern unsigned int D_001AB220;
extern unsigned char D_001AB236;
extern unsigned int *D_001AB24C;

extern float cosf(float angle);
extern float sinf(float angle);
extern void func_08ED00(unsigned int color);
extern void func_096B00(void);
extern void func_099BB0(short x, short y, short right, short bottom, unsigned int color);
extern int func_09AC80(unsigned int *stream, unsigned int *texture, unsigned int format, unsigned int count, int x, int y, int scale_x, int scale_y,
                       int cosine, int sine, int amount);
extern int func_09AC98(unsigned int *stream, unsigned int *texture, unsigned int format, unsigned int count, int x, int y, int scale_x, int scale_y,
                       int cosine, int sine, int amount);
extern unsigned int *func_09ACB0(unsigned int *stream, unsigned int count, int x, int y, int scale_x, int scale_y, int cosine, int sine, int amount);
extern unsigned int *func_09B2C8(unsigned int *stream, unsigned int count, int x, int y, int scale_x, int scale_y, int cosine, int sine, int amount);
extern unsigned int *func_09B8B0(unsigned int *stream, int *left, int *top, int *right, int *bottom, float amount);

/* A coordinate is a signed 12-bit number. */
static __inline__ int Decode(unsigned int value)
{
    int low = value & 0xFFF;

    return value & 0x800 ? low | 0xFFFFF000 : low;
}

/* Factors have eleven fraction bits. */
static __inline__ int ToFixed(float value)
{
    int whole;

    if (value == 1.0f)
        return 0x800;
    if (value == 0.0f)
        return 0;
    whole = (int)value;
    return (int)((value - (float)whole) * 2047.0f) | whole << 11;
}

static __inline__ int HasLinks(const unsigned int *stream)
{
    return *stream & 1;
}

static __inline__ unsigned int Tint(unsigned int base, unsigned int color)
{
    unsigned int a = (base >> 24) * ((color >> 24) + 1) >> 8;
    unsigned int b = ((base >> 16) & 0xFF) * (((color >> 16) & 0xFF) + 1) >> 8;
    unsigned int g = ((base >> 8) & 0xFF) * (((color >> 8) & 0xFF) + 1) >> 8;
    unsigned int r = (base & 0xFF) * ((color & 0xFF) + 1) >> 8;

    return a << 24 | b << 16 | g << 8 | r;
}

void func_09CB00(unsigned int item, unsigned char mode, int x, int y, float scale_x, float scale_y, float angle, unsigned int color, float amount)
{
    unsigned int *stream;
    unsigned int **textures;
    unsigned int words;
    unsigned int items;
    unsigned int count;
    unsigned int kind;

    if (!(color & 0xFF000000) || item == 0xFFFFFFFF || D_001AB24C == 0)
        return;
    stream = D_001AB24C;
    stream++;
    D_001AB236 = HasLinks(stream);
    if (D_001A6604 != 0xFFFFFFFF)
        item = D_001A6604;
    if (!(*stream & 2))
        return;
    stream += 3;
    if (D_001AB236)
        stream++;
    words = *stream++;
    stream += words;
    if (D_001AB236)
        stream++;
    items = *stream++;
    if (item >= items)
        return;
    textures = (unsigned int **)(stream + items);
    stream = (unsigned int *)stream[item];
    if (D_001AB236)
        textures++;
    if (D_001AB236)
        stream++;
    count = *stream++;
    kind = count >> 29;
    if (!(count & 0x10000000))
        return;
    count &= 0x0FFFFFFF;
    if (kind == 2) {
        int left = 0;
        int top = 0;
        int right = 0;
        int bottom = 0;

        func_09B8B0(stream, &left, &top, &right, &bottom, amount);
        func_099BB0(left, top, right, bottom, color);
    } else if (kind == 3) {
        if (D_001AB236)
            stream += 2;
        if (mode & 1) {
            stream++;
        } else {
            x = Decode(*stream >> 16);
            y = Decode(*stream++);
        }
        if (D_001AB236)
            stream++;
        func_09CB00(*stream, mode | 1, x, y, scale_x, scale_y, angle, color, amount);
    } else {
        int blend;
        int factor_x;
        int factor_y;
        int cosine;
        int sine;
        int tinted;
        int highlighted;
        unsigned int i;

        func_096B00();
        blend = amount == 0.0f ? 0 : ToFixed(amount);
        factor_x = ToFixed(scale_x);
        factor_y = ToFixed(scale_y);
        if (angle == 0.0f)
            cosine = 0x800;
        else
            cosine = ToFixed(cosf(angle));
        sine = angle == 0.0f ? 0 : ToFixed(sinf(angle));
        if (D_001AB236)
            stream++;
        if (mode & 1) {
            stream++;
        } else {
            x = Decode(*stream >> 16);
            y = Decode(*stream++);
        }
        tinted = !(mode & 2);
        highlighted = mode & 4;
        for (i = 0; i < count; i++) {
            unsigned int size;
            unsigned int part;
            unsigned int texture;
            unsigned int vertices;
            unsigned int shared;
            unsigned int special;

            if (D_001AB236)
                stream++;
            size = *stream++;
            if (D_001AB236)
                stream++;
            part = *stream++;
            vertices = part & 0xFFFFFF;
            texture = (part >> 25) & 0x3F;
            shared = part & 0x80000000;
            special = part & 0x01000000;
            if (!shared) {
                if (D_001AB236)
                    stream++;
                if (special && highlighted)
                    func_08ED00(D_001AB220);
                else if (tinted)
                    func_08ED00(Tint(*stream, color));
                else
                    func_08ED00(color);
                stream++;
            }
            if (texture != 0) {
                unsigned int *data = textures[texture];
                unsigned int format;

                if (D_001AB236)
                    data++;
                format = *data++;
                if (D_001AB236)
                    data++;
                if (shared)
                    func_09AC80(stream, data, format, vertices, x, y, factor_x, factor_y, cosine, sine, blend);
                else
                    func_09AC98(stream, data, format, vertices, x, y, factor_x, factor_y, cosine, sine, blend);
                stream += size >> 2;
            } else {
                if (shared)
                    func_09ACB0(stream, vertices, x, y, factor_x, factor_y, cosine, sine, blend);
                else
                    func_09B2C8(stream, vertices, x, y, factor_x, factor_y, cosine, sine, blend);
                stream += size >> 2;
            }
        }
    }
}
