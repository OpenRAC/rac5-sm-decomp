/* Reserve a free positional record under the array lock. Its optional link stores the record pointer. */
typedef struct SND_Positional {
    int active;
    int f04;
    int f08;
    int f0C;
    struct SND_Positional **link;
    unsigned char rest[0x44];
} SND_Positional;

extern SND_Positional gSounds[];
extern void SND_LockPositionalArray__Fv(void);
extern void SND_UnlockPositionalArray__Fv(void);

void *SND_CreatePositionalSound__FPP14SND_Positional(void *out)
{
    SND_Positional **link = out;
    SND_Positional *sound;
    int i;

    SND_LockPositionalArray__Fv();
    for (i = 0; i < 64; i++) {
        sound = &gSounds[i];
        if (sound->active == 0) {
            sound->active = 1;
            sound->link = link;
            if (link != 0)
                *link = sound;
            SND_UnlockPositionalArray__Fv();
            return sound;
        }
    }
    SND_UnlockPositionalArray__Fv();
    return 0;
}
