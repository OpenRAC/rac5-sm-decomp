/* LEVEL_16:0x112998 -- placement copy of LEVEL_17_111F10.c: finds the nearer of two candidate objects in the XZ plane. */
typedef struct Obj { char pad0[0x30]; float x; float y; float z; } Obj;
extern void *func_112CE8(int index);
extern int func_0383A8(Obj *o);

Obj *func_112998(float *pos, float *outDist)
{
    Obj *best = 0;
    Obj *o;
    unsigned int i;
    float bestDist = 10000.0f;
    float dx, dz, d;
    for (i = 0; i < 2; i++) {
        o = func_112CE8(i);
        if (o != 0 && func_0383A8(o) == 0) {
            dx = o->x - pos[0];
            dz = o->z - pos[2];
            d = dx * dx + dz * dz;
            if (d < bestDist) {
                bestDist = d;
                best = o;
            }
        }
    }
    if (best != 0 && outDist != 0)
        *outDist = bestDist;
    return best;
}
