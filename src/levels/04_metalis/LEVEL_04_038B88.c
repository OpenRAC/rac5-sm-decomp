/* LEVEL_04:0x038B88 -- placement copy of LEVEL_01_037540.c: lazily loads a set of cached assets and darkens the scale of four more. */
typedef struct A {
    char pad[0x14];
    float scale;
} A;

extern A *D_0020DABC;
extern A *D_0020DAC0;
extern A *D_0020DAC4;
extern A *D_0020DACC;
extern A *D_0020DAD0;
extern A *D_0020DAD4;
extern A *D_0020DAD8;
extern A *D_0020DAE0[3];
extern A *D_0020DAEC;

extern struct GDE_Sound *func_1364E8(unsigned hash);

void func_038B88(void)
{
    if (!D_0020DABC)
        {
            struct GDE_Sound *resolved_sound = func_1364E8(0x1298E61B);
            D_0020DABC = (A *)resolved_sound;
        }
    if (!D_0020DAC0)
        {
            struct GDE_Sound *resolved_sound = func_1364E8(0xF4F95945);
            D_0020DAC0 = (A *)resolved_sound;
        }
    if (!D_0020DAC4)
        {
            struct GDE_Sound *resolved_sound = func_1364E8(0x090979AC);
            D_0020DAC4 = (A *)resolved_sound;
        }
    if (!D_0020DACC)
        {
            struct GDE_Sound *resolved_sound = func_1364E8(0xF5F63C3D);
            D_0020DACC = (A *)resolved_sound;
        }
    if (!D_0020DAD0)
        {
            struct GDE_Sound *resolved_sound = func_1364E8(0x5B9C5FD5);
            D_0020DAD0 = (A *)resolved_sound;
        }
    if (!D_0020DAD4)
        {
            struct GDE_Sound *resolved_sound = func_1364E8(0x4DABDBB6);
            D_0020DAD4 = (A *)resolved_sound;
        }
    if (!D_0020DAD8)
        {
            struct GDE_Sound *resolved_sound = func_1364E8(0xB84BF700);
            D_0020DAD8 = (A *)resolved_sound;
        }
    {
        struct GDE_Sound *resolved_sound = func_1364E8(0xC8DA3575);
        D_0020DAE0[0] = (A *)resolved_sound;
    }
    if (D_0020DAE0[0])
        D_0020DAE0[0]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_1364E8(0x23ED8E76);
        D_0020DAE0[1] = (A *)resolved_sound;
    }
    if (D_0020DAE0[1])
        D_0020DAE0[1]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_1364E8(0xCC2FE548);
        D_0020DAE0[2] = (A *)resolved_sound;
    }
    if (D_0020DAE0[2])
        D_0020DAE0[2]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_1364E8(0x8569B635);
        D_0020DAEC = (A *)resolved_sound;
    }
    if (D_0020DAEC)
        D_0020DAEC->scale *= 0.7f;
}
