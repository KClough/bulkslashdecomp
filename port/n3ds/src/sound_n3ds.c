/* src/sound.c for the 3DS: Sega's driver, the voices, the CD's music and the output, in integers and stereo.
 * The parts up to the music are the same as there. */
#include "main.h"
#include "plat.h"
#include "scsp.h"
#include "sound_n3ds.h"
#include "state.h"

enum { SECTOR_FRAMES = 588, MOST = 1024 };

static u32 music_at, music_end;             /* the CD's music: sectors */
static s16 music[SECTOR_FRAMES * 2];
static int music_left;                      /* samples in it that weren't played yet */
static double rest;                         /* of a sample */
static FILE *wav;
static u32 wav_bytes;

/* ---- the driver ---- */

static u32 work;                            /* where the driver looks for commands */
static u32 next_command;                    /* the place the last one went to */

/* Finds a free place for a command; 0: there is none now */
static u32 free_place(void)
{
    const u32 end = work + 7 * 16;

    if (!work)
        return 0;
    if (!next_command || !r8u(next_command))
        next_command = work;
    else if (next_command < end)
        next_command += 16;
    for (; next_command < end; next_command += 16)
        if (!r8u(next_command))
            return next_command;
    return 0;
}

/* 0, or 1 if the driver has no time for it now */
static u32 command(u32 number, int count, const u8 *bytes)
{
    const u32 to = free_place();
    int i;

    if (!to)
        return 1;
    for (i = 0; i < count; i++)
        w8u(to + 2 + (u32)i, bytes[i]);
    w16u(to, number << 8);
    return 0;
}
#define COMMAND(number, ...) command(number, (int)sizeof((u8[]){ __VA_ARGS__ }), (u8[]){ __VA_ARGS__ })

/* -15 to 15, as the driver has it */
static u8 driver_pan(u32 pan) { const s32 p = (s8)pan; return (u8)(p >= 0 ? p : 16 - p); }

static void let_it_run(int samples)
{
    s16 nothing[2];

    while (samples--)
        scsp_run(nothing, 1, NULL);
}

/* init: the program, its size, the map of the sounds, its size in words */
u32 SND_Init(u32 init)
{
    u32 bytes = r16u(init + 12) * 2u;

    scsp_reset();
    zero(SOUND_RAM, 0xB000);
    copy(SOUND_RAM, r32u(init), r16u(init + 4));
    work = SOUND_RAM + r32u(SOUND_RAM + 0x404);
    bytes = (bytes + 3) & ~3u;
    copy(SOUND_RAM + r32u(SOUND_RAM + r32u(SOUND_RAM + 0x400) + 8), r32u(init + 8), bytes);
    next_command = 0;
    scsp_power(1);
    let_it_run(SCSP_RATE / 50);
    return 0;
}

u32 SND_ChgMap(u32 map)
{
    int i, wait;

    for (i = 0; i < 2; i++) {               /* twice, as Sega's does */
        if (COMMAND(0x08, (u8)map))
            return 1;
        for (wait = 0; r16u(next_command) && wait < SCSP_RATE; wait++)
            let_it_run(1);
    }
    return 0;
}

u32 SND_OffAllSound(void) { return command(0x0D, 0, NULL); }
u32 SND_StopDsp(void) { return command(0x0C, 0, NULL); }
u32 SND_SetTlVl(u32 volume) { return COMMAND(0x82, (u8)volume); }
u32 SND_StartSeq(u32 slot, u32 bank, u32 song, u32 priority)
{
    return COMMAND(0x01, (u8)slot, (u8)bank, (u8)song, (u8)priority);
}
u32 SND_StopSeq(u32 slot) { return COMMAND(0x02, (u8)slot); }
u32 SND_PauseSeq(u32 slot) { return COMMAND(0x03, (u8)slot); }
u32 SND_ContSeq(u32 slot) { return COMMAND(0x04, (u8)slot); }

/* The game's music is sequence 0, its effects are the others. The driver takes 0 for the most there is */
static u32 music_volume = 127;              /* as the game wants it */
static int music_set = 10;                  /* the player's setting that the driver knows */
static int part_of(int volume) { return volume * volume * 256 / 100; }      /* a setting, 0 to 10: of 256 */

u32 SND_SetSeqVl(u32 slot, u32 volume, u32 rate)
{
    const int set = (u8)slot ? settings.effects_volume : settings.music_volume;

    if (!(u8)slot)
        music_volume = (u8)volume, music_set = set;
    if (set != 10 && (u8)volume)
        volume = (u32)SDL_max((int)(u8)volume * part_of(set) / 256, 1);
    return COMMAND(0x05, (u8)slot, (u8)volume, (u8)rate);
}

static void music_as_set(void)              /* changed while it plays */
{
    if (music_set != settings.music_volume && work && music_volume)
        SND_SetSeqVl(0, music_volume, 0);
}

u32 SND_SetSeqPan(u32 slot, u32 by_midi, u32 pan)
{
    return COMMAND(0x0E, (u8)slot, (u8)(by_midi | pan));
}
u32 SND_SetCdDaLev(u32 left, u32 right) { return COMMAND(0x80, (u8)(left << 5), (u8)(right << 5)); }
u32 SND_SetCdDaPan(u32 left, u32 right) { return COMMAND(0x81, driver_pan(left), driver_pan(right)); }

u32 SND_GetSeqStat(u32 to, u32 slot)
{
    const u32 v = work ? r16u(work + 0x80 + (slot & 255) * 2) : 0;

    w16u(to, v & 0xFF00);
    w8u(to + 2, v);
    return 0;
}

/* ---- the voices: AIFF of 8 bits, which the game reads from the CD into a ring while they play ---- */

enum { READY, PLAYING = 4, OVER };

static struct {
    int state, volume;
    u32 ring, ring_size, first, count, at;  /* first: where its samples start in the ring */
    int half;                               /* of a sample: the chip is twice as fast */
} pcm;

u32 PCM_Init(void) { return 0; }
u32 PCM_VblIn(void) { return 0; }
u32 PCM_SetErrFunc(u32 routine, u32 object) { (void)routine; (void)object; return 0; }

/* setup: work, ring, its size, sound memory, its size */
u32 PCM_CreateMemHandle(u32 setup)
{
    memset(&pcm, 0, sizeof pcm);
    pcm.ring = r32u(setup + 4);
    pcm.ring_size = r32u(setup + 8);
    pcm.volume = 7;
    return 1;
}

u32 PCM_DestroyMemHandle(u32 h) { (void)h; pcm.state = READY; return 0; }
u32 PCM_NotifyWriteSize(u32 h, u32 size) { (void)h; pcm.count = size; return 0; }
u32 PCM_SetVolume(u32 h, u32 volume) { (void)h; pcm.volume = (int)volume & 7; return 0; }

u32 PCM_Start(u32 h)
{
    u32 p = pcm.ring + 12, frames = 0;

    (void)h;
    pcm.state = OVER;
    if (memcmp(at(pcm.ring), "FORM", 4))
        return 0;
    while (p < pcm.ring + pcm.ring_size - 16) {
        if (!memcmp(at(p), "COMM", 4))
            frames = r32u(p + 10);
        if (!memcmp(at(p), "SSND", 4)) {
            pcm.first = p + 16 + r32u(p + 8) - pcm.ring;
            pcm.count = pcm.count > pcm.first ? pcm.count - pcm.first : 0;
            pcm.count = frames < pcm.count ? frames : pcm.count;
            pcm.state = PLAYING;
            return 0;
        }
        p += 8 + ((r32u(p + 4) + 1) & ~1u);
    }
    return 0;
}

u32 PCM_Stop(u32 h) { (void)h; pcm.state = OVER; return 0; }
u32 PCM_Task(u32 h) { (void)h; return 0; }
u32 PCM_GetPlayStatus(u32 h) { (void)h; return (u32)pcm.state; }
u32 PCM_GetTime(u32 h) { (void)h; return pcm.at; }

void sound_forget(void)
{
    music_stop();
    memset(&pcm, 0, sizeof pcm);
    work = next_command = 0;
    scsp_forget();
    rest = 0;
}

void sound_state(void)
{
    KEEP(music_at), KEEP(music_end), KEEP(music), KEEP(music_left), KEEP(rest);
    KEEP(work), KEEP(next_command), KEEP(music_volume), KEEP(music_set), KEEP(pcm);
    if (state_loads())
        plat_audio_clear();                 /* what waits there is of the other moment */
}

/* ---- the CD's music ---- */

void music_play(u32 sector, u32 count)
{
    music_at = sector;
    music_end = sector + count;
    music_left = 0;
}

void music_stop(void) { music_play(0, 0); }

static void read_music(s16 *to, int samples)
{
    int n;

    while (samples) {
        if (!music_left) {
            if (music_at >= music_end) {
                memset(to, 0, (size_t)samples * 4);
                return;
            }
            if (!disc_read_raw(music_at, music))        /* damaged, or an .iso: silence, and on to the next */
                memset(music, 0, sizeof music);
            music_at++;
            music_left = SECTOR_FRAMES;
        }
        n = SDL_min(samples, music_left);
        memcpy(to, music + (SECTOR_FRAMES - music_left) * 2, (size_t)n * 4);
        music_left -= n;
        samples -= n;
        to += n * 2;
    }
}

/* ---- */

static s32 pcm_sample(u32 n) { return n < pcm.count ? r8s(pcm.ring + (pcm.first + n) % pcm.ring_size) * 256 : 0; }

/* 12 bits after the point */
static void add_voice(s32 *to, int samples)
{
    const s32 level = pcm.volume ? ((s32)(scsp_level() * 4096) >> (7 - pcm.volume)) * part_of(settings.voice_volume) / 256 : 0;
    int i;

    for (i = 0; i < samples && pcm.state == PLAYING; i++, to += 2) {
        const s32 s = (pcm.half ? (pcm_sample(pcm.at) + pcm_sample(pcm.at + 1)) / 2 : pcm_sample(pcm.at)) * level >> 12;
        to[0] += s;
        to[1] += s;
        pcm.at += (u32)pcm.half;
        pcm.half ^= 1;
        if (pcm.at >= pcm.count)
            pcm.state = OVER;
    }
}

int sound_record(const char *path)
{
    wav = fopen(path, "wb");
    return wav && fseek(wav, 44, SEEK_SET) == 0;
}

void sound_close(void)
{
    u32 head[11] = { 0x46464952, 0, 0x45564157, 0x20746D66, 16, 0x00020001, SCSP_RATE, SCSP_RATE * 4, 0x00100004, 0x61746164, 0 };

    if (!wav)
        return;
    head[1] = wav_bytes + 36;
    head[10] = wav_bytes;
    fseek(wav, 0, SEEK_SET);
    fwrite(head, 4, 11, wav);
    fclose(wav);
    wav = NULL;
}

/* No sample over the most there is: it gets quieter at once, and slowly louder again */
static void finish(const s32 *from, s16 *to, int samples)
{
    static s32 level = 0x8000;
    int i;

    for (i = 0; i < samples; i++) {
        const s32 l = from[i * 2], r = from[i * 2 + 1], a = abs(l), b = abs(r), most = a > b ? a : b;
        if (most > 32000 && (s64)most * level > (s64)32000 << 15)
            level = (s32)(((s64)32000 << 15) / most);
        else if (level < 0x8000 && !(i & 7))
            level++;
        to[i * 2] = (s16)((s64)l * level >> 15);
        to[i * 2 + 1] = (s16)((s64)r * level >> 15);
    }
}

void sound_frame(int blanks)
{
    static s16 s[MOST * 2], cd[MOST * 2];
    static s32 all[MOST * 2];
    const int all_of = part_of(settings.volume), music_part = part_of(settings.music_volume);
    int samples, i;

    music_as_set();
    while (blanks-- > 0) {
        s16 *to;
        rest += SCSP_RATE * 1.001 / 60;
        samples = (int)rest;
        rest -= samples;
        read_music(cd, samples);
        for (i = 0; music_part != 256 && i < samples * 2; i++)
            cd[i] = (s16)(cd[i] * music_part >> 8);
        scsp_run(s, samples, cd);
        for (i = 0; i < samples * 2; i++)
            all[i] = s[i];
        memset(s, 0, sizeof s);
        movie_sound(s, samples);
        for (i = 0; i < samples * 2; i++)
            all[i] += s[i];
        add_voice(all, samples);
        for (i = 0; all_of != 256 && i < samples * 2; i++)
            all[i] = (s32)((s64)all[i] * all_of >> 8);
        to = plat_audio_buffer(samples);
        finish(all, to ? to : s, samples);
        if (wav)
            wav_bytes += (u32)fwrite(to ? to : s, 4, (size_t)samples, wav) * 4;
        if (to)
            plat_audio_send(samples);
    }
}
