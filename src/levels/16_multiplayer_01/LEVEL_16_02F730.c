/* LEVEL_16:0x02F730 -- placement copy of LEVEL_01_031B80.c: validates two optional checks, then tests a vector against a limit. */

struct TriggerVolume;
extern int func_0763F8(const struct TriggerVolume *volume, const float *point);
extern int func_17D7E8(void *a0, void *a1);
extern int func_013A40(void *a0, float f, int a1, int a2);

int func_02F730(unsigned char *o, float *v)
{
    float vec[4];
    int r;

    if (*(void **)(o + 0x10) != 0) {
        if (func_0763F8((const struct TriggerVolume *)(*(void **)(o + 0x10)), (const float *)v) == 0) {
            return 3;
        }
    }
    if (*(void **)(o + 0x18) != 0) {
        r = func_17D7E8(*(void **)(o + 0x18), v);
        if (r != 0) {
            return 2;
        }
    }
    vec[0] = v[0];
    vec[1] = v[1];
    vec[2] = v[2];
    vec[3] = v[3];
    if (o[0x29] == 0) {
        r = func_013A40(vec, 0.75f, 0, 1);
        if (r == 0) {
            return 1;
        }
    }
    return 0;
}
