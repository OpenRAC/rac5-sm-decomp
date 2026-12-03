typedef struct MATRIX4 MATRIX4;

extern int g_mcptrans_current;
extern MATRIX4 *MCPTRANS_UpdateCamera__Ff(float dt);
extern MATRIX4 *MCPTRANS_SHRINK_UpdateCamera__Ff(float dt);
extern MATRIX4 *MCPTRANS_FALL_UpdateCamera__Ff(float dt);
extern MATRIX4 *MCPTRANS_DREAM_UpdateCamera__Ff(float dt);

MATRIX4 *MCP_UpdateCameraCB__FPfT014CameraSystemIDPv(float *dt, float *view, int id, void *ctx) {
    switch (g_mcptrans_current) {
    case 0:
        return MCPTRANS_DREAM_UpdateCamera__Ff(0.050000004f);
    case 3:
        return MCPTRANS_SHRINK_UpdateCamera__Ff(0.050000004f);
    case 4:
        return MCPTRANS_FALL_UpdateCamera__Ff(0.050000004f);
    default:
        return MCPTRANS_UpdateCamera__Ff(0.050000004f);
    }
}
