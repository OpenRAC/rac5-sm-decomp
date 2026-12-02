/* USA FRONTEND.REL [0x010470, 0x010C9C).
 * Pinned GCC links 2116 of 2092 bytes.
 * The first differing word starts at +0x8.
 * Recover the record cursor and texture argument lifetimes across the renderer dispatch calls.
 */
typedef unsigned int u32;

extern u32 *D_0002FE1C;
extern unsigned char D_0002FE01;
extern u32 D_0002B1C4;
extern u32 D_0002FDE0;

extern void func_00FAC0(const u32 *entry, int *left, int *top, int *right,
                         int *bottom, float scale);
extern void func_00E4A8(short left, short top, short right, short bottom, u32 color);
extern void func_00C050(void);
extern void func_005E60(u32 color);
extern int func_00EE90(const u32 *commands, const u32 *texture, u32 texture_header,
                       u32 count, int x, int y, u32 scale_x, u32 scale_y,
                       u32 cosine, u32 sine, u32 scale);
extern int func_00EEA8(const u32 *commands, const u32 *texture, u32 texture_header,
                       u32 count, int x, int y, u32 scale_x, u32 scale_y,
                       u32 cosine, u32 sine, u32 scale);
extern void func_00EEC0(const u32 *commands, u32 count, int x, int y,
                        u32 scale_x, u32 scale_y, u32 cosine, u32 sine, u32 scale);
extern void func_00F4D8(const u32 *commands, u32 count, int x, int y,
                        u32 scale_x, u32 scale_y, u32 cosine, u32 sine, u32 scale);
extern float cosf(float angle);
extern float sinf(float angle);

static inline int signed_coordinate(u32 value)
{
    value &= 0xFFF;
    if (value & 0x800)
        value |= 0xFFFFF000;
    return (int)value;
}

static inline u32 fixed_scale(float value)
{
    int whole;

    if (value == 1.0f)
        return 0x800;
    if (value == 0.0f)
        return 0;

    whole = (int)value;
    return ((u32)whole << 11) | (u32)(int)((value - (float)whole) * 2047.0f);
}

extern void func_010CA0(u32 index, unsigned char mode, int x, int y,
                         float scale_x, float scale_y, float angle, u32 color, float scale);

void func_010470(u32 index, unsigned char mode, int x, int y,
                 float scale_x, float scale_y, float angle, u32 color, float scale)
{
    const u32 *entry;
    const u32 *const *texture_addresses;
    u32 flags;
    u32 count;
    u32 header;
    u32 kind;
    u32 xy;
    u32 transform_scale;
    u32 transform_x;
    u32 transform_y;
    u32 cosine;
    u32 sine;
    u32 i;

    if ((color & 0xFF000000) == 0 || index == 0xFFFFFFFF || D_0002FE1C == 0)
        return;

    entry = D_0002FE1C + 1;
    flags = *entry;
    D_0002FE01 = flags & 1;
    if (D_0002B1C4 != 0xFFFFFFFF)
        index = D_0002B1C4;
    if (!(flags & 2))
        return;

    entry += 3 + (D_0002FE01 != 0);
    count = *entry++;
    entry += count + (D_0002FE01 != 0);
    count = *entry++;
    if (index >= count)
        return;

    texture_addresses = (const u32 *const *)(entry + count + (D_0002FE01 != 0));
    entry = (const u32 *)entry[index];
    entry += (D_0002FE01 != 0);
    header = *entry++;
    if (!(header & 0x10000000))
        return;

    kind = header >> 29;
    count = header & 0x0FFFFFFF;
    if (kind == 2) {
        int left = 0;
        int top = 0;
        int right = 0;
        int bottom = 0;

        func_00FAC0(entry, &left, &top, &right, &bottom, scale);
        func_00E4A8((u32)left + x, (u32)top + y,
                     (u32)right + x, (u32)bottom + y, color);
        return;
    }

    if (kind == 3) {
        if (D_0002FE01)
            entry += 2;
        xy = *entry++;
        x = (u32)x + signed_coordinate(xy >> 16);
        y = (u32)y + signed_coordinate(xy);
        entry += (D_0002FE01 != 0);
        func_010CA0(*entry, mode | 1, x, y, scale_x, scale_y, angle, color, scale);
        return;
    }

    func_00C050();
    transform_scale = fixed_scale(scale);
    transform_x = fixed_scale(scale_x);
    transform_y = fixed_scale(scale_y);
    cosine = angle == 0.0f ? 0x800 : fixed_scale(cosf(angle));
    sine = angle == 0.0f ? 0 : fixed_scale(sinf(angle));

    entry += (D_0002FE01 != 0);
    xy = *entry++;
    x = (u32)x + signed_coordinate(xy >> 16);
    y = (u32)y + signed_coordinate(xy);

    for (i = 0; i < count; ++i) {
        u32 bytes;
        u32 part;
        u32 texture_index;
        u32 elements;
        int expanded = (D_0002FE01 != 0);

        entry += expanded;
        bytes = *entry++;
        entry += expanded;
        part = *entry++;
        texture_index = (part >> 25) & 0x3F;
        elements = part & 0xFFFFFF;
        if (!(part & 0x80000000)) {
            entry += expanded;
            if (part & 0x01000000) {
                if (mode & 4)
                    func_005E60(D_0002FDE0);
            } else if (mode & 2) {
                func_005E60(color);
            } else {
                u32 base = *entry;
                u32 alpha = ((base >> 24) * ((color >> 24) + 1)) >> 8;
                u32 blue = (((base >> 16) & 0xFF) * (((color >> 16) & 0xFF) + 1)) >> 8;
                u32 green = (((base >> 8) & 0xFF) * (((color >> 8) & 0xFF) + 1)) >> 8;
                u32 red = ((base & 0xFF) * ((color & 0xFF) + 1)) >> 8;

                func_005E60((alpha << 24) | (blue << 16) | (green << 8) | red);
            }
            ++entry;
        }

        if (texture_index) {
            const u32 *texture = texture_addresses[texture_index];
            u32 texture_header;

            expanded = (D_0002FE01 != 0);
            texture += expanded;
            texture_header = *texture++;
            texture += expanded;
            if (part & 0x80000000) {
                func_00EE90(entry, texture, texture_header, elements, x, y,
                            transform_x, transform_y, cosine, sine, transform_scale);
            } else {
                func_00EEA8(entry, texture, texture_header, elements, x, y,
                            transform_x, transform_y, cosine, sine, transform_scale);
            }
        } else if (part & 0x80000000) {
            func_00EEC0(entry, elements, x, y, transform_x, transform_y,
                        cosine, sine, transform_scale);
        } else {
            func_00F4D8(entry, elements, x, y, transform_x, transform_y,
                        cosine, sine, transform_scale);
        }
        entry += bytes >> 2;
    }
}
