/* Made by port/tools/translate.py from match/: change that, not this. */
#include "game.h"
#include "english.h"
#include "movie.h"
#include "main.h"

/* 06026000 */
u32 movie_movie_main(void)
{
    movie_play_movie();
    return 0;
}

/* 06026024 */
u32 movie_play_movie(void)
{
    const u32 fp = guest_sp -= 24u;
    u32 p_ = 0;
    s32 stream_ = 0, movie_ = 0, going_ = 0, playing_ = 0;
    s16 ending_ = 0, shown_ = 0, volume_ = 0;
    u32 t1, t2, t3, t4, t5;
    zero(fp + 0u, 12u);
    w32s((fp + 0u), (u32)(-255));
    w32s((fp + 4u), (u32)(-255));
    w32s((fp + 8u), (u32)(-255));
    zero(fp + 12u, 12u);
    w32s((fp + 12u), (u32)0);
    w32s((fp + 16u), (u32)0);
    w32s((fp + 20u), (u32)0);
    for ((p_ = 0x06030B30u); (((u32)p_) < ((u32)0x060A2548u)); (t1 = (u32)p_, (p_ = ((u32)p_ + 1u)), (u32)t1))
    {
        w8u((u32)p_, (u32)0);
    }
    w8s(0x060FFC12u, (u32)1);
    library(0x0601CB58u, (1), (u32)((u32)0));
    library(0x0601CB58u, (1), (u32)((u32)0x06026440u));
    slInitSynch();
    library(0x0601D10Eu, (0));
    (s32)library(0x0601CB68u, (1), (u32)((u32)0));
    (s32)main_clear_color_offset_fades();
    (s32)main_start_color_offset_fade((u32)0, (u32)64, (u32)256, (u32)(fp + 12u), (u32)(fp + 12u));
    (s32)main_color_fade_task();
    slSynch();
    movie_init_movie_files();
    if (r32s(0x060A14ECu))
    {
        movie_init_cinepak();
        (stream_ = (s32)movie_open_movie((u32)0x06030A04u));
        if (stream_)
        {
            library(0x0601D104u, (0));
            slSynch();
            (movie_ = (s32)movie_create_movie((u32)stream_));
            if (movie_)
            {
                CPK_Start((u32)movie_);
                (volume_ = 14);
                (s32)SND_SetTlVl((u32)volume_);
                (ending_ = 0);
                (shown_ = 0);
                (going_ = 1);
                (playing_ = going_);
                while (1)
                {
                    if (playing_)
                    {
                        CPK_Task((u32)movie_);
                        if ((((s32)CPK_IsDispTime((u32)movie_)) == 1))
                        {
                            DMA_ScuMemCopy((u32)633405440, (u32)0x06031320u, (u32)r32s(0x06030B70u));
                            library(0x06030760u, (2), (u32)((u32)0x06030B80u), (u32)((u32)11141120));
                            (s32)main_color_fade_task();
                            slSynch();
                            (t2 = (u32)shown_, (shown_ = (s16)((s32)((u32)shown_ + (u32)1))), (s16)t2);
                            CPK_CompleteDisp((u32)movie_);
                        }
                        if ((((s32)CPK_GetPlayStatus((u32)movie_)) == 5))
                        {
                            (playing_ = 0);
                            if ((!ending_))
                            {
                                (ending_ = (-1));
                            }
                        }
                    }
                    else
                    {
                        library(0x06030760u, (2), (u32)((u32)0x06030B80u), (u32)((u32)11141120));
                        (s32)main_color_fade_task();
                        slSynch();
                        (t3 = (u32)shown_, (shown_ = (s16)((s32)((u32)shown_ + (u32)1))), (s16)t3);
                    }
                    if (shown_)
                    {
                        (shown_ = 0);
                        (s32)main_read_pad();
                        if ((!ending_))
                        {
                            if ((!(r16u(0x060234FCu) & 2048)))
                            {
                                (ending_ = (-1));
                            }
                        }
                        else
                        {
                            if ((ending_ < 0))
                            {
                                (s32)main_start_color_offset_fade((u32)0, (u32)64, (u32)8, (u32)(fp + 12u), (u32)(fp + 0u));
                                (ending_ = 1);
                            }
                            else
                            {
                                if ((ending_ & 1))
                                {
                                    (t4 = (u32)volume_, (volume_ = (s16)((s32)((u32)volume_ - (u32)1))), (s16)t4);
                                    if ((volume_ < 0))
                                    {
                                        (volume_ = 0);
                                    }
                                    (s32)SND_SetTlVl((u32)((u8)volume_));
                                }
                                if ((ending_ > 32))
                                {
                                    (going_ = (-1));
                                }
                                (t5 = (u32)ending_, (ending_ = (s16)((s32)((u32)ending_ + (u32)1))), (s16)t5);
                            }
                        }
                        if ((s32)main_soft_reset_asked())
                        {
                            break;
                        }
                    }
                    if ((going_ < 0))
                    {
                        break;
                    }
                }
                CPK_DestroyStmMovie((u32)movie_);
            }
            movie_close_movie((u32)stream_);
        }
    }
    (s32)SND_SetTlVl((u32)15);
    library(0x0601D10Eu, (0));
    slSynch();
    STM_Reset();
    (s32)main_install_vblank();
    slInitSynch();
    guest_sp = fp + 24u;
    return 0;
}

/* 0602630C */
u32 movie_movie_file_error(u32 a0, u32 a1)
{
    s32 which_ = 0, value_ = 0;
    u32 t1, t2, t3, t4;
    (which_ = (s32)a0);
    (value_ = (s32)a1);
    if ((value_ == (-23)))
    {
        call_at((u32)r32u((u32)((u32)0x0600026Cu)), 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
        L_6026326_:
        (t1 = (u32)0x060262FCu, t2 = (u32)((s32)library(0x0601D796u, (2), (u32)((u32)9), (u32)((u32)3))), library(0x0601D7CCu, (2), (u32)((u32)((u32)t1)), (u32)((u32)((s32)t2))));
        (t3 = (u32)value_, t4 = (u32)((s32)library(0x0601D796u, (2), (u32)((u32)9), (u32)((u32)5))), library(0x060307D8u, (2), (u32)((u32)((s32)t3)), (u32)((u32)((s32)t4))));
    }
    else
    {
        goto L_6026326_;
    }
    for (; ; )
    {
        slSynch();
    }
    return 0;
}

/* 06026368 */
u32 movie_init_movie_files(void)
{
    (s32)STM_Init((u32)12, (u32)24, (u32)0x06030BA0u);
    STM_SetErrFunc((u32)0x0602630Cu, (u32)0);
    w32s(0x060A14ECu, (u32)((s32)STM_OpenGrp()));
    if (r32s(0x060A14ECu))
    {
        (s32)STM_SetLoop((u32)r32s(0x060A14ECu), (u32)(-1), (u32)2147483647);
        (s32)STM_SetExecGrp((u32)r32s(0x060A14ECu));
    }
    return 0;
}

/* 060263D0 */
u32 movie_open_movie(u32 a0)
{
    const u32 fp = guest_sp -= 16u;
    u32 name_ = 0;
    s32 file_ = 0;
    (name_ = (u32)a0);
    (file_ = (s32)GFS_NameToId((u32)name_));
    w16s((u32)((u32)(fp + 0u)), (u32)w16s((u32)((u32)(fp + 0u) + 2u), (u32)w16s((u32)((u32)(fp + 0u) + 4u), (u32)w16s((u32)((u32)(fp + 0u) + 6u), (u32)w16s((u32)((u32)(fp + 0u) + 8u), (u32)w16s((u32)((u32)(fp + 0u) + 10u), (u32)(-1)))))));
    { const u32 result = (u32)((s32)STM_OpenFid((u32)r32s(0x060A14ECu), (u32)file_, (u32)(fp + 0u), (u32)0)); guest_sp = fp + 16u; return result; }
    guest_sp = fp + 16u;
    return 0;
}

/* 06026428 */
u32 movie_close_movie(u32 a0)
{
    s32 stream_ = 0;
    (stream_ = (s32)a0);
    STM_Close((u32)stream_);
    return 0;
}

/* 06026440 */
u32 movie_movie_vblank(void)
{
    CPK_VblIn();
    return 0;
}

/* 06026468 */
u32 movie_movie_error(void)
{
    u32 t1, t2;
    (t1 = (u32)0x06026458u, t2 = (u32)((s32)library(0x0601D796u, (2), (u32)((u32)9), (u32)((u32)3))), library(0x0601D7CCu, (2), (u32)((u32)((u32)t1)), (u32)((u32)((s32)t2))));
    return 0;
}

/* 06026494 */
u32 movie_init_cinepak(void)
{
    (s32)CPK_Init();
    CPK_SetErrFunc((u32)0x06026468u, (u32)0);
    return 0;
}

/* 060264BC */
u32 movie_create_movie(u32 a0)
{
    const u32 fp = guest_sp -= 24u;
    s32 stream_ = 0, CPK_CreateStmMovie2_ = 0, value_ = 0, value2_ = 0;
    u32 CPK_GetHeader2_ = 0;
    (stream_ = (s32)a0);
    w32s((u32)((u32)(fp + 0u)), (u32)0x0609F320u);
    w32s((u32)((u32)(fp + 0u) + 4u), (u32)8652);
    w32s((u32)((u32)(fp + 0u) + 8u), (u32)0x06054320u);
    w32s((u32)((u32)(fp + 0u) + 12u), (u32)307200);
    w32s((u32)((u32)(fp + 0u) + 16u), (u32)631504896);
    w32s((u32)((u32)(fp + 0u) + 20u), (u32)65536);
    (CPK_CreateStmMovie2_ = (s32)CPK_CreateStmMovie((u32)(fp + 0u), (u32)stream_));
    if (CPK_CreateStmMovie2_)
    {
        CPK_SetColor((u32)CPK_CreateStmMovie2_, (u32)15);
        CPK_SetStartTrgSize((u32)CPK_CreateStmMovie2_, (u32)241664);
        (s32)CPK_PreloadHeader((u32)CPK_CreateStmMovie2_);
        (CPK_GetHeader2_ = (u32)((s32)CPK_GetHeader((u32)CPK_CreateStmMovie2_)));
        (value_ = r32s((u32)((u32)CPK_GetHeader2_ + 32u)));
        (value2_ = r32s((u32)((u32)CPK_GetHeader2_ + 28u)));
        movie_set_movie_sprite((u32)value_, (u32)value2_);
        CPK_SetDecodeAddr((u32)CPK_CreateStmMovie2_, (u32)0x06031320u, (u32)((s32)((u32)value_ * (u32)2)));
        w32s(0x06030B70u, (u32)((s32)((u32)((s32)((u32)value_ * (u32)value2_)) * (u32)2)));
    }
    { const u32 result = (u32)CPK_CreateStmMovie2_; guest_sp = fp + 24u; return result; }
    guest_sp = fp + 24u;
    return 0;
}

/* 06026580 */
u32 movie_set_movie_sprite(u32 a0, u32 a1)
{
    s32 width_ = 0, height_ = 0, left_ = 0, top_ = 0, right_ = 0, bottom_ = 0;
    (width_ = (s32)a0);
    (height_ = (s32)a1);
    (left_ = (((s32)((u32)320 - (u32)width_)) / 2));
    (top_ = (((s32)((u32)224 - (u32)height_)) / 2));
    (right_ = (s32)((u32)((s32)((u32)left_ + (u32)width_)) - (u32)1));
    (bottom_ = (s32)((u32)((s32)((u32)top_ + (u32)height_)) - (u32)1));
    (left_ = (s32)((u32)left_ - (u32)160));
    (right_ = (s32)((u32)right_ - (u32)160));
    (top_ = (s32)((u32)top_ - (u32)112));
    (bottom_ = (s32)((u32)bottom_ - (u32)112));
    w16s((u32)((u32)0x06030B80u), (u32)2);
    w16s((u32)((u32)0x06030B80u + 2u), (u32)0);
    w16s((u32)((u32)0x06030B80u + 4u), (u32)168);
    w16s((u32)((u32)0x06030B80u + 6u), (u32)0);
    w16s((u32)((u32)0x06030B80u + 8u), (u32)8192);
    w16s((u32)((u32)0x06030B80u + 10u), (u32)(((s32)((u32)(width_ / 8) << 8)) | height_));
    w16s((u32)((u32)0x06030B80u + 12u), (u32)left_);
    w16s((u32)((u32)0x06030B80u + 14u), (u32)top_);
    w16s((u32)((u32)0x06030B80u + 16u), (u32)right_);
    w16s((u32)((u32)0x06030B80u + 18u), (u32)top_);
    w16s((u32)((u32)0x06030B80u + 20u), (u32)right_);
    w16s((u32)((u32)0x06030B80u + 22u), (u32)bottom_);
    w16s((u32)((u32)0x06030B80u + 24u), (u32)left_);
    w16s((u32)((u32)0x06030B80u + 26u), (u32)bottom_);
    w16s((u32)((u32)0x06030B80u + 28u), (u32)0);
    w16s((u32)((u32)0x06030B80u + 30u), (u32)0);
    return 0;
}
