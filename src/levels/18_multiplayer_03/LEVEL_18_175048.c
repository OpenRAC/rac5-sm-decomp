/* LEVEL_18:0x175048 -- placement copy of LEVEL_16_171EC0.c: clears a slot word, calls a helper for a new value and returns whether the slot holds a nonzero value. */

extern void *func_111648(void *a0, int a1);
struct TriggerVolume;
extern int func_075B30(const struct TriggerVolume *volume, const float *point);

int func_175048(char *a0)
{
    void **s1;
    char *s2;
    char *s0;

    s1 = *(void ***)(a0 + 0x58);
    s2 = *(char **)(a0 + 0x54);
    *s1 = 0;
    s0 = (char *)func_111648(a0 + 0x30, 0);
    if (s0 != 0) {
        if (func_075B30((const struct TriggerVolume *)(*(void **)s2), (const float *)(s0 + 0x30)) != 0) {
            *s1 = s0;
        }
    }
    return *s1 != 0;
}
