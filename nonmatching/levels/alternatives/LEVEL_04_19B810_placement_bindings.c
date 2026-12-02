/* USA LEVEL_04.REL:0x19B810. Local exact C candidate.
 * gnu-ee-trial/gnu-ee-trial -O2 -G0. 180/180 bytes, 0 differing words at
 * each of 2 isolated placements. Use the placement-specific sound object,
 * flags, list and callee bindings in the integration review.
 */
typedef struct GDE_Sound GDE_Sound;
typedef struct SND_Positional SND_Positional;
typedef struct VEC3 { float x, y, z; } VEC3;

extern GDE_Sound *D_00221E34;
extern unsigned int D_0020D138;
extern char *D_00221E2C;

extern int SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi(
    GDE_Sound *sound, const VEC3 *pos, float volume, SND_Positional **link, unsigned int flags);

extern void func_0F6E68(unsigned int index, float *pos);
typedef struct EventList EventList;
typedef struct EventObject EventObject;

extern int func_1D5200(EventList *list, EventObject *exclude, const VEC3 *pos,
                        EventObject *owner, float reach, float amount, float amplitude,
                        const VEC3 *direction);
struct O07C670;
extern void func_07FAE8(struct O07C670 *obj, int notify);

void func_19B810(char *obj)
{
    char *parameters;
    char *g;
    unsigned int flags;

    parameters = *(char **)(obj + 0x58);
    func_0F6E68(0, (float *)(obj + 0x30));
    flags = D_0020D138;
    SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi(
        D_00221E34, (const VEC3 *)(obj + 0x30), 0.0f, 0, flags);
    g = D_00221E2C;
    func_1D5200(*(EventList **)(*(char **)(g + 0x54) + 0x20),
                *(EventObject **)(parameters + 0x38), (const VEC3 *)(obj + 0x30),
                *(EventObject **)(parameters + 0x38), 2.0f, 1.0f, 0.0f, 0);
    func_07FAE8((struct O07C670 *)obj, 1);
}
