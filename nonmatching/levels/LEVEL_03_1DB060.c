/* USA LEVEL_03.REL:0x1DB060. Retained C candidate.
 * pinned/gnu-ee-trial -O2 -G0. 420/416 bytes, 90 differing words, first at
 * +0x8. Recover the bound construction helpers, dependent loads and
 * ownership of the two live basis pointers across setup calls.
 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0xC];
    int flag_c, flag_10, flag_14;
    char pad18[0x1C];
} Record;

typedef struct {
    char pad00[4];
    Record *records;
    char pad08[0x37];
    unsigned char mode;
} Config;

typedef struct Obj {
    Vec4 x_axis;
    Vec4 y_axis;
    Vec4 z_axis;
    Vec4 pos;
    Config *config;
    unsigned char index;
    char pad45[0x1F];
    unsigned int flags;
    char pad68[0xE];
    unsigned char alpha, base_alpha;
} Obj;

typedef struct {
    int active;
    char pad04[0xA];
    unsigned char kind, far;
    Obj *owner;
    int link;
} Proxy;

typedef struct {
    char data[0x68];
} Entry;

extern Vec4 D_00244E68;
extern Entry D_0024A578[];
extern void func_1DADF8(void);
extern void func_1DAED8(Record *);
extern void func_119550(Vec4 *out, Vec4 *half_size, Vec4 *x_axis, Vec4 *y_axis, Vec4 *z_axis);
extern void func_0951A0(Entry *, Proxy *, Vec4 *, Vec4 *, unsigned int);

void func_1DB060(Obj *obj, Proxy *proxy)
{
    Vec4 low;
    Vec4 high;
    Vec4 radius;
    Vec4 center;
    Config *config;
    Record *rec;
    unsigned int flags;
    unsigned int result;
    Vec4 *axis = &obj->y_axis;
    const Vec4 *pos;

    func_1DADF8();
    func_1DAED8(&obj->config->records[obj->index]);
    obj->base_alpha = 0x40;
    obj->alpha = 0x40;
    proxy->owner = obj;
    proxy->link = 0;
    proxy->active = 0;
    proxy->kind = 2;

    func_119550(&radius, &D_00244E68, &obj->x_axis, axis, &obj->z_axis);
    pos = &obj->pos;
    center.x = pos->x + axis->x * -0.5f;
    low.x = center.x - radius.x;
    high.x = center.x + radius.x;
    center.y = pos->y + axis->y * -0.5f;
    low.y = center.y - radius.y;
    high.y = center.y + radius.y;
    center.z = pos->z + axis->z * -0.5f;
    low.z = center.z - radius.z;
    high.z = center.z + radius.z;

    config = obj->config;
    rec = &config->records[obj->index];
    flags = obj->flags;
    result = flags & 0x1420;
    result |= (rec->flag_c != 0) ? 0x81 : 1;
    if (rec->flag_10 != 0)
        result |= 0x100;
    if (rec->flag_14 != 0)
        result |= 0x200;
    if (config->mode == 1)
        result |= 0x800;
    if ((flags >> 3) & 1)
        result |= 0x400;

    proxy->far = 0;
    func_0951A0(D_0024A578, proxy, &low, &high, result);
}
