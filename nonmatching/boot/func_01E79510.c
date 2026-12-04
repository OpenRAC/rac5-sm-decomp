/* SCUS_976.15 boot, 0x01E79510..0x01E7A064. The following word is alignment.
 * Isolated pinned GNU compile and SN link at -O2 -G0 emit 2736 of 2900 bytes.
 * The first difference is +0x00 at frame setup (144 versus 272 bytes).
 * This is a field-level display-list reconstruction. The reference tag's wide
 * store, packet upper words and active-list aliasing require a packet trace.
 * Reopen with a verified 128-bit tag representation and that trace.
 */
typedef struct {
    unsigned int material;
    unsigned short field04;
    unsigned char verticesPerPrimitive;
    unsigned char matrixSelector;
    unsigned short field08;
    unsigned short vertexCount;
    unsigned char *vertices;
    void *matrixPacket;
} DrawRenderMesh;

typedef struct {
    unsigned int word[4];
} QWdata;

typedef struct {
    unsigned int field00;
    unsigned int *cur;
    unsigned int *begin;
} DLIB_DISPLIST;

typedef struct {
    unsigned char field00[0x54];
    DLIB_DISPLIST *pDlist;
} tDbDlist;

typedef char DrawRenderMeshStride[sizeof(DrawRenderMesh) == 20 ? 1 : -1];

extern tDbDlist db_dlist;
extern QWdata g_cntTag;
extern QWdata scissor_giftag_textured_unfogged;
extern unsigned char g_DRAW_Do2D;
extern unsigned char g_DRAW_Do3D;
extern unsigned int *D_01F67E38;
extern QWdata **D_01F69558;
extern const unsigned long D_01F1E7F8[];
extern const int D_01F1E838[][2];
extern const unsigned int D_01F1E880[];

extern void dlib_displist_add_call__FP13DLIB_DISPLISTP6QWdata(DLIB_DISPLIST *list, QWdata *packet);
extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(int *list);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(int *list);
extern void dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(DLIB_DISPLIST *list,
                                                              unsigned long data, unsigned long reg);
extern void dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai(DLIB_DISPLIST *list, int code,
                                                         QWdata *data, int count);
extern void dlib_displist_set_texture_state__FP13DLIB_DISPLISTiUlUlUlUl(
    void *list, int mode, unsigned long first, unsigned long second, unsigned long third, unsigned long fourth);
extern void SYSTEM_UpdateMatricies__Fv(void);
extern void SYSTEM_SetAlphaTestMode__FbUcUi(int enable, int mode, unsigned int ref);
extern void SYSTEM_SetDepthWrite__Fb(int enable);
extern void SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(int code);
extern void TEXMGR_SetCurrent__FUi(unsigned int texture);

static __inline__ void closeAndOpenTag(DLIB_DISPLIST *list, int count)
{
    *(unsigned short *)list->begin = count;
    list->begin = list->cur;
    list->cur += 4;
}

static __inline__ void appendFence(DLIB_DISPLIST *list)
{
    unsigned int *packet;

    *(QWdata *)list->begin = g_cntTag;
    packet = list->cur;
    packet[3] = 0x13000000;
    packet[0] = 0;
    packet[1] = 0;
    packet[2] = 0;
    list->cur += 4;
    closeAndOpenTag(list, 1);
}

static __inline__ void appendVifHeader(unsigned int *words, unsigned int code)
{
    D_01F67E38 = words;
    words[0] = 0x01000404;
    *++D_01F67E38 = 0;
    *++D_01F67E38 = 0;
    *++D_01F67E38 = code;
}

static __inline__ void appendVertices(DLIB_DISPLIST *list, unsigned long tag, int registers,
                                      unsigned char *vertices, unsigned int count)
{
    unsigned int quadwords = 3 * count;
    unsigned int *packet = list->cur;

    *(QWdata *)list->begin = g_cntTag;
    appendVifHeader(packet, 0x6c018000);
    packet[4] = tag;
    packet[5] = tag >> 32;
    packet[6] = registers;
    packet[7] = registers >> 31;
    appendVifHeader(packet + 8, 0x6c008001 | (quadwords << 16));
    db_dlist.pDlist->cur = packet + 12;
    closeAndOpenTag(list, (list->cur - list->begin) / 4 - 1);

    packet = list->begin;
    packet[0] = 0x30000000 | quadwords;
    packet[1] = (unsigned int)vertices;
    packet[2] = 0;
    packet[3] = 0;
    list->begin = list->cur;
    list->cur += 4;

    *(QWdata *)list->begin = g_cntTag;
    packet = list->cur;
    appendVifHeader(packet, 0x17000000);
    ++D_01F67E38;
    list->cur = packet + 4;
    closeAndOpenTag(list, (list->cur - list->begin) / 4 - 1);
}

void func_01E79510(DrawRenderMesh *begin, DrawRenderMesh *end)
{
    DLIB_DISPLIST *list = db_dlist.pDlist;
    unsigned int lastMaterial = 0x07ff3040;
    unsigned int matrix = 0;
    int textureEnabled = 1;
    int blending = 1;
    DrawRenderMesh *mesh;

    appendFence(list);
    dlib_displist_add_call__FP13DLIB_DISPLISTP6QWdata(db_dlist.pDlist, D_01F69558[14]);
    SYSTEM_UpdateMatricies__Fv();

    for (mesh = begin; mesh != end; mesh++) {
        unsigned int material = mesh->material;
        unsigned int changed = material ^ lastMaterial;
        unsigned int format, primitive, blend, missing, parts, part;
        unsigned int vertexOffset, remaining;
        int batch, mode2D, smooth, textured, registers, alternate;

        if ((material & 0xc00) == 0x800)
            continue;
        format = (material >> 2) & 15u;
        blend = (material >> 6) & 15u;
        batch = blend < 8;
        parts = mesh->vertexCount / mesh->verticesPerPrimitive;
        missing = matrix & ~mesh->matrixSelector;
        if (missing) {
            matrix = 0;
            appendFence(db_dlist.pDlist);
            dlib_displist_add_call__FP13DLIB_DISPLISTP6QWdata(db_dlist.pDlist, D_01F69558[missing - 1]);
            appendFence(db_dlist.pDlist);
            SYSTEM_UpdateMatricies__Fv();
        }
        if (mesh->matrixSelector) {
            matrix = mesh->matrixSelector;
            appendFence(db_dlist.pDlist);
            dlib_displist_add_call__FP13DLIB_DISPLISTP6QWdata(db_dlist.pDlist, mesh->matrixPacket);
            appendFence(db_dlist.pDlist);
            SYSTEM_UpdateMatricies__Fv();
        }

        dlib_displist_direct_begin__FP13DLIB_DISPLIST((int *)list);
        if (changed & 0x3c0) {
            blending = blend != 0;
            if (blending)
                dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(list,
                    D_01F1E7F8[D_01F1E838[blend][0]], 0x42);
        }
        if (changed & 0x4000)
            dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(list,
                (0xfe00UL << 23) | ((unsigned long)((material >> 14) & 1) << 15), 0x3b);
        if (changed & 0x1000) {
            unsigned int clamp = (material >> 12) & 1;
            dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(list, clamp | (clamp << 2), 8);
        }
        dlib_displist_direct_end__FP13DLIB_DISPLIST((int *)list);
        if (changed & 0x2000)
            SYSTEM_SetAlphaTestMode__FbUcUi((material >> 13) & 1, 0, 6);
        appendFence(list);
        if (changed & 0x8000)
            SYSTEM_SetDepthWrite__Fb((material >> 15) & 1);
        if (changed & 0x07ff0000) {
            unsigned int texture = (material >> 16) & 0x7ff;

            textureEnabled = texture != 0x7fc;
            if (texture != 0x7fc && texture != 0x7fd)
                TEXMGR_SetCurrent__FUi(texture);
        }

        mode2D = format < 3;
        if (mode2D) {
            registers = 0x413;
            SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(11);
            if (!g_DRAW_Do2D)
                continue;
        } else {
            registers = 0x412;
            SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(12);
            dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai(list, 3, &scissor_giftag_textured_unfogged, 1);
            if (!g_DRAW_Do3D)
                continue;
        }

        primitive = D_01F1E880[material & 3];
        smooth = format != 3 && format != 5 && format != 7;
        textured = format != 2 && format != 9;
        remaining = mesh->vertexCount;
        vertexOffset = 0;
        alternate = 0;
        part = 0;
        for (;;) {
            unsigned int attributes;

            if (!batch || primitive == 5)
                remaining = mesh->verticesPerPrimitive;
            attributes = primitive | (smooth << 3) | ((textureEnabled && textured) << 4) |
                         (blending << 6) | (mode2D << 8);
            while (remaining != 0) {
                unsigned int count = remaining < 41 ? remaining : 40;
                unsigned long tag = (3UL << 60) | (1UL << 46) | (0x8000u | (count & 0x7fff)) |
                                    ((unsigned long)(attributes & 0x7ff) << 47);

                appendVertices(list, tag, registers, mesh->vertices + 48 * vertexOffset, count);
                remaining += 2 - count;
                vertexOffset += count - 2;
                if (remaining <= 3)
                    remaining = 0;
            }
            appendFence(list);

            if (!batch) {
                if (++part >= parts)
                    break;
                alternate = !alternate;
                vertexOffset += mesh->verticesPerPrimitive;
                blending = 1;
                dlib_displist_direct_begin__FP13DLIB_DISPLIST((int *)list);
                dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(list,
                    D_01F1E7F8[D_01F1E838[blend][alternate]], 0x42);
                dlib_displist_direct_end__FP13DLIB_DISPLIST((int *)list);
            } else {
                if (primitive != 5 || ++part >= parts)
                    break;
                vertexOffset += 2;
            }
        }
        lastMaterial = material;
    }

    appendFence(list);
    dlib_displist_set_texture_state__FP13DLIB_DISPLISTiUlUlUlUl(list, 1, 0, 1, 0x44, 0xfe00UL << 23);
    SYSTEM_SetDepthWrite__Fb(1);
}
