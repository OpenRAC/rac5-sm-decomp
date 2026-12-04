/* USA LEVEL_04.REL:0x0F4718, 48 bytes. Initialize a particle record,
 * attach its owner and set the extended-mode byte.
 * Pinned / gnu-ee-trial, -quiet -O2 -G0. All three complete placements
 * link exactly with reviewed local callees. Integrate those bindings and
 * the corresponding typed controls before the complete-module check.
 */
typedef struct {
    float v[3];
} Vec12;

typedef struct {
    float pos[3];
    float dir[3];
    int w18;
    int w1C;
    int w20;
    float f24;
    float f28;
    float f2C;
    float f30;
    int w34;
    int w38;
    unsigned char extended_mode;
} Rec;

extern Rec *func_0F4628(int kind, float *pos, float *dir, int a, int b,
                       float f0, float f1, float f2, float f3);

void func_0F4718(int kind, void *pos, Vec12 *dir, void *context,
                 unsigned int flags, float f0, float f1, float f2,
                 float f3, void *owner)
{
    Rec *record = func_0F4628(kind, pos, dir->v, (int)context,
                             (int)flags, f0, f1, f2, f3);
    record->w1C = (int)owner;
    record->extended_mode = 1;
}
