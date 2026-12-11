/* USA LEVEL_01:1A51B8, 484-byte candidate; measured 11 December 2026.
 * Profile pinned, assembler gnu-ee-trial; options: default. Compiled 476
 * bytes, 61 of 121 words; first difference +0x58. No matching credit.
 * Remaining issue: blocker 09 mixed padding. Of the three inlined row
 * rescales, retail pads only the middle division (two nops after a load);
 * the first and third follow the square root with no padding. The divpad
 * routes pad all three (500 bytes, 30 of 121 words).
 * Reopen when a padding rule for blocker 09 is qualified.
 */
extern float sqrtf(float x);

static __inline__ void Scale2(float *v)
{
    float len, inv;

    len = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    if (len < 2.3841858e-07f) {
        return;
    }
    inv = 2.0f / sqrtf(len);
    v[0] = v[0] * inv;
    v[1] = v[1] * inv;
    v[2] = v[2] * inv;
}

void func_1A51B8(char *obj)
{
    Scale2((float *)(obj + 0x20));
    Scale2((float *)obj);
    Scale2((float *)(obj + 0x10));
}
