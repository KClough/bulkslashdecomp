"""The icon: a lightning bolt in front of a robot's dark shape, on blue and red. Drawn for this port, nothing of it is from the game.

    python3 port/tools/icon.py [picture.png]

It writes Android's drawables and port/icon.ico (both are committed); with a name also a picture to look at. Needs Pillow.
Shapes are on Android's 108 x 108: launchers cut a circle or a rounded square of about 72 out of the middle."""
import os
import sys

from PIL import Image, ImageChops, ImageDraw

PORT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BLUE, RED, YELLOW, GOLD, DARK = "#1E56E0", "#DC2236", "#FFE028", "#FF9C10", "#0A1230"

BACK = [(BLUE, [(0, 0), (108, 0), (108, 108), (0, 108)]), (RED, [(88, 0), (108, 0), (108, 108), (20, 108)])]
BOLT = [(77, 27), (41, 53), (52, 55), (35, 80), (70, 52), (58, 50)]
SHINE = [(77, 27), (41, 53), (55, 54), (35, 80), (65, 53), (53, 51)]


def both(points):
    """A shape at the right of the middle, and the same at the left"""
    return [[(54 + x, y) for x, y in points], [(54 - x, y) for x, y in points]]


ROBOT = (both([(8, 33), (17, 17), (20, 19), (17, 33)])                                         # the wings, folded behind it
         + both([(0, 17), (2.5, 17.5), (4.6, 21), (4, 26.5), (2, 29), (0, 29)])                   # a narrow head
         + both([(0, 28), (3, 28), (4, 31), (12, 32), (13, 38), (8.5, 44), (4.5, 51), (0, 53)])   # chest to waist
         + both([(11, 30), (17, 28), (22, 32), (22.5, 38), (19, 42), (13, 38)])                 # shoulders
         + both([(17, 39), (21, 38), (23, 49), (20.5, 51)])                                 # upper arms
         + [[(29, 50), (35, 49), (35, 60), (32.5, 68), (29.5, 67), (27.5, 58)]]                 # a hand, and a long gun
         + [[(73.5, 49), (79, 48), (82, 57), (81.5, 68), (80, 68), (79.5, 83), (77, 83), (76.5, 68), (74, 67)]]
         + both([(0, 51), (6, 51), (9, 56), (3, 61), (0, 59)])                                  # hips
         + both([(3, 57), (9, 54), (13, 67), (12, 71), (7, 70)])                                # thighs
         + both([(7.5, 69), (12.5, 68), (16, 76), (15.5, 85), (20, 90), (9.5, 90), (11, 84)]))  # shins and feet
VISOR = [(50.8, 21.5), (57.2, 21.5), (56.4, 24), (51.6, 24)]


def smaller(points):
    """So that a round icon has all of it"""
    return [(round(54 + (x - 54) * 0.93, 2), round(54 + (y - 54) * 0.92, 2)) for x, y in points]


def widths():
    """What is drawn, from behind: color, points, the width of the line around it"""
    for color, points in BACK:
        yield color, points, 0
    for points in ROBOT:
        yield DARK, smaller(points), 1.2                     # round corners
    yield YELLOW, smaller(VISOR), 0
    yield DARK, BOLT, 3.4
    yield GOLD, BOLT, 0
    yield YELLOW, SHINE, 0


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
