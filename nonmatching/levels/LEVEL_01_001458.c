/* USA LEVEL_01.REL:0x001458, retained 280-byte C attempt (3 December 2026); no matching credit.
 * gnu-ee-trial-divpad: 288 bytes, 57/70 equal words; every other difference
 * follows from two padding nop that this profile emits before the final
 * division, where retail has none. The pinned profile omits them but schedules
 * the body differently (31/70).
 * Division padding, blocker 09. Reopen with a profile that pads this division
 * as retail does.
 */
typedef struct {
    char pad0[0xF4];
    float f0F4;
    char pad0F8[0x100 - 0xF8];
    float f100;
    float f104;
    float f108;
} P;

extern P *D_001EF248;
extern float cosf(float x);
extern float sqrtf(float x);

void func_001458(float x)
{
    P *p = D_001EF248;
    float c;
    float s;
    float h;
    int ok = fabsf(x - p->f0F4) <= 1e-5f;

    if (!(ok & 0xFF)) {
        h = x * 0.5f;
        c = cosf(h);
        s = sqrtf(1.0f - c * c);
        if (h < 0.0f)
            s = -s;
        p->f104 = s;
        p->f100 = c;
        D_001EF248->f108 = D_001EF248->f104 / D_001EF248->f100;
    }
    D_001EF248->f0F4 = x;
}
