/* USA LEVEL_24.REL:0x09BEA8. UTIL_Draw3DTexturedQuad.
 * Pinned GNU EE links 988 of 948 bytes. The first difference is the
 * stack frame at +0x0. Reopen with a measured level compiler route for
 * the retail quadword saves and the incoming pointer lifetimes.
 */
typedef struct {
    unsigned int words[4];
} PacketTag;

typedef struct {
    float x, y;
} Vec2;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned char unknown[4];
    unsigned int *next;
    unsigned int *tag;
} DisplayList;

typedef struct {
    unsigned char unknown[0x54];
    DisplayList *list;
} DisplayBuffers;

extern char db_dlist[];
extern PacketTag g_cntTag[];
extern const PacketTag D_001C7500;
extern unsigned int *D_0026AE90;
extern int func_09B580(int microcode);

static inline void Write2(float *out, const Vec2 *uv)
{
    out[0] = uv->x;
    out[1] = uv->y;
    out[2] = 1.0f;
}

static inline void Write3(float *out, const Vec3 *position)
{
    out[0] = position->x;
    out[1] = position->y;
    out[2] = position->z;
    out[3] = 1.0f;
}

void func_09BEA8(Vec3 *v0, Vec2 *uv0, Vec3 *v1, Vec2 *uv1,
              Vec3 *v3, Vec2 *uv3, Vec3 *v2, Vec2 *uv2,
              unsigned int color)
{
    DisplayBuffers *buffers = (DisplayBuffers *)db_dlist;
    DisplayList *list;
    unsigned int *packet;
    unsigned int *vertices;

    func_09B580(3);
    *(PacketTag *)buffers->list->tag = g_cntTag[0];
    packet = buffers->list->next;
    D_0026AE90 = packet;
    *packet = 0x01000404;
    color = ((color >> 1) & 0x7F000000) | (color & 0x00FFFFFF);
    *++D_0026AE90 = 0;
    *++D_0026AE90 = 0;
    D_0026AE90[1] = 0x6C018000;
    *(PacketTag *)(packet + 4) = D_001C7500;

    D_0026AE90 = packet + 8;
    packet[8] = 0x01000103;
    *++D_0026AE90 = 0;
    *++D_0026AE90 = 0;
    D_0026AE90[1] = 0x68048001;
    Write2((float *)(packet + 12), uv0);
    Write2((float *)(packet + 15), uv1);
    Write2((float *)(packet + 18), uv2);
    Write2((float *)(packet + 21), uv3);

    vertices = packet + 24;
    D_0026AE90 = vertices;
    vertices[0] = 0x01000103;
    *++D_0026AE90 = 0;
    *++D_0026AE90 = 0;
    D_0026AE90[1] = 0x6E048002;
    vertices[7] = color;
    vertices[4] = color;
    vertices[5] = color;
    vertices[6] = color;

    D_0026AE90 = vertices + 8;
    vertices[8] = 0;
    *++D_0026AE90 = 0;
    *++D_0026AE90 = 0;
    D_0026AE90[1] = 0x6C048003;
    Write3((float *)(vertices + 12), v0);
    Write3((float *)(vertices + 16), v1);
    Write3((float *)(vertices + 20), v2);
    Write3((float *)(vertices + 24), v3);

    D_0026AE90 = vertices + 28;
    vertices[28] = 0x01000404;
    *++D_0026AE90 = 0x13000000;
    *++D_0026AE90 = 0;
    *++D_0026AE90 = 0x17000000;
    ++D_0026AE90;
    buffers->list->next = vertices + 32;
    list = buffers->list;
    *(unsigned short *)list->tag =
        (((unsigned char *)list->next - (unsigned char *)list->tag) >> 4) - 1;
    list->tag = list->next;
    list->next += 4;
}
