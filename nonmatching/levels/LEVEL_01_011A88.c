/* LEVEL_01.REL:0x011A88, pinned / gnu-ee-trial.
 * Linked size is 528 bytes. Retail size is 600 bytes. The first differing word is at +0x0.
 * Verify coefficient storage and address lifetimes across the twenty expf calls.
 */
struct ResetVector {
    float x, y, z, w;
};

extern struct ResetVector D_0022BB10;
extern float D_0022BB20;
extern float D_0022BB24;
extern float D_0022BB28;
extern float D_0022BB2C;
extern float D_0022BB30;
extern float D_0022BB34;
extern float D_0022BB38;
extern float D_0022BB3C;
extern float D_0022BB40;
extern float D_0022BB44;
extern float D_0022BB48;
extern float D_0022BB4C;
extern float D_0022BB50;
extern float D_0022BB54;
extern float D_0022BB58;
extern float D_0022BB5C;
extern float D_0022BB60;
extern float D_0022BB64;
extern float D_0022BB68;
extern float D_0022BB6C;

extern float expf(float value);

void func_011A88(int slot, int command)
{
    if (command != 0xFFFF || !slot)
        return;

    D_0022BB10.x = 0.0f;
    D_0022BB10.y = 0.0f;
    D_0022BB10.z = 0.0f;
    D_0022BB10.w = 1.0f;
    D_0022BB20 = expf(-0.333333343f);
    D_0022BB24 = expf(-0.266666681f);
    D_0022BB28 = expf(-0.0500000045f);
    D_0022BB2C = expf(-0.266666681f);
    D_0022BB30 = expf(-0.266666681f);
    D_0022BB34 = expf(-1.66666675f);
    D_0022BB38 = expf(-1.16666675f);
    D_0022BB3C = expf(-2.0f);
    D_0022BB40 = expf(-1.0f);
    D_0022BB44 = expf(-0.266666681f);
    D_0022BB48 = expf(-0.5f);
    D_0022BB4C = expf(-0.166666672f);
    D_0022BB50 = expf(-0.0333333351f);
    D_0022BB54 = expf(-0.266666681f);
    D_0022BB58 = expf(-1.33333325f);
    D_0022BB5C = expf(-1.66666675f);
    D_0022BB60 = expf(-1.16666675f);
    D_0022BB64 = expf(-2.0f);
    D_0022BB68 = expf(-1.0f);
    D_0022BB6C = expf(-0.666666687f);
}
