typedef struct {
    unsigned int flags;
    void *fn;
    short s08;
    char b0A;
    char b0B;
    int w0C;
} PAR_System;

struct PAR_Group;
struct PAR_UpdateAndTesselateContext;

extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
    PAR_System *, unsigned int, void *, int, int, int, int);
extern int PAR_RegisterSystem__FPC10PAR_System(const PAR_System *);
