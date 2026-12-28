"""Makes port/n3ds/gen/driver.c: the sound driver, which the game loads for the 68000, as C: a function for each run of
instructions, doing what src/m68k.c does. What isn't in there (or if another driver is loaded) goes step by step.
   driver.py 1ST.BIN [single]          single: only one instruction in each, to compare with src/m68k.c"""
import os, sys
from struct import unpack_from

AT, END = 0x22000, 0x6000
# where the driver goes by tables, as seen while it played
SEEN = [int(x, 16) for x in open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'driver_entries.txt')).read().split()]

data = bytearray(open(sys.argv[1], 'rb').read()[AT:AT + END])
TAKEN_OUT = (0x10DA, 8), (0x1160, 12), (0x1BFE, 4), (0x2ECA, 4)      # by the game, once the 68000 runs
for a, n in TAKEN_OUT:
    data[a:a + n] = b'\x4E\x71' * (n // 2)
single = 'single' in sys.argv
word = lambda a: unpack_from('>H', data, a)[0]
sign = lambda v, bits: v - (1 << bits) if v >> (bits - 1) else v

def ext(mode, reg, size):
    """words after the instruction for an operand"""
    if mode in (5, 6): return 1
    if mode == 7: return {0: 1, 1: 2, 2: 1, 3: 1, 4: 2 if size == 2 else 1}.get(reg, 0)
    return 0

def decode(a):
    """length in bytes, where it may go on, whether a run ends here"""
    op = word(a); k = op >> 12; mode, reg, size = op >> 3 & 7, op & 7, op >> 6 & 3
    n, to, stop, goes_on = 1, [], False, True
    if k == 0:
        if op & 0x138 == 0x108: n = 2
        elif op & 0x100: n += ext(mode, reg, 0)
        elif op >> 9 & 7 == 4: n = 2 + ext(mode, reg, 0)
        else:
            n = 1 + (2 if size == 2 else 1)
            if mode == 7 and reg == 4: stop = True
            else: n += ext(mode, reg, size)
    elif k in (1, 2, 3):
        s = {1: 0, 2: 2, 3: 1}[k]
        n += ext(mode, reg, s) + ext(op >> 6 & 7, op >> 9 & 7, s)
    elif k == 4:
        if op & 0x1C0 == 0x1C0: n += ext(mode, reg, 2)
        elif op & 0xFB80 == 0x4880 and mode: n = 2 + ext(mode, reg, 2)
        elif op & 0xFF80 == 0x4E80:
            n += ext(mode, reg, 2); stop = True; goes_on = not op & 0x40
            if (mode, reg) == (7, 2): to = [a + 2 + sign(word(a + 2), 16)]
            if (mode, reg) == (7, 0): to = [word(a + 2)]
            if (mode, reg) == (7, 1): to = [word(a + 2) << 16 | word(a + 4)]
        elif op in (0x4E73, 0x4E75, 0x4E77): stop, goes_on = True, False
        elif op == 0x4E72: n, stop = 2, True
        elif op >> 6 == 0x46C0 >> 6: n += ext(mode, reg, 1); stop = True
        elif op & 0xFFF8 == 0x4E50: n = 2
        elif op & 0xFFC0 == 0x4E40: stop = not op & 0x20 or op == 0x4E76
        else: n += ext(mode, reg, 1 if size == 3 else size)
    elif k == 5:
        if size == 3 and mode == 1: n, stop, to = 2, True, [a + 2 + sign(word(a + 2), 16)]
        else: n += ext(mode, reg, size)
    elif k == 6:
        d = sign(op & 255, 8)
        if not d: n, d = 2, sign(word(a + 2), 16)
        to, stop, goes_on = [a + 2 + d], True, op >> 8 != 0x60
    elif k in (8, 9, 11, 12, 13):
        n += ext(mode, reg, 1 if size == 3 and (k in (8, 12) or not op & 0x100) else size if size < 3 else 2)
    elif k == 14 and size == 3: n += ext(mode, reg, 1)
    elif k in (10, 15): stop, goes_on = True, False
    return n * 2, to, stop, goes_on

found, heads, todo = {}, set(), [unpack_from('>I', data, 4 * v)[0] for v in [1] + list(range(24, 32))] + SEEN
heads.update(todo)
while todo:
    a = todo.pop()
    while a not in found and 0x1000 <= a < END - 8 and not a & 1:
        length, to, stop, goes_on = found[a] = decode(a)
        heads.update(to); todo += to
        if not goes_on: break
        a += length
        if stop: heads.add(a)

out, names, places = [], {}, []
for h in sorted(heads if not single else found):
    if h not in found: continue
    a, l = h, []
    while a in found:
        l.append(a)
        length, _, stop, goes_on = found[a]
        a += length
        if stop or a in heads or len(l) == 24 or single: break
    if not single and a not in heads and found[l[-1]][3] and a in found:
        heads.add(a); places.append(a)              # cut because it was long: goes on here
    names[h] = l
while places:
    h = places.pop()
    if h in names: continue
    a, l = h, []
    while a in found:
        l.append(a)
        length, _, stop, goes_on = found[a]
        a += length
        if stop or a in heads or len(l) == 24: break
    if a not in heads and found[l[-1]][3] and a in found: heads.add(a); places.append(a)
    names[h] = l

# ---- an instruction as C ----
MASK, TOP, BYTES, S, U = (0xFF, 0xFFFF, 0xFFFFFFFF), (0x80, 0x8000, 0x80000000), (1, 2, 4), ('s8', 's16', 's32'), ('u8', 'u16', 'u32')
ALL = frozenset('xnzvc')
CONDITION = ['1', '!C && !Z', '!C', '!Z', '!V', '!N', 'N == V', 'N == V && !Z']
READS = ['', 'cz', 'c', 'z', 'v', 'n', 'nv', 'nvz']

class Out:
    def __init__(o, a): o.a, o.at, o.lines, o.cycles, o.sets, o.uses, o.tail = a, a + 2, [], 4, '', '', None
    def say(o, t): o.lines.append(t)
    def word(o): v = word(o.at); o.at += 2; o.cycles += 4; return v
    def number(o, size):
        v = o.word()
        if size == 2: v = v << 16 | o.word()
        return v & 255 if size == 0 else v
    def indexed(o, base):
        e = o.word(); o.cycles += 2
        i = f'{"A" if e & 0x8000 else "D"}({e >> 12 & 7})'
        return f'{base} + {sign(e & 255, 8)} + ' + (i if e & 0x800 else f'(u32)(s32)(s16){i}')
    def place(o, mode, reg, size, name):
        """('d', n), ('a', n), ('m', the C name or number of an address), ('n', number)"""
        step = 2 if size == 0 and reg == 7 else BYTES[size]
        if mode == 0: return 'd', reg
        if mode == 1: return 'a', reg
        if mode == 2: e = f'A({reg})'
        elif mode == 3: o.say(f'const u32 {name} = A({reg}); A({reg}) += {step};'); return 'm', name
        elif mode == 4: o.cycles += 2; o.say(f'const u32 {name} = A({reg}) -= {step};'); return 'm', name
        elif mode == 5: e = f'A({reg}) + {sign(o.word(), 16)}'
        elif mode == 6: e = o.indexed(f'A({reg})')
        elif reg == 0: return 'm', f'0x{sign(o.word(), 16) & 0xFFFFFFFF:X}u'
        elif reg == 1: return 'm', f'0x{o.number(2):X}u'
        elif reg == 2: pc = o.at; return 'm', f'0x{pc + sign(o.word(), 16):X}u'
        elif reg == 3: pc = o.at; e = o.indexed(f'0x{pc:X}u')
        else: return 'n', o.number(size)
        o.say(f'const u32 {name} = {e};')
        return 'm', name
    def value(o, p, size):
        k, w = p
        if k == 'n': return f'0x{w:X}u'
        if k == 'm': o.cycles += 8 if size == 2 else 4; return f'GET{8 << size}({w})'
        return f'({U[size]}){"D" if k == "d" else "A"}({w})' if size < 2 else f'{"D" if k == "d" else "A"}({w})'
    def assign(o, p, v, size):
        k, w = p
        if k == 'm': o.cycles += 8 if size == 2 else 4; o.say(f'PUT{8 << size}({w}, {v});')
        elif k == 'a': o.say(f'A({w}) = (u32)(s32)({S[size]})({v});')
        elif size == 2: o.say(f'D({w}) = {v};')
        else: o.say(f'D({w}) = (D({w}) & 0x{MASK[2] ^ MASK[size]:X}u) | ({v});')
    def logic(o, v, size):
        o.sets = 'nzvc'
        o.say(f'@n N = {v} >> {8 * BYTES[size] - 1} & 1;'); o.say(f'@z Z = {v} == 0;'); o.say('@v V = 0;'); o.say('@c C = 0;')
    def add(o, a, b, size):
        """a and b: names; into r"""
        t = 8 * BYTES[size] - 1
        o.sets = 'xnzvc'
        o.say(f'const u32 r = ({U[size]})({a} + {b});')
        o.say(f'@n N = r >> {t} & 1;'); o.say(f'@z Z = r == 0;'); o.say(f'@v V = (({a} ^ r) & ({b} ^ r)) >> {t} & 1;')
        o.say(f'@c C = r < {a};'); o.say(f'@x X = r < {a};')
    def sub(o, a, b, size, x=True):
        t = 8 * BYTES[size] - 1
        o.sets = 'xnzvc' if x else 'nzvc'
        o.say(f'const u32 r = ({U[size]})({a} - {b});')
        o.say(f'@n N = r >> {t} & 1;'); o.say(f'@z Z = r == 0;'); o.say(f'@v V = (({a} ^ {b}) & ({a} ^ r)) >> {t} & 1;')
        o.say(f'@c C = {a} < {b};')
        if x: o.say(f'@x X = {a} < {b};')

def translate(a):
    """None: src/m68k.c does it"""
    op = word(a); k = op >> 12; mode, reg, size, other = op >> 3 & 7, op & 7, op >> 6 & 3, op >> 9 & 7
    o = Out(a)
    if k == 0:
        if op & 0x138 == 0x108 or (mode, reg) == (7, 4): return None
        if op & 0x100 or other == 4:                                        # bits
            n = f'(D({other}) & {7 if mode else 31})' if op & 0x100 else str(o.word() & (7 if mode else 31))
            size = 0 if mode else 2; what = op >> 6 & 3
            p = o.place(mode, reg, size, 'a'); o.say(f'const u32 v = {o.value(p, size)}, b = 1u << {n};')
            o.sets = 'z'; o.say('@z Z = !(v & b);')
            if what: o.assign(p, ('', 'v ^ b', 'v & ~b', 'v | b')[what], size)
            return o
        if size == 3 or other == 7: return None
        o.say(f'const u32 b = 0x{o.number(size):X}u;'); p = o.place(mode, reg, size, 'a'); o.say(f'const u32 v = {o.value(p, size)};')
        if other in (0, 1, 5):
            o.say(f'const u32 r = v {"|&   ^"[other]} b;'); o.logic('r', size); o.assign(p, 'r', size)
        elif other == 2: o.sub('v', 'b', size); o.assign(p, 'r', size)
        elif other == 3: o.add('v', 'b', size); o.assign(p, 'r', size)
        else: o.sub('v', 'b', size, False)
        return o
    if k in (1, 2, 3):
        size = {1: 0, 2: 2, 3: 1}[k]; to = op >> 6 & 7
        o.say(f'const u32 v = {o.value(o.place(mode, reg, size, "a"), size)};')
        if to == 1: o.say(f'A({other}) = (u32)(s32)({S[size]})v;'); return o
        if to == 4: o.cycles -= 2
        o.assign(o.place(to, other, size, 'to'), 'v', size); o.logic('v', size)
        return o
    if k == 4:
        if op & 0x1C0 == 0x1C0:
            p = o.place(mode, reg, 2, 'a'); o.say(f'A({other}) = {p[1]};'); return o
        if op & 0x100: return None
        if op & 0xFB80 == 0x4880 and mode:                                  # movem
            size = 2 if op & 0x40 else 1; regs = o.word(); n = BYTES[size]; c = 8 if size == 2 else 4
            if mode == 4:
                o.say(f'u32 a = A({reg});')
                for i in range(16):
                    if regs >> i & 1:
                        r = f'A({7 - i})' if i < 8 else f'D({15 - i})'
                        o.say(f'a -= {n}; PUT{8 * n}(a, {r if size == 2 else "(u16)" + r});'); o.cycles += c
                o.say(f'A({reg}) = a;'); return o
            if mode == 3: o.say(f'u32 a = A({reg});')
            else: p = o.place(mode, reg, size, 'from'); o.say(f'u32 a = {p[1]};')
            for i in range(16):
                if regs >> i & 1:
                    r = f'D({i})' if i < 8 else f'A({i - 8})'
                    o.say((f'{r} = ' + (f'GET32(a)' if size == 2 else '(u32)(s32)(s16)GET16(a)') if op & 0x400 else f'PUT{8 * n}(a, {r if size == 2 else "(u16)" + r})') + f'; a += {n};'); o.cycles += c
            if mode == 3: o.say(f'A({reg}) = a;')
            return o
        if op & 0xFFC0 in (0x4E80, 0x4EC0):
            p = o.place(mode, reg, 2, 'a')
            if not op & 0x40: o.say(f'A(7) -= 4; PUT32(A(7), 0x{o.at:X}u);'); o.cycles += 8
            o.tail = f'PC = {p[1]};'; return o
        if op == 0x4E75: o.cycles += 8; o.tail = 'PC = GET32(A(7)); A(7) += 4;'; return o
        if op == 0x4E71: return o
        if op & 0xFFF8 == 0x4840:
            o.say(f'const u32 v = D({reg}) << 16 | D({reg}) >> 16; D({reg}) = v;'); o.logic('v', 2); return o
        if op & 0xFFF8 == 0x4880:
            o.say(f'const u32 v = (u16)(s16)(s8)D({reg});'); o.assign(('d', reg), 'v', 1); o.logic('v', 1); return o
        if op & 0xFFF8 == 0x48C0:
            o.say(f'const u32 v = (u32)(s32)(s16)D({reg}); D({reg}) = v;'); o.logic('v', 2); return o
        if op & 0xFFC0 == 0x4840: return None
        if other == 1 and size < 3:
            p = o.place(mode, reg, size, 'a')
            if p[0] == 'm': o.cycles += 8 if size == 2 else 4               # it is read first
            if p[0] == 'm': o.say(f'(void)GET{8 << size}({p[1]});')
            o.assign(p, '0', size); o.logic('0u', size); return o
        if other in (2, 3) and size < 3:
            p = o.place(mode, reg, size, 'a'); o.say(f'const u32 v = {o.value(p, size)};')
            if other == 2: o.say('const u32 none = 0;'); o.sub('none', 'v', size)
            else: o.say(f'const u32 r = ({U[size]})~v;'); o.logic('r', size)
            o.assign(p, 'r', size); return o
        if other == 5 and size < 3:
            p = o.place(mode, reg, size, 'a'); o.say(f'const u32 v = {o.value(p, size)};'); o.logic('v', size); return o
        return None
    if k == 5:
        n = other or 8
        if size == 3:
            c = op >> 8 & 15; o.uses = READS[c >> 1]; yes = CONDITION[c >> 1] if not c & 1 else f'!({CONDITION[c >> 1]})'
            if mode == 1:
                to = o.at; to += sign(o.word(), 16); o.cycles += 2
                turn = f'const u32 n = D({reg}) - 1 & 0xFFFF; D({reg}) = (D({reg}) & 0xFFFF0000u) | n; if (n != 0xFFFF) PC = 0x{to:X};'
                o.tail = f'PC = 0x{o.at:X}; if (!({yes})) {{ {turn} }}'; return o
            p = o.place(mode, reg, 0, 'a')
            if p[0] == 'm': o.say(f'(void){o.value(p, 0)};')
            o.say(f'const u32 v = {yes} ? 0xFF : 0;'); o.assign(p, 'v', 0); return o
        if mode == 1: o.say(f'A({reg}) {"-" if op & 0x100 else "+"}= {n};'); o.cycles += 4; return o
        p = o.place(mode, reg, size, 'a'); o.say(f'const u32 v = {o.value(p, size)}, b = {n};')
        (o.sub if op & 0x100 else o.add)('v', 'b', size); o.assign(p, 'r', size); return o
    if k == 6:
        c = op >> 8 & 15; to = o.at; d = sign(op & 255, 8)
        if not d: d = sign(o.word(), 16)
        to += d; o.cycles += 2
        if c == 1: o.say(f'A(7) -= 4; PUT32(A(7), 0x{o.at:X}u);'); o.cycles += 8; o.tail = f'PC = 0x{to:X};'
        elif c == 0: o.tail = f'PC = 0x{to:X};'
        else:
            o.uses = READS[c >> 1]; yes = CONDITION[c >> 1] if not c & 1 else f'!({CONDITION[c >> 1]})'
            o.tail = f'PC = {yes} ? 0x{to:X} : 0x{o.at:X};'
        return o
    if k == 7:
        v = sign(op & 255, 8) & 0xFFFFFFFF; o.say(f'D({other}) = 0x{v:X}u;'); o.logic(f'0x{v & 255:X}u', 0); return o
    if k == 14:
        if size == 3: return None
        kind, left = op >> 3 & 3, op >> 8 & 1; bits = 8 << size
        if op & 0x20 or kind == 2: return None
        n = other or 8
        if n >= bits and kind != 3: return None if kind == 0 else None
        o.say(f'const u32 v = {o.value(("d", reg), size)};'); o.cycles += n * 2 + 2; o.sets = 'nzvc' if kind == 3 else 'xnzvc'
        if left:
            o.say(f'const u32 r = ({U[size]})(v << {n}' + (f' | v >> {bits - n & bits - 1}' if kind == 3 else '') + f'), c = v >> {bits - n} & 1;')
            o.say(f'@v V = ' + (f'(v >> {bits - 1 - n}) != 0 && (v >> {bits - 1 - n}) != 0x{(1 << n + 1) - 1:X}u;' if kind == 0 else '0;'))
        else:
            o.say(f'const u32 r = ' + (f'({U[size]})(({S[size]})v >> {n})' if kind == 0 else f'v >> {n}' if kind == 1 else f'({U[size]})(v >> {n} | v << {bits - n & bits - 1})') + f', c = v >> {n - 1} & 1;')
            o.say('@v V = 0;')
        o.say('@c C = c;')
        if kind != 3: o.say('@x X = c;')
        o.say(f'@n N = r >> {bits - 1};'); o.say('@z Z = r == 0;'); o.assign(('d', reg), 'r', size); return o
    if k in (8, 9, 11, 12, 13):
        to_place = op >> 8 & 1
        if size == 3:
            if k == 8: return None
            if k == 12:
                o.say(f'const u32 b = {o.value(o.place(mode, reg, 1, "a"), 1)};'); o.cycles += 46
                o.say(f'const u32 r = ' + (f'(u32)((s32)(s16)D({other}) * (s32)(s16)b)' if to_place else f'(u16)D({other}) * b') + f'; D({other}) = r;')
                o.logic('r', 2); return o
            s = 2 if to_place else 1
            o.say(f'const u32 b = (u32)(s32)({S[s]}){o.value(o.place(mode, reg, s, "a"), s)};'); o.cycles += 4
            if k == 11: o.say(f'const u32 v = A({other});'); o.sub('v', 'b', 2, False)
            else: o.say(f'A({other}) {"-" if k == 9 else "+"}= b;')
            return o
        if not to_place:
            o.say(f'const u32 b = {o.value(o.place(mode, reg, size, "a"), size)}, v = {o.value(("d", other), size)};')
            if k == 11: o.sub('v', 'b', size, False); return o
            if k in (8, 12): o.say(f'const u32 r = v {"|" if k == 8 else "&"} b;'); o.logic('r', size)
            else: (o.sub if k == 9 else o.add)('v', 'b', size)
            o.assign(('d', other), 'r', size); return o
        if mode <= 1 and (k != 11 or mode == 1): return None
        p = o.place(mode, reg, size, 'a'); o.say(f'const u32 v = {o.value(p, size)}, b = {o.value(("d", other), size)};')
        if k in (8, 11, 12): o.say(f'const u32 r = v {"|" if k == 8 else "^" if k == 11 else "&"} b;'); o.logic('r', size)
        else: (o.sub if k == 9 else o.add)('v', 'b', size)
        o.assign(p, 'r', size); return o
    return None

code = {a: translate(a) for a in found}
for a, o in code.items():
    assert not o or o.at == a + found[a][0], hex(a)

# which flags are looked at later: over all runs, until nothing changes. Where it may go anywhere: all of them
after = {}                                  # an instruction's flags that count when it is done
before = {h: frozenset() for h in names}
again = not single
while again:
    again = False
    for h, l in names.items():
        a = l[-1]; length, to, stop, goes_on = found[a]
        nexts = to + ([a + length] if goes_on else [])
        live = ALL if not nexts or not code[a] or (stop and not to) else frozenset().union(*(before.get(n, ALL) for n in nexts))
        for a in reversed(l):
            after[a] = live
            live = (live - set(code[a].sets)) | set(code[a].uses) if code[a] else ALL
        if live != before[h]: before[h] = live; again = True

def run(l):
    t, waiting = '', 0
    for i, a in enumerate(l):
        o = code[a]
        if not o:                           # as src/m68k.c does it
            t += f'    cpu->cycles -= {waiting}; PC = 0x{a:X}; step_any();\n'; waiting = 0
            continue
        live = after.get(a, ALL); waiting += o.cycles
        lines = [x[3:] if x[0] == '@' else x for x in o.lines if x[0] != '@' or x[1] in live]
        if i == len(l) - 1:
            lines += [f'cpu->cycles -= {waiting};', o.tail or f'PC = 0x{o.at:X};']
        t += f'    {{ {" ".join(lines)} }}   /* {a:X}: {data[a:o.at].hex()} */\n'
    return t

text = '/* Made by port/n3ds/tools/driver.py from the player\'s disc: not to be shared */\n'
# To know this driver again: which of its words count, and a sum of them. Not the words themselves: they are the game's
text += f'enum {{ DRIVER_END = 0x{END:X} }};\nstatic const u16 driver_counts[DRIVER_END / 32] = {{\n'
known = bytearray(END)
for a, d in found.items(): known[a:a + d[0]] = b'\1' * d[0]
taken_out = {a + i for a, n in TAKEN_OUT for i in range(0, n, 2)}
counts = [a for a in range(0, END, 2) if known[a] and word(a) and a not in taken_out]
bits = [sum(1 << i for i in range(16) if a + i * 2 in set(counts)) for a in range(0, END, 32)]
for i in range(0, len(bits), 16): text += '    ' + ' '.join(f'0x{b:X},' for b in bits[i:i + 16]) + '\n'
total = 0xCBF29CE484222325
for a in counts: total = (total ^ word(a)) * 0x100000001B3 & (1 << 64) - 1
text += f'}};\nstatic const u64 driver_sum = 0x{total:X}u;\n' + 'static const u16 driver_taken_out[] = { ' + ', '.join(f'0x{a + i:X}' for a, n in TAKEN_OUT for i in range(0, n, 2)) + ' };\n'
for h in sorted(names): text += f'static u32 run_{h:X}(void)\n{{\n{run(names[h])}    return 0x{names[h][-1]:X};\n}}\n'
text += 'static u32 (*const driver_runs[])(void) = {\n    0,\n' + ''.join(f'    run_{h:X},\n' for h in sorted(names)) + '};\n'
index = {h: i + 1 for i, h in enumerate(sorted(names))}
text += 'static const u16 driver_index[DRIVER_END / 2] = {\n' + ''.join('    ' + ' '.join(f'{index.get(a + i, 0)},' for i in range(0, 32, 2)) + '\n' for a in range(0, END, 32)) + '};\n'
print('as src/m68k.c does it:', sorted({f'{word(a):04X}' for a, o in code.items() if not o}))
to = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'gen')
os.makedirs(to, exist_ok=True)
name = 'driver_single.h' if single else 'driver.h'
open(os.path.join(to, name), 'w').write(text)
print(name, len(found), 'instructions', len(names), 'runs')
if os.environ.get('SEEN_PCS'):                      # a check of the lengths above: everything seen has to be here
    seen = {int(l.split()[0], 16) for s in range(1, 8) for l in open(os.environ['SEEN_PCS'] % s)}
    miss = sorted(seen - set(found)); print('seen and missing', len(miss), [hex(a) for a in miss[:40]])
