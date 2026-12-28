u32 D_FE_00027D14[1] = {0}; /* D_FE_00027D14 */

/* Set at the start of the front end update. */
u8 D_FE_00027E43[1] = {
#include "data_inc/D_FE_00027E43.inc"
};

/* Selects the fixed matrix instead of the camera for sound updates. */
u8 frontend_sound_matrix_override[1] = {0}; /* D_FE_00027E45 */

u16 D_FE_00027E46[1] = {0}; /* D_FE_00027E46 */

/* Counts down before dispatching the pending request. */
s32 frontend_request_delay[1] = {0}; /* D_FE_00027E48 */

/* Triggers a mode request after the delay. */
s32 frontend_request_pending[1] = {0}; /* D_FE_00027E4C */

u8 D_FE_00027E51[3] = {0}; /* D_FE_00027E51 */

/* Cleared alongside the following word. */
u32 D_FE_00027E74[1] = {0}; /* D_FE_00027E74 */

/* First word cleared alongside the preceding word. */
u32 D_FE_00027E78[3] = {
#include "data_inc/D_FE_00027E78.inc"
};

/* Numeric argument saved for the im launch option. */
s32 launch_im_value[1] = {0}; /* D_FE_00027E84 */

/* Numeric argument saved for the ig launch option. */
s32 launch_ig_value[1] = {0}; /* D_FE_00027E88 */

/* Mailbox used for blocking receive and polling. */
s32 mailbox_receive_id[1] = {0}; /* D_FE_00027E8C */

/* Numeric argument set from the command line or a mailbox message. */
s32 launch_ot_value[1] = {0}; /* D_FE_00027E90 */

u32 D_FE_00027ED0[20] = {
#include "data_inc/D_FE_00027ED0.inc"
};

u32 D_FE_00027F20[20] = {
#include "data_inc/D_FE_00027F20.inc"
};

u32 D_FE_00027F70[20] = {
#include "data_inc/D_FE_00027F70.inc"
};

u32 D_FE_00027FC0[20] = {
#include "data_inc/D_FE_00027FC0.inc"
};

u32 D_FE_00028010[20] = {
#include "data_inc/D_FE_00028010.inc"
};

u32 D_FE_00028060[20] = {
#include "data_inc/D_FE_00028060.inc"
};

u32 D_FE_000280B0[20] = {
#include "data_inc/D_FE_000280B0.inc"
};

u32 D_FE_00028100[20] = {
#include "data_inc/D_FE_00028100.inc"
};

u32 D_FE_00028150[20] = {
#include "data_inc/D_FE_00028150.inc"
};

u32 D_FE_000281A0[20] = {
#include "data_inc/D_FE_000281A0.inc"
};

u32 D_FE_000281F0[8] = {
#include "data_inc/D_FE_000281F0.inc"
};

u32 D_FE_00028210[8] = {
#include "data_inc/D_FE_00028210.inc"
};

u32 D_FE_00028230[20] = {
#include "data_inc/D_FE_00028230.inc"
};

u32 D_FE_00028280[20] = {
#include "data_inc/D_FE_00028280.inc"
};

u32 D_FE_000282D0[20] = {
#include "data_inc/D_FE_000282D0.inc"
};

u32 D_FE_00028320[20] = {
#include "data_inc/D_FE_00028320.inc"
};

u32 D_FE_00028370[20] = {
#include "data_inc/D_FE_00028370.inc"
};

u32 D_FE_000283C0[20] = {
#include "data_inc/D_FE_000283C0.inc"
};

u32 D_FE_00028410[20] = {
#include "data_inc/D_FE_00028410.inc"
};

u32 D_FE_00028460[20] = {
#include "data_inc/D_FE_00028460.inc"
};

u32 D_FE_000284B0[8] = {
#include "data_inc/D_FE_000284B0.inc"
};

u32 D_FE_000284D0[8] = {
#include "data_inc/D_FE_000284D0.inc"
};

u32 D_FE_000284F0[8] = {
#include "data_inc/D_FE_000284F0.inc"
};

u32 D_FE_00028510[20] = {
#include "data_inc/D_FE_00028510.inc"
};

u32 D_FE_00028560[20] = {
#include "data_inc/D_FE_00028560.inc"
};

u32 D_FE_000285B0[20] = {
#include "data_inc/D_FE_000285B0.inc"
};

u32 D_FE_00028600[20] = {
#include "data_inc/D_FE_00028600.inc"
};

u32 D_FE_00028650[20] = {
#include "data_inc/D_FE_00028650.inc"
};

u32 D_FE_000286A0[20] = {
#include "data_inc/D_FE_000286A0.inc"
};

u32 D_FE_000286F0[20] = {
#include "data_inc/D_FE_000286F0.inc"
};

u32 D_FE_00028740[8] = {
#include "data_inc/D_FE_00028740.inc"
};

u32 D_FE_00028760[8] = {
#include "data_inc/D_FE_00028760.inc"
};

u32 D_FE_00028780[20] = {
#include "data_inc/D_FE_00028780.inc"
};

u32 D_FE_000287D0[20] = {
#include "data_inc/D_FE_000287D0.inc"
};

u32 D_FE_00028820[20] = {
#include "data_inc/D_FE_00028820.inc"
};

u32 D_FE_00028870[20] = {
#include "data_inc/D_FE_00028870.inc"
};

u32 D_FE_000288C0[20] = {
#include "data_inc/D_FE_000288C0.inc"
};

u32 D_FE_00028910[20] = {
#include "data_inc/D_FE_00028910.inc"
};

u32 D_FE_00028960[20] = {
#include "data_inc/D_FE_00028960.inc"
};

u32 D_FE_000289B0[20] = {
#include "data_inc/D_FE_000289B0.inc"
};

u32 D_FE_00028A00[8] = {
#include "data_inc/D_FE_00028A00.inc"
};

u32 D_FE_00028A20[8] = {
#include "data_inc/D_FE_00028A20.inc"
};

u32 D_FE_00028A40[20] = {
#include "data_inc/D_FE_00028A40.inc"
};

u32 D_FE_00028A90[20] = {
#include "data_inc/D_FE_00028A90.inc"
};

u32 D_FE_00028AE0[20] = {
#include "data_inc/D_FE_00028AE0.inc"
};

u32 D_FE_00028B30[20] = {
#include "data_inc/D_FE_00028B30.inc"
};

u32 D_FE_00028B80[20] = {
#include "data_inc/D_FE_00028B80.inc"
};

u32 D_FE_00028BD0[20] = {
#include "data_inc/D_FE_00028BD0.inc"
};

u32 D_FE_00028C20[20] = {
#include "data_inc/D_FE_00028C20.inc"
};

u32 D_FE_00028C70[20] = {
#include "data_inc/D_FE_00028C70.inc"
};

u32 D_FE_00028CC0[8] = {
#include "data_inc/D_FE_00028CC0.inc"
};

u32 D_FE_00028CE0[8] = {
#include "data_inc/D_FE_00028CE0.inc"
};

u32 D_FE_00028D00[20] = {
#include "data_inc/D_FE_00028D00.inc"
};

u32 D_FE_00028D50[20] = {
#include "data_inc/D_FE_00028D50.inc"
};

u32 D_FE_00028DA0[20] = {
#include "data_inc/D_FE_00028DA0.inc"
};

u32 D_FE_00028DF0[20] = {
#include "data_inc/D_FE_00028DF0.inc"
};

u32 D_FE_00028E40[20] = {
#include "data_inc/D_FE_00028E40.inc"
};

u32 D_FE_00028E90[20] = {
#include "data_inc/D_FE_00028E90.inc"
};

u32 D_FE_00028EE0[20] = {
#include "data_inc/D_FE_00028EE0.inc"
};

u32 D_FE_00028F30[20] = {
#include "data_inc/D_FE_00028F30.inc"
};

u32 D_FE_00028F80[8] = {
#include "data_inc/D_FE_00028F80.inc"
};

u32 D_FE_00028FA0[8] = {
#include "data_inc/D_FE_00028FA0.inc"
};

u32 D_FE_00028FC0[20] = {
#include "data_inc/D_FE_00028FC0.inc"
};

u32 D_FE_00029010[20] = {
#include "data_inc/D_FE_00029010.inc"
};

u32 D_FE_00029060[20] = {
#include "data_inc/D_FE_00029060.inc"
};

u32 D_FE_000290B0[20] = {
#include "data_inc/D_FE_000290B0.inc"
};

u32 D_FE_00029100[20] = {
#include "data_inc/D_FE_00029100.inc"
};

u32 D_FE_00029150[20] = {
#include "data_inc/D_FE_00029150.inc"
};

u32 D_FE_000291A0[20] = {
#include "data_inc/D_FE_000291A0.inc"
};

u32 D_FE_000291F0[20] = {
#include "data_inc/D_FE_000291F0.inc"
};

u32 D_FE_00029240[8] = {
#include "data_inc/D_FE_00029240.inc"
};

u32 D_FE_00029260[8] = {
#include "data_inc/D_FE_00029260.inc"
};

u32 D_FE_00029280[20] = {
#include "data_inc/D_FE_00029280.inc"
};

u32 D_FE_000292D0[20] = {
#include "data_inc/D_FE_000292D0.inc"
};

u32 D_FE_00029320[20] = {
#include "data_inc/D_FE_00029320.inc"
};

u32 D_FE_00029370[20] = {
#include "data_inc/D_FE_00029370.inc"
};

u32 D_FE_000293C0[20] = {
#include "data_inc/D_FE_000293C0.inc"
};

u32 D_FE_00029410[20] = {
#include "data_inc/D_FE_00029410.inc"
};

u32 D_FE_00029460[20] = {
#include "data_inc/D_FE_00029460.inc"
};

u32 D_FE_000294B0[20] = {
#include "data_inc/D_FE_000294B0.inc"
};

u32 D_FE_00029500[8] = {
#include "data_inc/D_FE_00029500.inc"
};

u32 D_FE_00029520[8] = {
#include "data_inc/D_FE_00029520.inc"
};

u32 D_FE_00029540[8] = {
#include "data_inc/D_FE_00029540.inc"
};

u32 D_FE_00029560[20] = {
#include "data_inc/D_FE_00029560.inc"
};

u32 D_FE_000295B0[20] = {
#include "data_inc/D_FE_000295B0.inc"
};

u32 D_FE_00029600[20] = {
#include "data_inc/D_FE_00029600.inc"
};

u32 D_FE_00029650[20] = {
#include "data_inc/D_FE_00029650.inc"
};

u32 D_FE_000296A0[20] = {
#include "data_inc/D_FE_000296A0.inc"
};

u32 D_FE_000296F0[20] = {
#include "data_inc/D_FE_000296F0.inc"
};

u32 D_FE_00029740[20] = {
#include "data_inc/D_FE_00029740.inc"
};

u32 D_FE_00029790[20] = {
#include "data_inc/D_FE_00029790.inc"
};

u32 D_FE_000297E0[8] = {
#include "data_inc/D_FE_000297E0.inc"
};

u32 D_FE_00029800[8] = {
#include "data_inc/D_FE_00029800.inc"
};

u32 D_FE_00029820[20] = {
#include "data_inc/D_FE_00029820.inc"
};

u32 D_FE_00029870[20] = {
#include "data_inc/D_FE_00029870.inc"
};

u32 D_FE_000298C0[20] = {
#include "data_inc/D_FE_000298C0.inc"
};

u32 D_FE_00029910[20] = {
#include "data_inc/D_FE_00029910.inc"
};

u32 D_FE_00029960[20] = {
#include "data_inc/D_FE_00029960.inc"
};

u32 D_FE_000299B0[20] = {
#include "data_inc/D_FE_000299B0.inc"
};

u32 D_FE_00029A00[20] = {
#include "data_inc/D_FE_00029A00.inc"
};

u32 D_FE_00029A50[20] = {
#include "data_inc/D_FE_00029A50.inc"
};

u32 D_FE_00029AA0[8] = {
#include "data_inc/D_FE_00029AA0.inc"
};

u32 D_FE_00029AC0[20] = {
#include "data_inc/D_FE_00029AC0.inc"
};

u32 D_FE_00029B10[20] = {
#include "data_inc/D_FE_00029B10.inc"
};

u32 D_FE_00029B60[20] = {
#include "data_inc/D_FE_00029B60.inc"
};

u32 D_FE_00029BB0[20] = {
#include "data_inc/D_FE_00029BB0.inc"
};

u32 D_FE_00029C00[20] = {
#include "data_inc/D_FE_00029C00.inc"
};

u32 D_FE_00029C50[20] = {
#include "data_inc/D_FE_00029C50.inc"
};

u32 D_FE_00029CA0[20] = {
#include "data_inc/D_FE_00029CA0.inc"
};

u32 D_FE_00029CF0[20] = {
#include "data_inc/D_FE_00029CF0.inc"
};

u32 D_FE_00029D40[20] = {
#include "data_inc/D_FE_00029D40.inc"
};

u32 D_FE_00029D90[20] = {
#include "data_inc/D_FE_00029D90.inc"
};

u32 D_FE_00029DE0[20] = {
#include "data_inc/D_FE_00029DE0.inc"
};

u32 D_FE_00029E30[20] = {
#include "data_inc/D_FE_00029E30.inc"
};

u32 D_FE_00029E80[20] = {
#include "data_inc/D_FE_00029E80.inc"
};

u32 D_FE_00029ED0[20] = {
#include "data_inc/D_FE_00029ED0.inc"
};

u32 D_FE_00029F20[20] = {
#include "data_inc/D_FE_00029F20.inc"
};

u32 D_FE_00029F70[20] = {
#include "data_inc/D_FE_00029F70.inc"
};

u32 D_FE_00029FC0[8] = {
#include "data_inc/D_FE_00029FC0.inc"
};

u32 D_FE_00029FE0[8] = {
#include "data_inc/D_FE_00029FE0.inc"
};

u32 D_FE_0002A000[20] = {
#include "data_inc/D_FE_0002A000.inc"
};

u32 D_FE_0002A050[20] = {
#include "data_inc/D_FE_0002A050.inc"
};

u32 D_FE_0002A0A0[20] = {
#include "data_inc/D_FE_0002A0A0.inc"
};

u32 D_FE_0002A0F0[20] = {
#include "data_inc/D_FE_0002A0F0.inc"
};

u32 D_FE_0002A140[20] = {
#include "data_inc/D_FE_0002A140.inc"
};

u32 D_FE_0002A190[20] = {
#include "data_inc/D_FE_0002A190.inc"
};

u32 D_FE_0002A1E0[20] = {
#include "data_inc/D_FE_0002A1E0.inc"
};

u32 D_FE_0002A230[20] = {
#include "data_inc/D_FE_0002A230.inc"
};

u32 D_FE_0002A280[20] = {
#include "data_inc/D_FE_0002A280.inc"
};

u32 D_FE_0002A2D0[20] = {
#include "data_inc/D_FE_0002A2D0.inc"
};

u32 D_FE_0002A320[20] = {
#include "data_inc/D_FE_0002A320.inc"
};

u32 D_FE_0002A370[20] = {
#include "data_inc/D_FE_0002A370.inc"
};

u32 D_FE_0002A3C0[20] = {
#include "data_inc/D_FE_0002A3C0.inc"
};

u32 D_FE_0002A410[24] = {
#include "data_inc/D_FE_0002A410.inc"
};

u32 D_FE_0002A480[1] = {
#include "data_inc/D_FE_0002A480.inc"
};

u32 D_FE_0002A484[21] = {
#include "data_inc/D_FE_0002A484.inc"
};

u32 D_FE_0002A4D8[1] = {
#include "data_inc/D_FE_0002A4D8.inc"
};

u32 D_FE_0002A4DC[17] = {0}; /* D_FE_0002A4DC */

u32 D_FE_0002A520[1] = {
#include "data_inc/D_FE_0002A520.inc"
};

u32 D_FE_0002A524[3] = {
#include "data_inc/D_FE_0002A524.inc"
};

u32 D_FE_0002A530[1] = {
#include "data_inc/D_FE_0002A530.inc"
};

u32 D_FE_0002A534[1] = {
#include "data_inc/D_FE_0002A534.inc"
};

u32 D_FE_0002A538[1] = {
#include "data_inc/D_FE_0002A538.inc"
};

u32 D_FE_0002A53C[1] = {
#include "data_inc/D_FE_0002A53C.inc"
};

u32 D_FE_0002A540[1] = {
#include "data_inc/D_FE_0002A540.inc"
};

u32 D_FE_0002A544[1] = {
#include "data_inc/D_FE_0002A544.inc"
};

u32 D_FE_0002A548[1] = {
#include "data_inc/D_FE_0002A548.inc"
};

u32 D_FE_0002A54C[1] = {
#include "data_inc/D_FE_0002A54C.inc"
};

u32 D_FE_0002A550[1] = {
#include "data_inc/D_FE_0002A550.inc"
};

u32 D_FE_0002A554[1] = {
#include "data_inc/D_FE_0002A554.inc"
};

u32 D_FE_0002A558[8] = {
#include "data_inc/D_FE_0002A558.inc"
};

u32 D_FE_0002A578[1] = {
#include "data_inc/D_FE_0002A578.inc"
};

u32 D_FE_0002A57C[3] = {
#include "data_inc/D_FE_0002A57C.inc"
};

u32 D_FE_0002A588[1] = {
#include "data_inc/D_FE_0002A588.inc"
};

u32 D_FE_0002A58C[1] = {
#include "data_inc/D_FE_0002A58C.inc"
};

u32 D_FE_0002A590[1] = {
#include "data_inc/D_FE_0002A590.inc"
};

u32 D_FE_0002A594[1] = {
#include "data_inc/D_FE_0002A594.inc"
};

u32 D_FE_0002A598[1] = {
#include "data_inc/D_FE_0002A598.inc"
};

u32 D_FE_0002A59C[1] = {
#include "data_inc/D_FE_0002A59C.inc"
};

u32 D_FE_0002A5A0[1] = {
#include "data_inc/D_FE_0002A5A0.inc"
};

u32 D_FE_0002A5A4[1] = {
#include "data_inc/D_FE_0002A5A4.inc"
};

u32 D_FE_0002A5A8[1] = {
#include "data_inc/D_FE_0002A5A8.inc"
};

u32 D_FE_0002A5AC[1] = {
#include "data_inc/D_FE_0002A5AC.inc"
};

u32 D_FE_0002A5B0[1] = {
#include "data_inc/D_FE_0002A5B0.inc"
};

u32 D_FE_0002A5B4[7] = {
#include "data_inc/D_FE_0002A5B4.inc"
};

u32 D_FE_0002A5D0[1] = {
#include "data_inc/D_FE_0002A5D0.inc"
};

u32 D_FE_0002A5D4[3] = {
#include "data_inc/D_FE_0002A5D4.inc"
};

u32 D_FE_0002A5E0[1] = {
#include "data_inc/D_FE_0002A5E0.inc"
};

u32 D_FE_0002A5E4[1] = {
#include "data_inc/D_FE_0002A5E4.inc"
};

u32 D_FE_0002A5E8[1] = {
#include "data_inc/D_FE_0002A5E8.inc"
};

u32 D_FE_0002A5EC[1] = {
#include "data_inc/D_FE_0002A5EC.inc"
};

u32 D_FE_0002A5F0[1] = {
#include "data_inc/D_FE_0002A5F0.inc"
};

u32 D_FE_0002A5F4[1] = {
#include "data_inc/D_FE_0002A5F4.inc"
};

u32 D_FE_0002A5F8[1] = {
#include "data_inc/D_FE_0002A5F8.inc"
};

u32 D_FE_0002A5FC[1] = {
#include "data_inc/D_FE_0002A5FC.inc"
};

u32 D_FE_0002A600[1] = {
#include "data_inc/D_FE_0002A600.inc"
};

u32 D_FE_0002A604[1] = {
#include "data_inc/D_FE_0002A604.inc"
};

u32 D_FE_0002A608[8] = {
#include "data_inc/D_FE_0002A608.inc"
};

u32 D_FE_0002A628[1] = {
#include "data_inc/D_FE_0002A628.inc"
};

u32 D_FE_0002A62C[3] = {
#include "data_inc/D_FE_0002A62C.inc"
};

u32 D_FE_0002A638[1] = {
#include "data_inc/D_FE_0002A638.inc"
};

u32 D_FE_0002A63C[1] = {
#include "data_inc/D_FE_0002A63C.inc"
};

u32 D_FE_0002A640[1] = {
#include "data_inc/D_FE_0002A640.inc"
};

u32 D_FE_0002A644[1] = {
#include "data_inc/D_FE_0002A644.inc"
};

u32 D_FE_0002A648[1] = {
#include "data_inc/D_FE_0002A648.inc"
};

u32 D_FE_0002A64C[1] = {
#include "data_inc/D_FE_0002A64C.inc"
};

u32 D_FE_0002A650[1] = {
#include "data_inc/D_FE_0002A650.inc"
};

u32 D_FE_0002A654[1] = {
#include "data_inc/D_FE_0002A654.inc"
};

u32 D_FE_0002A658[1] = {
#include "data_inc/D_FE_0002A658.inc"
};

u32 D_FE_0002A65C[1] = {
#include "data_inc/D_FE_0002A65C.inc"
};

u32 D_FE_0002A660[8] = {
#include "data_inc/D_FE_0002A660.inc"
};

u32 D_FE_0002A680[1] = {
#include "data_inc/D_FE_0002A680.inc"
};

u32 D_FE_0002A684[3] = {
#include "data_inc/D_FE_0002A684.inc"
};

u32 D_FE_0002A690[1] = {
#include "data_inc/D_FE_0002A690.inc"
};

u32 D_FE_0002A694[1] = {
#include "data_inc/D_FE_0002A694.inc"
};

u32 D_FE_0002A698[1] = {
#include "data_inc/D_FE_0002A698.inc"
};

u32 D_FE_0002A69C[1] = {
#include "data_inc/D_FE_0002A69C.inc"
};

u32 D_FE_0002A6A0[1] = {
#include "data_inc/D_FE_0002A6A0.inc"
};

u32 D_FE_0002A6A4[1] = {
#include "data_inc/D_FE_0002A6A4.inc"
};

u32 D_FE_0002A6A8[1] = {
#include "data_inc/D_FE_0002A6A8.inc"
};

u32 D_FE_0002A6AC[1] = {
#include "data_inc/D_FE_0002A6AC.inc"
};

u32 D_FE_0002A6B0[1] = {
#include "data_inc/D_FE_0002A6B0.inc"
};

u32 D_FE_0002A6B4[1] = {
#include "data_inc/D_FE_0002A6B4.inc"
};

u32 D_FE_0002A6B8[8] = {
#include "data_inc/D_FE_0002A6B8.inc"
};

u32 D_FE_0002A6D8[1] = {
#include "data_inc/D_FE_0002A6D8.inc"
};

u32 D_FE_0002A6DC[3] = {
#include "data_inc/D_FE_0002A6DC.inc"
};

u32 D_FE_0002A6E8[1] = {
#include "data_inc/D_FE_0002A6E8.inc"
};

u32 D_FE_0002A6EC[1] = {
#include "data_inc/D_FE_0002A6EC.inc"
};

u32 D_FE_0002A6F0[1] = {
#include "data_inc/D_FE_0002A6F0.inc"
};

u32 D_FE_0002A6F4[1] = {
#include "data_inc/D_FE_0002A6F4.inc"
};

u32 D_FE_0002A6F8[1] = {
#include "data_inc/D_FE_0002A6F8.inc"
};

u32 D_FE_0002A6FC[1] = {
#include "data_inc/D_FE_0002A6FC.inc"
};

u32 D_FE_0002A700[1] = {
#include "data_inc/D_FE_0002A700.inc"
};

u32 D_FE_0002A704[1] = {
#include "data_inc/D_FE_0002A704.inc"
};

u32 D_FE_0002A708[1] = {
#include "data_inc/D_FE_0002A708.inc"
};

u32 D_FE_0002A70C[1] = {
#include "data_inc/D_FE_0002A70C.inc"
};

u32 D_FE_0002A710[8] = {
#include "data_inc/D_FE_0002A710.inc"
};

u32 D_FE_0002A730[1] = {
#include "data_inc/D_FE_0002A730.inc"
};

u32 D_FE_0002A734[3] = {
#include "data_inc/D_FE_0002A734.inc"
};

u32 D_FE_0002A740[1] = {
#include "data_inc/D_FE_0002A740.inc"
};

u32 D_FE_0002A744[1] = {
#include "data_inc/D_FE_0002A744.inc"
};

u32 D_FE_0002A748[1] = {
#include "data_inc/D_FE_0002A748.inc"
};

u32 D_FE_0002A74C[1] = {
#include "data_inc/D_FE_0002A74C.inc"
};

u32 D_FE_0002A750[1] = {
#include "data_inc/D_FE_0002A750.inc"
};

u32 D_FE_0002A754[1] = {
#include "data_inc/D_FE_0002A754.inc"
};

u32 D_FE_0002A758[1] = {
#include "data_inc/D_FE_0002A758.inc"
};

u32 D_FE_0002A75C[1] = {
#include "data_inc/D_FE_0002A75C.inc"
};

u32 D_FE_0002A760[1] = {
#include "data_inc/D_FE_0002A760.inc"
};

u32 D_FE_0002A764[1] = {
#include "data_inc/D_FE_0002A764.inc"
};

u32 D_FE_0002A768[1] = {
#include "data_inc/D_FE_0002A768.inc"
};

u32 D_FE_0002A76C[7] = {
#include "data_inc/D_FE_0002A76C.inc"
};

u32 D_FE_0002A788[1] = {
#include "data_inc/D_FE_0002A788.inc"
};

u32 D_FE_0002A78C[3] = {
#include "data_inc/D_FE_0002A78C.inc"
};

u32 D_FE_0002A798[1] = {
#include "data_inc/D_FE_0002A798.inc"
};

u32 D_FE_0002A79C[1] = {
#include "data_inc/D_FE_0002A79C.inc"
};

u32 D_FE_0002A7A0[1] = {
#include "data_inc/D_FE_0002A7A0.inc"
};

u32 D_FE_0002A7A4[1] = {
#include "data_inc/D_FE_0002A7A4.inc"
};

u32 D_FE_0002A7A8[1] = {
#include "data_inc/D_FE_0002A7A8.inc"
};

u32 D_FE_0002A7AC[1] = {
#include "data_inc/D_FE_0002A7AC.inc"
};

u32 D_FE_0002A7B0[1] = {
#include "data_inc/D_FE_0002A7B0.inc"
};

u32 D_FE_0002A7B4[1] = {
#include "data_inc/D_FE_0002A7B4.inc"
};

u32 D_FE_0002A7B8[1] = {
#include "data_inc/D_FE_0002A7B8.inc"
};

u32 D_FE_0002A7BC[1] = {
#include "data_inc/D_FE_0002A7BC.inc"
};

u32 D_FE_0002A7C0[8] = {
#include "data_inc/D_FE_0002A7C0.inc"
};

u32 D_FE_0002A7E0[1] = {
#include "data_inc/D_FE_0002A7E0.inc"
};

u32 D_FE_0002A7E4[3] = {
#include "data_inc/D_FE_0002A7E4.inc"
};

u32 D_FE_0002A7F0[1] = {
#include "data_inc/D_FE_0002A7F0.inc"
};

u32 D_FE_0002A7F4[1] = {
#include "data_inc/D_FE_0002A7F4.inc"
};

u32 D_FE_0002A7F8[1] = {
#include "data_inc/D_FE_0002A7F8.inc"
};

u32 D_FE_0002A7FC[1] = {
#include "data_inc/D_FE_0002A7FC.inc"
};

u32 D_FE_0002A800[1] = {
#include "data_inc/D_FE_0002A800.inc"
};

u32 D_FE_0002A804[1] = {
#include "data_inc/D_FE_0002A804.inc"
};

u32 D_FE_0002A808[1] = {
#include "data_inc/D_FE_0002A808.inc"
};

u32 D_FE_0002A80C[1] = {
#include "data_inc/D_FE_0002A80C.inc"
};

u32 D_FE_0002A810[1] = {
#include "data_inc/D_FE_0002A810.inc"
};

u32 D_FE_0002A814[1] = {
#include "data_inc/D_FE_0002A814.inc"
};

u32 D_FE_0002A818[8] = {
#include "data_inc/D_FE_0002A818.inc"
};

u32 D_FE_0002A838[1] = {
#include "data_inc/D_FE_0002A838.inc"
};

u32 D_FE_0002A83C[3] = {
#include "data_inc/D_FE_0002A83C.inc"
};

u32 D_FE_0002A848[1] = {
#include "data_inc/D_FE_0002A848.inc"
};

u32 D_FE_0002A84C[1] = {
#include "data_inc/D_FE_0002A84C.inc"
};

u32 D_FE_0002A850[1] = {
#include "data_inc/D_FE_0002A850.inc"
};

u32 D_FE_0002A854[1] = {
#include "data_inc/D_FE_0002A854.inc"
};

u32 D_FE_0002A858[1] = {
#include "data_inc/D_FE_0002A858.inc"
};

u32 D_FE_0002A85C[1] = {
#include "data_inc/D_FE_0002A85C.inc"
};

u32 D_FE_0002A860[1] = {
#include "data_inc/D_FE_0002A860.inc"
};

u32 D_FE_0002A864[1] = {
#include "data_inc/D_FE_0002A864.inc"
};

u32 D_FE_0002A868[1] = {
#include "data_inc/D_FE_0002A868.inc"
};

u32 D_FE_0002A86C[1] = {
#include "data_inc/D_FE_0002A86C.inc"
};

u32 D_FE_0002A870[8] = {
#include "data_inc/D_FE_0002A870.inc"
};

u32 D_FE_0002A890[1] = {
#include "data_inc/D_FE_0002A890.inc"
};

u32 D_FE_0002A894[3] = {
#include "data_inc/D_FE_0002A894.inc"
};

u32 D_FE_0002A8A0[1] = {
#include "data_inc/D_FE_0002A8A0.inc"
};

u32 D_FE_0002A8A4[1] = {
#include "data_inc/D_FE_0002A8A4.inc"
};

u32 D_FE_0002A8A8[1] = {
#include "data_inc/D_FE_0002A8A8.inc"
};

u32 D_FE_0002A8AC[1] = {
#include "data_inc/D_FE_0002A8AC.inc"
};

u32 D_FE_0002A8B0[1] = {
#include "data_inc/D_FE_0002A8B0.inc"
};

u32 D_FE_0002A8B4[1] = {
#include "data_inc/D_FE_0002A8B4.inc"
};

u32 D_FE_0002A8B8[1] = {
#include "data_inc/D_FE_0002A8B8.inc"
};

u32 D_FE_0002A8BC[1] = {
#include "data_inc/D_FE_0002A8BC.inc"
};

u32 D_FE_0002A8C0[1] = {
#include "data_inc/D_FE_0002A8C0.inc"
};

u32 D_FE_0002A8C4[9] = {
#include "data_inc/D_FE_0002A8C4.inc"
};

u32 D_FE_0002A8E8[1] = {
#include "data_inc/D_FE_0002A8E8.inc"
};

u32 D_FE_0002A8EC[3] = {
#include "data_inc/D_FE_0002A8EC.inc"
};

u32 D_FE_0002A8F8[1] = {
#include "data_inc/D_FE_0002A8F8.inc"
};

u32 D_FE_0002A8FC[1] = {
#include "data_inc/D_FE_0002A8FC.inc"
};

u32 D_FE_0002A900[1] = {
#include "data_inc/D_FE_0002A900.inc"
};

u32 D_FE_0002A904[1] = {
#include "data_inc/D_FE_0002A904.inc"
};

u32 D_FE_0002A908[1] = {
#include "data_inc/D_FE_0002A908.inc"
};

u32 D_FE_0002A90C[1] = {
#include "data_inc/D_FE_0002A90C.inc"
};

u32 D_FE_0002A910[1] = {
#include "data_inc/D_FE_0002A910.inc"
};

u32 D_FE_0002A914[1] = {
#include "data_inc/D_FE_0002A914.inc"
};

u32 D_FE_0002A918[10] = {
#include "data_inc/D_FE_0002A918.inc"
};

u32 D_FE_0002A940[1] = {
#include "data_inc/D_FE_0002A940.inc"
};

u32 D_FE_0002A944[3] = {
#include "data_inc/D_FE_0002A944.inc"
};

u32 D_FE_0002A950[1] = {
#include "data_inc/D_FE_0002A950.inc"
};

u32 D_FE_0002A954[17] = {0}; /* D_FE_0002A954 */

u32 D_FE_0002A998[1] = {
#include "data_inc/D_FE_0002A998.inc"
};

u32 D_FE_0002A99C[3] = {
#include "data_inc/D_FE_0002A99C.inc"
};

u32 D_FE_0002A9A8[1] = {
#include "data_inc/D_FE_0002A9A8.inc"
};

u32 D_FE_0002A9AC[1] = {
#include "data_inc/D_FE_0002A9AC.inc"
};

u32 D_FE_0002A9B0[1] = {
#include "data_inc/D_FE_0002A9B0.inc"
};

u32 D_FE_0002A9B4[1] = {
#include "data_inc/D_FE_0002A9B4.inc"
};

u32 D_FE_0002A9B8[14] = {
#include "data_inc/D_FE_0002A9B8.inc"
};

u32 D_FE_0002A9F0[1] = {
#include "data_inc/D_FE_0002A9F0.inc"
};

u32 D_FE_0002A9F4[3] = {
#include "data_inc/D_FE_0002A9F4.inc"
};

u32 D_FE_0002AA00[1] = {
#include "data_inc/D_FE_0002AA00.inc"
};

u32 D_FE_0002AA04[17] = {0}; /* D_FE_0002AA04 */

u32 D_FE_0002AA48[1] = {
#include "data_inc/D_FE_0002AA48.inc"
};

u32 D_FE_0002AA4C[3] = {
#include "data_inc/D_FE_0002AA4C.inc"
};

u32 D_FE_0002AA58[1] = {
#include "data_inc/D_FE_0002AA58.inc"
};

u32 D_FE_0002AA5C[17] = {0}; /* D_FE_0002AA5C */

u32 D_FE_0002AAA0[1] = {
#include "data_inc/D_FE_0002AAA0.inc"
};

u32 D_FE_0002AAA4[3] = {
#include "data_inc/D_FE_0002AAA4.inc"
};

u32 D_FE_0002AAB0[1] = {
#include "data_inc/D_FE_0002AAB0.inc"
};

u32 D_FE_0002AAB4[17] = {0}; /* D_FE_0002AAB4 */

u32 D_FE_0002AAF8[1] = {
#include "data_inc/D_FE_0002AAF8.inc"
};

u32 D_FE_0002AAFC[3] = {
#include "data_inc/D_FE_0002AAFC.inc"
};

u32 D_FE_0002AB08[1] = {
#include "data_inc/D_FE_0002AB08.inc"
};

u32 D_FE_0002AB0C[17] = {0}; /* D_FE_0002AB0C */

u32 D_FE_0002AB50[1] = {
#include "data_inc/D_FE_0002AB50.inc"
};

u32 D_FE_0002AB54[3] = {
#include "data_inc/D_FE_0002AB54.inc"
};

u32 D_FE_0002AB60[1] = {
#include "data_inc/D_FE_0002AB60.inc"
};

u32 D_FE_0002AB64[17] = {0}; /* D_FE_0002AB64 */

u32 D_FE_0002ABA8[1] = {
#include "data_inc/D_FE_0002ABA8.inc"
};

u32 D_FE_0002ABAC[3] = {
#include "data_inc/D_FE_0002ABAC.inc"
};

u32 D_FE_0002ABB8[1] = {
#include "data_inc/D_FE_0002ABB8.inc"
};

u32 D_FE_0002ABBC[17] = {0}; /* D_FE_0002ABBC */

u32 D_FE_0002AC00[1] = {
#include "data_inc/D_FE_0002AC00.inc"
};

u32 D_FE_0002AC04[3] = {
#include "data_inc/D_FE_0002AC04.inc"
};

u32 D_FE_0002AC10[1] = {
#include "data_inc/D_FE_0002AC10.inc"
};

u32 D_FE_0002AC14[17] = {0}; /* D_FE_0002AC14 */

u32 D_FE_0002AC58[1] = {
#include "data_inc/D_FE_0002AC58.inc"
};

u32 D_FE_0002AC5C[3] = {
#include "data_inc/D_FE_0002AC5C.inc"
};

u32 D_FE_0002AC68[1] = {
#include "data_inc/D_FE_0002AC68.inc"
};

u32 D_FE_0002AC6C[17] = {0}; /* D_FE_0002AC6C */

u32 D_FE_0002ACB0[1] = {
#include "data_inc/D_FE_0002ACB0.inc"
};

u32 D_FE_0002ACB4[3] = {
#include "data_inc/D_FE_0002ACB4.inc"
};

u32 D_FE_0002ACC0[1] = {
#include "data_inc/D_FE_0002ACC0.inc"
};

u32 D_FE_0002ACC4[17] = {0}; /* D_FE_0002ACC4 */

u16 D_FE_0002AD0A[3] = {0}; /* D_FE_0002AD0A */

u8 D_FE_0002AD21[3] = {0}; /* D_FE_0002AD21 */

u32 D_FE_0002AFCC[1] = {0}; /* D_FE_0002AFCC */

/* Matrix copied into the matrix stack during setup. */
Matrix matrix_stack_initial_value[1] = {
#include "data_inc/D_FE_0002AFD0.inc"
};

u32 D_FE_0002B174[1] = {0}; /* D_FE_0002B174 */

u32 D_FE_0002B178[1] = {
#include "data_inc/D_FE_0002B178.inc"
};

u8 D_FE_0002FDF5[3] = {0}; /* D_FE_0002FDF5 */

u8 D_FE_0002FE00[1] = {0}; /* D_FE_0002FE00 */

u16 D_FE_0002FE02[3] = {0}; /* D_FE_0002FE02 */

u32 D_FE_0003011C[1] = {0}; /* D_FE_0003011C */

u8 D_FE_00030120[1] = {0}; /* D_FE_00030120 */

u8 D_FE_00030121[1] = {0}; /* D_FE_00030121 */

u8 D_FE_00030122[1] = {0}; /* D_FE_00030122 */

u8 D_FE_00030123[1] = {0}; /* D_FE_00030123 */

u32 D_FE_00030124[1] = {0}; /* D_FE_00030124 */

u8 D_FE_00030128[1] = {
#include "data_inc/D_FE_00030128.inc"
};

u8 D_FE_00030129[3] = {0}; /* D_FE_00030129 */

u32 D_FE_0003012C[1] = {0}; /* D_FE_0003012C */

u8 D_FE_00030130[1] = {0}; /* D_FE_00030130 */

u8 D_FE_00030131[3] = {0}; /* D_FE_00030131 */

u32 D_FE_00030134[1] = {
#include "data_inc/D_FE_00030134.inc"
};

u8 D_FE_00030138[1] = {0}; /* D_FE_00030138 */

u8 D_FE_00030139[3] = {0}; /* D_FE_00030139 */

u32 D_FE_0003013C[1] = {
#include "data_inc/D_FE_0003013C.inc"
};

char D_FE_00030140[4] = {
#include "data_inc/D_FE_00030140.inc"
};

u32 D_FE_00030144[1] = {0}; /* D_FE_00030144 */

u32 D_FE_00030148[1] = {
#include "data_inc/D_FE_00030148.inc"
};

u32 D_FE_0003014C[1] = {
#include "data_inc/D_FE_0003014C.inc"
};

u32 D_FE_00030150[1] = {
#include "data_inc/D_FE_00030150.inc"
};

u32 D_FE_00030154[1] = {
#include "data_inc/D_FE_00030154.inc"
};

u32 D_FE_00030158[1] = {0}; /* D_FE_00030158 */

u8 D_FE_0003015C[1] = {0}; /* D_FE_0003015C */

u8 D_FE_0003015D[1] = {
#include "data_inc/D_FE_0003015D.inc"
};

u8 D_FE_00030261[3] = {0}; /* D_FE_00030261 */

u8 D_FE_00030269[3] = {0}; /* D_FE_00030269 */

/* Key checked before looking up message text again. */
s32 message_cached_key[1] = {0}; /* D_FE_00030418 */

/* First word caches the text address for the last key. */
u32 message_cached_text[2] = {
#include "data_inc/D_FE_0003041C.inc"
};

u32 D_FE_00030434[1] = {0}; /* D_FE_00030434 */

/* Passed to the memory card header write mode setter. */
u8 save_menu_header_only[1] = {0}; /* D_FE_0003043A */

u8 D_FE_0003043B[1] = {0}; /* D_FE_0003043B */

/* Cleared when leaving the memory card menu. */
s32 D_FE_0003043C[1] = {0}; /* D_FE_0003043C */

/* Cleared when leaving the memory card menu. */
s32 D_FE_00030440[1] = {0}; /* D_FE_00030440 */

/* Callback address used on exit after confirmation. */
u32 save_menu_confirm_callback[1] = {0}; /* D_FE_00030444 */

/* Callback address used on exit without confirmation. */
u32 save_menu_other_callback[1] = {0}; /* D_FE_00030448 */

u32 D_FE_00030450[1] = {0}; /* D_FE_00030450 */

u8 D_FE_00030455[3] = {0}; /* D_FE_00030455 */

u8 D_FE_00030491[3] = {0}; /* D_FE_00030491 */
