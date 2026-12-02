/* USA LEVEL_01.REL:0x085F08. Sets up a static mesh and submits selected DMA packets.
 *
 * GNU EE trial with division padding links 1536 of 1576 bytes. The first difference at +0x04 is in the save order.
 * Revisit the live mesh, display-list and scale-factor values across the mesh lookup and microcode calls.
 * The named imports are present and several call offsets still differ.
 */
typedef struct {
    float rows[4][4];
} Matrix4;

typedef struct {
    unsigned int words[4];
} DLIB_GIFTAG;

typedef unsigned int Quadword __attribute__((mode(TI)));

typedef union {
    float rgba[4];
    Quadword quadword;
} DrawColor;

typedef struct {
    unsigned int reserved;
    DLIB_GIFTAG *write;
    DLIB_GIFTAG *count_tag;
} DisplayList;

typedef struct {
    unsigned short reserved;
    unsigned short bytes;
    DLIB_GIFTAG *data;
    char unknown[0x10];
} MeshPacket;

typedef struct {
    unsigned short selector;
    unsigned short packet_count;
    MeshPacket *packets;
    char unknown[8];
} MeshPart;

typedef struct {
    unsigned short material;
    unsigned short part_count;
    MeshPart *parts;
} MeshGroup;

typedef struct {
    unsigned char bytes[0xf8];
} Material;

typedef struct {
    char unknown_00[4];
    unsigned int type;
    char unknown_08[4];
    Material *materials;
    char unknown_10[0xc];
    struct MeshGeometry *geometry;
} Mesh;

typedef struct MeshGeometry {
    char unknown_00[4];
    float scale;
    char unknown_08[8];
    unsigned int group_count;
    MeshGroup *groups;
} MeshGeometry;

extern char db_dlist[];
extern DLIB_GIFTAG g_cntTag[];
extern Matrix4 D_00217DC0;
extern DrawColor D_0020FD40;
extern unsigned char D_001F689C;
extern float D_001F635C;

extern void func_08CD00(unsigned int rgba);
extern void *func_085290(unsigned int index);
extern int func_0A1D08(int microcode);
extern void func_0A0908(int state);
extern void func_0A0928(unsigned int state);
extern void func_125128(Matrix4 *out, const Matrix4 *left, const Matrix4 *right);
extern void func_0A0A80(int state, int value);
extern void func_0A0A88(int state, int value);
extern void func_0A0A90(int state, int value);
extern void func_0A0BA8(int a, int b, int c);
extern void func_0A0BC8(int a, int b, int c, int d, int e);
extern void func_0A0AA0(float s, float t);
extern void func_0A0B78(float s, float t);
extern void func_0A0AC0(void);
extern void func_0A1C30(void);
extern int func_0941B0(Material *material, unsigned int pass, unsigned int stage, unsigned int options);

extern void dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(void *list, unsigned long state);
extern void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int mode);
extern void LoadMatrix__Q34scee3Psp3GumPC14ScePspFMatrix4(const Matrix4 *matrix);
extern void UpdateMatrix__Q34scee3Psp3Gumv(void);
extern void *memset(void *dst, int value, unsigned int size);
extern void dlib_displist_add_ref__FP13DLIB_DISPLISTP6QWdatai(void *list, void *data, int count);

static __inline__ DisplayList *active_list(void)
{
    return *(DisplayList **)(db_dlist + 0x54);
}

static __inline__ void add_parameter(unsigned int command, const DrawColor *value)
{
    DisplayList *list = active_list();
    *list->count_tag = g_cntTag[0];
    *(Quadword *)list->write = 0;
    list->write[0].words[3] = command;
    *(Quadword *)&list->write[1] = value->quadword;
    *(unsigned short *)list->count_tag = 2;
    list->count_tag = list->write + 2;
    list->write += 3;
}

void func_085F08(Matrix4 *matrix, unsigned int mesh_index,
                 unsigned int rgba, unsigned int part_mask)
{
    Mesh *mesh;
    MeshGeometry *geometry;
    Matrix4 scale, model;
    DrawColor zero, color;
    unsigned int i, j, k;

    func_08CD00(rgba);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(active_list(), 0x44);
    if (mesh_index == 0xffffffff)
        return;
    mesh = func_085290(mesh_index);
    func_0A1D08(5);
    if (mesh == 0 || mesh->type != 0x10000000)
        return;

    D_001F689C = 1;
    func_0A0908(8);
    geometry = mesh->geometry;
    scale = D_00217DC0;
    scale.rows[2][2] = geometry->scale;
    scale.rows[0][0] = geometry->scale;
    scale.rows[1][1] = geometry->scale;
    func_125128(&model, &scale, matrix);

    D_001F635C = model.rows[0][0];
    MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(2);
    LoadMatrix__Q34scee3Psp3GumPC14ScePspFMatrix4(&model);
    UpdateMatrix__Q34scee3Psp3Gumv();

    func_0A0A80(1, 1);
    func_0A0A88(0, 1);
    func_0A0A90(0, 0);
    func_0A0908(9);
    func_0A0908(4);
    func_0A0908(0);
    func_0A0BA8(6, 15, 255);
    func_0A0BC8(0, 2, 3, 0, 0);
    func_0A0908(1);
    func_0A0AA0(1.0f, 1.0f);
    func_0A0B78(0.0f, 0.0f);
    func_0A0AC0();

    memset(&zero, 0, sizeof(zero));
    color = D_0020FD40;
    color.rgba[0] = (float)(rgba & 0xff) / 255.0f;
    color.rgba[1] = (float)((rgba >> 8) & 0xff) / 255.0f;
    color.rgba[2] = (float)((rgba >> 16) & 0xff) / 255.0f;
    color.rgba[3] = (float)((rgba >> 24) & 0xff) / 255.0f;

    add_parameter(0x6c010019, &zero);
    add_parameter(0x6c01001a, &zero);
    add_parameter(0x6c01001b, &color);
    func_0A1C30();

    for (i = 0; i < geometry->group_count; i++) {
        MeshGroup *group = &geometry->groups[i];
        func_0941B0(&mesh->materials[group->material], 0, 1, 0);
        for (j = 0; j < group->part_count; j++) {
            MeshPart *part = &group->parts[j];
            if ((part_mask & (1u << (part->selector & 31))) == 0)
                continue;
            for (k = 0; k < part->packet_count; k++) {
                MeshPacket *packet = &part->packets[k];
                dlib_displist_add_ref__FP13DLIB_DISPLISTP6QWdatai(
                    active_list(), packet->data, packet->bytes >> 4);
            }
        }
    }
    func_0A0928(4);
    func_0A0928(9);
    D_001F689C = 0;
}
