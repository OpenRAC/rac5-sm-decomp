/* USA LEVEL_05.REL at 0x0A0BF0, pinned / gnu-ee-trial.
 * Linked 932/948 bytes. 212 differing words, first at +0x0.
 * Reopen when a qualified save-frame and instruction-scheduling profile can reproduce the complete VIF packet path.
 */

typedef struct {
    unsigned int word[4];
} DLIB_GIFTAG;

typedef struct {
    char pad00[4];
    unsigned int *cur;
    unsigned int *begin;
} DLIB_DISPLIST;

typedef struct { float x, y; } Vec2;
typedef struct { float x, y, z; } Vec3;

extern char db_dlist[];
extern DLIB_GIFTAG g_cntTag[];
extern DLIB_GIFTAG D_001E5C00;
extern unsigned int *D_0028AE90;
extern int func_0A02C8(int microcode);

static __inline__ void begin_unpack(unsigned int *out, unsigned int cycle,
                                    unsigned int unpack)
{
    D_0028AE90 = out;
    *out = cycle;
    *++D_0028AE90 = 0;
    *++D_0028AE90 = 0;
    *++D_0028AE90 = unpack;
}

void func_0A0BF0(Vec3 *p0, Vec2 *uv0, Vec3 *p1, Vec2 *uv1,
             Vec3 *p3, Vec2 *uv3, Vec3 *p2, Vec2 *uv2, unsigned int color)
{
    DLIB_DISPLIST *list;
    unsigned int *out;
    float *coords;
    unsigned int rgba;

    func_0A02C8(3);
    list = *(DLIB_DISPLIST **)(db_dlist + 0x54);
    *(DLIB_GIFTAG *)list->begin = g_cntTag[0];
    out = (*(DLIB_DISPLIST **)(db_dlist + 0x54))->cur;
    rgba = (color & 0x00FFFFFF) | ((color >> 1) & 0x7F000000);
    begin_unpack(out, 0x01000404, 0x6C018000);
    out += 4;
    *(DLIB_GIFTAG *)out = D_001E5C00;
    out += 4;
    begin_unpack(out, 0x01000103, 0x68048001);
    coords = (float *)(out + 4);
    coords[0] = uv0->x;
    coords[1] = uv0->y;
    coords[2] = 1.0f;
    coords[3] = uv1->x;
    coords[5] = 1.0f;
    coords[4] = uv1->y;
    coords[6] = uv2->x;
    coords[8] = 1.0f;
    coords[7] = uv2->y;
    coords[9] = uv3->x;
    coords[11] = 1.0f;
    coords[10] = uv3->y;
    out = (unsigned int *)(coords + 12);
    begin_unpack(out, 0x01000103, 0x6E048002);
    out[7] = rgba;
    out[4] = rgba;
    out[5] = rgba;
    out[6] = rgba;
    begin_unpack(out + 8, 0, 0x6C048003);

    coords = (float *)(out + 12);
    coords[0] = p0->x;
    coords[1] = p0->y;
    coords[3] = 1.0f;
    coords[2] = p0->z;
    coords[4] = p1->x;
    coords[5] = p1->y;
    coords[7] = 1.0f;
    coords[6] = p1->z;
    coords[8] = p2->x;
    coords[9] = p2->y;
    coords[11] = 1.0f;
    coords[10] = p2->z;
    coords[12] = p3->x;
    coords[13] = p3->y;
    coords[14] = p3->z;
    coords[15] = 1.0f;

    out += 28;
    D_0028AE90 = out;
    out[0] = 0x01000404;
    *++D_0028AE90 = 0x13000000;
    *++D_0028AE90 = 0;
    *++D_0028AE90 = 0x17000000;
    ++D_0028AE90;
    (*(DLIB_DISPLIST **)(db_dlist + 0x54))->cur = out + 4;
    list = *(DLIB_DISPLIST **)(db_dlist + 0x54);
    *(unsigned short *)list->begin =
        ((char *)list->cur - (char *)list->begin) / 16 - 1;
    list->begin = list->cur;
    list->cur += 4;
}
