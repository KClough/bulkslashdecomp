"""The icon: a robot's dark shape in front of a lightning bolt, on blue and red. Drawn for this port, nothing of it is from the game.

    python3 port/tools/icon.py [picture.png]

It writes Android's drawables and port/icon.ico (both are committed); with a name also a picture to look at. Needs Pillow.
Shapes are on Android's 108 x 108: launchers cut a circle or a rounded square of about 72 out of the middle."""
import os
import sys

from PIL import Image, ImageChops, ImageDraw

PORT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BLUE, RED, YELLOW, GOLD, DARK = "#1E56E0", "#DC2236", "#FFE028", "#FF9C10", "#0A1230"

BACK = [(BLUE, [(0, 0), (108, 0), (108, 108), (0, 108)]), (RED, [(88, 0), (108, 0), (108, 108), (20, 108)])]
BOLT = [(72, 10), (24, 60), (44, 60), (22, 98), (86, 46), (65, 46), (92, 10)]


def both(points):
    """A shape at the right of the middle, and the same at the left"""
    return [[(54 + x, y) for x, y in points], [(54 - x, y) for x, y in points]]


ROBOT = (both([(0, 32), (4, 32), (6.5, 35), (6.5, 40), (0, 40)])                                # a flat head, low between the shoulders
         + both([(0, 41), (12, 41), (13, 48), (7, 56), (7, 61), (0, 61)])                       # body
         + both([(11, 36), (19, 35), (24, 40), (23, 49), (13, 49)])                             # shoulders
         + [[(31, 48), (39, 48), (39, 62), (36, 66), (32, 65), (30, 60)]]                       # an arm, and the one with the cannon
         + [[(69, 48), (77, 48), (78, 56), (82, 56), (82, 74), (79, 74), (79, 79), (74, 79), (74, 74), (70, 74), (70, 56)]]
         + both([(1.5, 60), (8, 59), (15, 68), (12.5, 73), (16, 83), (18, 87), (5, 87), (8, 74), (7, 70)]))    # legs
VISOR = [(48.5, 35.5), (59.5, 35.5), (58.5, 38), (49.5, 38)]
ROBOT, (VISOR,) = ([[(round(54 + (x - 55) * 0.88, 2), round(55 + (y - 59) * 0.88, 2)) for x, y in s] for s in part] for part in (ROBOT, [VISOR]))


def widths():
    """What is drawn, from behind: color, points, the width of the line around it"""
    for color, points in BACK:
        yield color, points, 0
    yield GOLD, BOLT, 0
    yield YELLOW, [(72, 10), (24, 60), (48, 60), (34, 85), (75, 50), (59, 50), (88, 10)], 0
    for points in ROBOT:
        yield DARK, points, 1.2                     # round corners
    yield YELLOW, VISOR, 0


def android(shapes):
    out = ['<?xml version="1.0" encoding="utf-8"?>', "<!-- Made by port/tools/icon.py -->",
           '<vector xmlns:android="http://schemas.android.com/apk/res/android"',
           '    android:width="108dp" android:height="108dp" android:viewportWidth="108" android:viewportHeight="108">']
    for color, points, line in shapes:
        path = "M" + " L".join(f"{x:g},{y:g}" for x, y in points) + " Z"
        around = f' android:strokeColor="{color}" android:strokeWidth="{line:g}" android:strokeLineJoin="round"' if line else ""
        out.append(f'    <path android:fillColor="{color}"{around} android:pathData="{path}" />')
    return "\n".join(out + ["</vector>", ""])


def picture(size, cut=18, corner=0.2):
    """The middle, with round corners"""
    big = size * max(4, 1024 // size)
    each = big / (108 - 2 * cut)
    image = Image.new("RGBA", (big, big))
    draw = ImageDraw.Draw(image)
    for color, points, line in widths():
        at = [((x - cut) * each, (y - cut) * each) for x, y in points]
        draw.polygon(at, fill=color)
        half = line * each / 2
        if line:
            draw.line(at + at[:1], fill=color, width=round(line * each))
            for x, y in at:
                draw.ellipse((x - half, y - half, x + half, y + half), fill=color)
    mask = Image.new("L", (big, big))
    ImageDraw.Draw(mask).rounded_rectangle((0, 0, big - 1, big - 1), corner * big, fill=255)
    image.putalpha(ImageChops.multiply(image.getchannel("A"), mask))
    return image.resize((size, size), Image.LANCZOS)


def main():
    res = os.path.join(PORT, "android", "app", "src", "main", "res", "drawable")
    shapes = list(widths())
    for name, part in (("background", shapes[:len(BACK)]), ("foreground", shapes[len(BACK):])):
        with open(os.path.join(res, f"ic_launcher_{name}.xml"), "w", newline="\n") as f:
            f.write(android(part))
    sizes = [256, 128, 64, 48, 40, 32, 24, 20, 16]
    pictures = [picture(s, 14 if s > 48 else 17) for s in sizes]
    pictures[0].save(os.path.join(PORT, "icon.ico"), sizes=[(s, s) for s in sizes], append_images=pictures[1:])
    if len(sys.argv) > 1:
        sheet = Image.new("RGBA", (1120, 540), "#808890")
        x = 14
        for image in (picture(512, 14), picture(256, 18, 0.5), picture(96, 18, 0.5), picture(48, 17), picture(32, 17), picture(16, 17)):
            sheet.alpha_composite(image, (x, 14))
            x += image.width + 14
        sheet.save(sys.argv[1])


main()
