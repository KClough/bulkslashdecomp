"""Makes port/n3ds/gen/dsp.c: the effect programs that the game loads into the sound chip, as C, a function for one sample.
   dsp_programs.py LIST: a line for each program: its hash and 512 words, as scsp_n3ds.c writes them with -DDSP_DUMP.
What isn't in there runs step by step, slower."""
import os, sys

def make(name, w):
    out, reads, writes = [], 0, 0
    steps = max(i // 4 for i in range(512) if w[i]) + 1
    put = set()
    for i in range(steps):
        w0, w1, w2, w3 = w[i * 4:i * 4 + 4]
        frm, iwa, shift, outs = w1 >> 6 & 63, w1 & 31, w2 >> 4 & 3, w2 >> 8 & 15
        inp = f'd->mems[{frm}]' if frm < 32 else f'd->mixs[{frm - 32}]' if frm < 48 else f'd->exts[{frm - 48}]' if frm < 50 else '0'
        l = []
        if w1 & 0x20:
            l.append(f'd->mems[{iwa}] = read;')
            if frm == iwa:
                inp = 'read'
        temp = f'temp[{w0 >> 8 & 127}]'
        l.append(f'input = {inp};')
        b = '0'
        if not w2 & 2:
            b = ('-' if w2 & 4 else '') + ('acc' if w2 & 1 else temp)
        x = 'input' if w1 & 0x8000 else temp
        y = ('(s32)((u32)fraction << 19)', f'factors[{w3 >> 9 & 63}]', '(s32)((u32)(y_reg >> 11) << 19)', '(s32)((u32)(y_reg >> 4 & 0xFFF) << 19)')[w1 >> 13 & 3]
        l.append(f'now = acc; acc = multiplied({x}, {y})' + (f' + {b}' if b != '0' else '') + ';')
        if w2 & 8:
            l.append('y_reg = input;')
        l.append('shifted = ' + ('clamp24(now)', 'clamp24_twice(now)', '(s32)((u32)now << 9) >> 8', '(s32)((u32)now << 8) >> 8')[shift] + ';')
        if w0 & 0x80:
            l.append(f'temp[{w0 & 127}] = shifted;')
        if w2 & 0x40:
            l.append('fraction = ' + ('shifted & 0xFFF' if shift == 3 else 'shifted >> 11 & 0x1FFF') + ';')
        if i & 1 and w2 & 0x6000:
            a = f'addresses[{w3 >> 2 & 31}]'+ ('' if w2 & 0x8000 else ' + dec') + (' + address_reg' if w3 & 2 else '') + (' + 1' if w3 & 1 else '')
            l.append(f'a = (((u32){a} & {"0xFFFF" if w2 & 0x8000 else "ring"}) + base) * 2 & 0x7FFFE;')
            if w2 & 0x2000:
                l.append('read = ' + ('(s16)big16(ram + a) * 256;' if w3 & 0x8000 else 'unpack(big16(ram + a));'))
            if w2 & 0x4000:
                l.append('put16(ram + a, ' + ('(u32)(shifted >> 8)' if w3 & 0x8000 else 'pack(shifted)') + ');')
        if w2 & 0x80:
            l.append('address_reg = ' + ('(u32)shifted >> 12' if shift == 3 else '(u32)input >> 16') + ' & 0xFFF;')
        if w2 & 0x1000:
            l.append(f'out{outs} = ' + (f'clamp16(out{outs} + (shifted >> 8));' if outs in put else 'shifted >> 8;'))
            put.add(outs)
        out.append(f'    /* {i} */ ' + ' '.join(l))
    head = f'static void {name}(const Dsp *d)\n{{\n    s32 *const temp = d->temp;\n    const s32 *const factors = d->factors;\n' \
           '    const u16 *const addresses = d->addresses;\n    u8 *const ram = d->ram;\n    const u32 dec = d->dec, ring = d->ring, base = d->base;\n' \
           '    s32 acc = 0, now, shifted, input, read = 0, fraction = 0, y_reg = 0;\n    u32 address_reg = 0, a;\n'
    if put:
        head += '    s32 ' + ', '.join(f'out{o}' for o in sorted(put)) + ';\n'
    return head + '\n' + '\n'.join(out) + '\n' + ''.join(f'    d->out[{o}] = (s16)out{o};\n' for o in sorted(put)) + '}\n'

programs = {}
for line in open(sys.argv[1]):
    p = line.split()
    if len(p) == 513:
        programs[p[0]] = [int(x, 16) for x in p[1:]]
text = '/* Made by port/n3ds/tools/dsp_programs.py from the player\'s disc: not to be shared */\n#include "dsp.h"\n\n'
for h in sorted(programs):
    text += make('program_' + h, programs[h]) + '\n'
text = text.replace('#include "dsp.h"\n', '#include "dsp.h"\n#pragma GCC diagnostic ignored "-Wunused-variable"\n#pragma GCC diagnostic ignored "-Wunused-but-set-variable"\n', 1)
text += 'const DspProgram dsp_programs[] = {\n' + ''.join(f'    {{ 0x{h}u, program_{h} }},\n' for h in sorted(programs)) + '    { 0, 0 }\n};\n'
text += f'const int dsp_program_count = {len(programs)};\n'
to = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'gen')
os.makedirs(to, exist_ok=True)
open(os.path.join(to, 'dsp.c'), 'w').write(text)
print(len(programs), 'programs')
