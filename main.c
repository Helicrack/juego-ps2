#include <kernel.h>
#include <tamtypes.h>
#include <gsKit.h>
#include <dmaKit.h>

int main(void) {
    GSGLOBAL *gsGlobal = gsKit_init_global();
    gsGlobal->DoubleBuffering = GS_SETTING_ON;
    gsGlobal->ZBuffering = GS_SETTING_OFF;

    dmaKit_init(D_CTRL_RELE_ON, D_CTRL_MFD_OFF, D_CTRL_STS_UNSPEC,
                D_CTRL_PD_OFF, D_CTRL_TQ_ON, D_CTRL_SD_OFF);
    dmaKit_chan_init(DMA_CHANNEL_GIF);

    gsKit_init_screen(gsGlobal);
    gsKit_mode_switch(gsGlobal, GS_INIT_DI);

    float x = 280.0f, y = 200.0f, vx = 3.0f, vy = 2.0f;
    u64 fondo = GS_SETREG_RGBAQ(0x14, 0x18, 0x24, 0x80, 0x00);
    u64 cubo  = GS_SETREG_RGBAQ(0x38, 0xE8, 0x9E, 0x80, 0x00);

    while (1) {
        x += vx; y += vy;
        if (x < 40.0f || x > 560.0f) vx = -vx;
        if (y < 40.0f || y > 390.0f) vy = -vy;

        gsKit_clear(gsGlobal, fondo);
        gsKit_prim_sprite(gsGlobal, x, y, x + 36.0f, y + 36.0f, 1, cubo);
        gsKit_queue_exec(gsGlobal);
        gsKit_sync_flip(gsGlobal);
    }
    return 0;
}
