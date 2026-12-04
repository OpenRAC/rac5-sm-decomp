/* USA LEVEL_01.REL:0x0A4080. Appends a textured triangle strip to the display list.
 *
 * Pinned GNU EE links 1320 of 1324 bytes. The first difference at +0x1c is in the save order.
 * This is the level placement of the frontend textured-rectangle body. Revisit the display-list base
 * lifetime and bind the microcode entry, primitive byte and write cursor in each module.
 */
typedef struct {
    unsigned int w[4];
} DLIB_GIFTAG;

typedef struct {
    unsigned int w[4];
} __attribute__((packed)) PackedQuadword;

typedef unsigned int Quadword __attribute__((mode(TI)));

typedef union {
    Quadword value;
    struct {
        unsigned long count : 15;
        unsigned long end : 1;
        unsigned long reserved : 30;
        unsigned long use_primitive : 1;
        unsigned long primitive : 11;
        unsigned long format : 2;
        unsigned long register_count : 4;
        unsigned long registers;
    } fields;
    PackedQuadword packet;
} GifTag;

typedef struct {
    unsigned int reserved;
    DLIB_GIFTAG *write;
    DLIB_GIFTAG *count_tag;
} DisplayList;

typedef struct {
    float s, t;
} TextureCoordinate;

typedef struct {
    float x, y, z;
} ScreenVertex;

extern char db_dlist[];
extern DLIB_GIFTAG g_cntTag[];
extern unsigned char D_001F67B1;
extern unsigned int *D_002B3408;
extern int func_0A1D08(int microcode);

static __inline__ void vif_header(unsigned int *write, unsigned int first, unsigned int last)
{
    D_002B3408 = write;
    write[0] = first;
    D_002B3408++;
    D_002B3408[0] = 0;
    D_002B3408++;
    D_002B3408[0] = 0;
    D_002B3408++;
    D_002B3408[0] = last;
}

void func_0A4080(short x, short y, short width, short height,
                 float s0, float t0, float s1, float t1,
                 unsigned int rgba, unsigned int depth)
{
    GifTag tag;
    PackedQuadword packet;
    DisplayList *list;
    DLIB_GIFTAG *write;
    TextureCoordinate *uv;
    unsigned int *color;
    ScreenVertex *vertices;

    func_0A1D08(0);
    tag.value = 0;
    tag.fields.count = 4;
    tag.fields.end = 1;
    tag.fields.use_primitive = 1;
    tag.fields.primitive = (D_001F67B1 << 6) | 0x11c;
    tag.fields.register_count = 3;
    tag.fields.registers = 0x413;

    packet = tag.packet;
    list = *(DisplayList **)(db_dlist + 0x54);
    *(PackedQuadword *)list->count_tag = *(const PackedQuadword *)&g_cntTag[0];

    write = (*(DisplayList **)(db_dlist + 0x54))->write;
    vif_header(write->w, 0x01000404, 0x6c018000);
    write++;
    *(PackedQuadword *)write++ = packet;

    vif_header(write->w, 0x01000103, 0x64048001);
    write++;
    uv = (TextureCoordinate *)write;
    uv[0].s = s0;
    uv[0].t = t0;
    uv[1].t = t0;
    uv[1].s = s1;
    uv[2].s = s0;
    uv[2].t = t1;
    uv[3].s = s1;
    uv[3].t = t1;
    write += 2;

    vif_header(write->w, 0, 0x6e048002);
    write++;
    color = write->w;
    rgba = (rgba >> 1) & 0x7f7f7f7f;
    color[0] = rgba;
    color[3] = rgba;
    color[1] = rgba;
    color[2] = rgba;
    write++;

    vif_header(write->w, 0, 0x68048003);
    write++;
    vertices = (ScreenVertex *)write;
    vertices[0].x = x;
    vertices[0].y = y;
    vertices[0].z = depth;
    vertices[1].x = x + width;
    vertices[1].y = y;
    vertices[1].z = depth;
    vertices[2].x = x;
    vertices[2].y = y + height;
    vertices[2].z = depth;
    vertices[3].x = x + width;
    vertices[3].y = y + height;
    vertices[3].z = depth;
    write += 3;

    vif_header(write->w, 0x01000404, 0x17000000);
    write++;
    D_002B3408++;

    if (((unsigned int)write & 15) == 0) {
        (*(DisplayList **)(db_dlist + 0x54))->write = write;
        list = *(DisplayList **)(db_dlist + 0x54);
        *(unsigned short *)list->count_tag = list->write - list->count_tag - 1;
        list->count_tag = list->write;
        list->write++;
    }
}
