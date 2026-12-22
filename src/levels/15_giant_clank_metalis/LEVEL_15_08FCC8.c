/* RAC5 role
 * Symbol: func_08FCC8
 * Name: DrawBankItemAt
 * Kind: descriptive
 * Subsystem: HUD / Sprite bank
 * Confidence: high
 * Behavior: Draws one item of the loaded sprite bank. It looks up the record
 *   of the item and then draws a filled rectangle, follows a link to another
 *   item, or draws every colored or textured part of a shape with the given
 *   scale, rotation and tint. With bit 0 of the mode the given position
 *   replaces the one stored in the item.
 * Evidence: D_00150A8C points to the bank and D_00150A76 says that its words
 *   carry extra links. Kind 2 goes through func_08EA78 to func_08CD78, kind 3
 *   calls the function itself with bit 0 of the mode set, the others turn the
 *   factors into fixed point with eleven fraction bits and call the drawing
 *   routines func_08DE48, func_08DE60, func_08DE78 and func_08E490.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x08FCC8, LEVEL_21.REL + 0x08FCC8; 21
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x08FCC8 */
extern unsigned int D_0014BE44;
extern unsigned int D_00150A60;
extern unsigned char D_00150A76;
extern unsigned int *D_00150A8C;

extern float cosf(float angle);
extern float sinf(float angle);
extern void func_081388(unsigned int color);
extern void func_089CC8(void);
extern void func_08CD78(short x, short y, short right, short bottom, unsigned int color);
extern int func_08DE48(unsigned int *stream, unsigned int *texture, unsigned int format, unsigned int count, int x, int y, int scale_x, int scale_y,
                       int cosine, int sine, int amount);
extern int func_08DE60(unsigned int *stream, unsigned int *texture, unsigned int format, unsigned int count, int x, int y, int scale_x, int scale_y,
                       int cosine, int sine, int amount);
extern unsigned int *func_08DE78(unsigned int *stream, unsigned int count, int x, int y, int scale_x, int scale_y, int cosine, int sine, int amount);
extern unsigned int *func_08E490(unsigned int *stream, unsigned int count, int x, int y, int scale_x, int scale_y, int cosine, int sine, int amount);
extern unsigned int *func_08EA78(unsigned int *stream, int *left, int *top, int *right, int *bottom, float amount);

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

void func_08FCC8(unsigned int item, unsigned char mode, int x, int y, float scale_x, float scale_y, float angle, unsigned int color, float amount)
{
    unsigned int *stream;
    unsigned int **textures;
    unsigned int words;
    unsigned int items;
    unsigned int count;
    unsigned int kind;

    if (!(color & 0xFF000000) || item == 0xFFFFFFFF || D_00150A8C == 0)
        return;
    stream = D_00150A8C;
    stream++;
    D_00150A76 = HasLinks(stream);
    if (D_0014BE44 != 0xFFFFFFFF)
        item = D_0014BE44;
    if (!(*stream & 2))
        return;
    stream += 3;
    if (D_00150A76)
        stream++;
    words = *stream++;
    stream += words;
    if (D_00150A76)
        stream++;
    items = *stream++;
    if (item >= items)
        return;
    textures = (unsigned int **)(stream + items);
    stream = (unsigned int *)stream[item];
    if (D_00150A76)
        textures++;
    if (D_00150A76)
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

        func_08EA78(stream, &left, &top, &right, &bottom, amount);
        func_08CD78(left, top, right, bottom, color);
    } else if (kind == 3) {
        if (D_00150A76)
            stream += 2;
        if (mode & 1) {
            stream++;
        } else {
            x = Decode(*stream >> 16);
            y = Decode(*stream++);
        }
        if (D_00150A76)
            stream++;
        func_08FCC8(*stream, mode | 1, x, y, scale_x, scale_y, angle, color, amount);
    } else {
        int blend;
        int factor_x;
        int factor_y;
        int cosine;
        int sine;
        int tinted;
        int highlighted;
        unsigned int i;

        func_089CC8();
        blend = amount == 0.0f ? 0 : ToFixed(amount);
        factor_x = ToFixed(scale_x);
        factor_y = ToFixed(scale_y);
        if (angle == 0.0f)
            cosine = 0x800;
        else
            cosine = ToFixed(cosf(angle));
        sine = angle == 0.0f ? 0 : ToFixed(sinf(angle));
        if (D_00150A76)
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

            if (D_00150A76)
                stream++;
            size = *stream++;
            if (D_00150A76)
                stream++;
            part = *stream++;
            vertices = part & 0xFFFFFF;
            texture = (part >> 25) & 0x3F;
            shared = part & 0x80000000;
            special = part & 0x01000000;
            if (!shared) {
                if (D_00150A76)
                    stream++;
                if (special && highlighted)
                    func_081388(D_00150A60);
                else if (tinted)
                    func_081388(Tint(*stream, color));
                else
                    func_081388(color);
                stream++;
            }
            if (texture != 0) {
                unsigned int *data = textures[texture];
                unsigned int format;

                if (D_00150A76)
                    data++;
                format = *data++;
                if (D_00150A76)
                    data++;
                if (shared)
                    func_08DE48(stream, data, format, vertices, x, y, factor_x, factor_y, cosine, sine, blend);
                else
                    func_08DE60(stream, data, format, vertices, x, y, factor_x, factor_y, cosine, sine, blend);
                stream += size >> 2;
            } else {
                if (shared)
                    func_08DE78(stream, vertices, x, y, factor_x, factor_y, cosine, sine, blend);
                else
                    func_08E490(stream, vertices, x, y, factor_x, factor_y, cosine, sine, blend);
                stream += size >> 2;
            }
        }
    }
}
