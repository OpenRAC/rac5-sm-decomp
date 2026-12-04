#define FRAME_GUARD_WORD D_1A8224
#define FRAME_FIRST_GUARD_BYTE D_1A8230
#define FRAME_SECOND_GUARD_BYTE D_1A8231
#define FRAME_TIMED_UPDATE func_113010
#define FRAME_UPDATE_SECOND func_114690
#define FRAME_UPDATE_THIRD func_1159E8
#define FRAME_UPDATE_FOURTH func_115F00
#define FRAME_UPDATE_FIFTH func_116348
#define FRAME_UPDATE_SIXTH func_117DD8
#define FRAME_UPDATE_SEVENTH func_118618
#include "multiplayer_frame.h" /* sha256: a5d8ffff7419e8f42ea83d6f33e5fae80c750b970a9c2da2496ab1ce95eb8b71 */

void func_112C60(float delta_time)
{
    multiplayer_update_frame(delta_time);
}
