
from PIL import Image, ImageDraw, ImageFont
import os
import math

WIDTH = 20
HEIGHT = 26

OUT_DIR = "mahjong_tiles"
os.makedirs(OUT_DIR, exist_ok=True)

# Colours
IVORY = (245, 239, 215)
BORDER = (125, 115, 95)
SHADOW = (75, 70, 60)
BLACK = (25, 25, 25)
RED = (190, 35, 35)
GREEN = (20, 110, 65)
BLUE = (35, 80, 160)

# Tile faces: 0-8 circles, 9-17 bamboo,
# 18-26 characters, 27-33 honours,
# 34-41 flowers and seasons.

def make_tile(index):
    img = Image.new("RGBA", (WIDTH, HEIGHT),
                    (0, 0, 0, 0))

    draw = ImageDraw.Draw(img)

    # Tile body
    draw.rounded_rectangle(
        (0, 0, WIDTH-1, HEIGHT-1),
        radius=2, fill=IVORY,
        outline=BORDER, width=1
    )

    # Symbol area
    cx, cy = 9, 12

    if index < 9:

        if index == 0:
            draw.ellipse( (cx-4, cy-4, cx+4, cy+4), fill=BLUE)
            draw.ellipse( (cx-2, cy-2, cx+2, cy+2), fill=IVORY)
        elif index == 1:
            draw.ellipse( (cx-3, cy-3-5, cx+3, cy+3-5), fill=BLUE)
            draw.ellipse( (cx-3, cy-3+5, cx+3, cy+3+5), fill=BLUE)
        elif index == 2:
            draw.ellipse( (cx-2-3, cy-2-6, cx+2-3, cy+2-6), fill=BLUE)
            draw.ellipse( (cx-2,   cy-2+0, cx+2+0, cy+2+0), fill=RED)
            draw.ellipse( (cx-2+3, cy-2+6, cx+2+3, cy+2+6), fill=BLUE)
        elif index == 3:
            draw.ellipse( (cx-2-3, cy-2-6, cx+2-3, cy+2-6), fill=BLUE)
            draw.ellipse( (cx-2+4, cy-2-6, cx+2+4, cy+2-6), fill=BLUE)
            draw.ellipse( (cx-2-3, cy-2+6, cx+2-3, cy+2+6), fill=BLUE)
            draw.ellipse( (cx-2+4, cy-2+6, cx+2+4, cy+2+6), fill=BLUE)
        elif index == 4:
            draw.ellipse( (cx-2-3, cy-2-6, cx+2-3, cy+2-6), fill=BLUE)
            draw.ellipse( (cx-2+4, cy-2-6, cx+2+4, cy+2-6), fill=BLUE)
            draw.ellipse( (cx-2+0, cy-2+0, cx+2+0, cy+2+0), fill=RED)
            draw.ellipse( (cx-2-3, cy-2+6, cx+2-3, cy+2+6), fill=BLUE)
            draw.ellipse( (cx-2+4, cy-2+6, cx+2+4, cy+2+6), fill=BLUE)
        elif index == 5:
            draw.ellipse( (cx-2-3, cy-2-6, cx+2-3, cy+2-6), fill=BLUE)
            draw.ellipse( (cx-2+3, cy-2-6, cx+2+3, cy+2-6), fill=BLUE)
            draw.ellipse( (cx-2-3, cy-2+3, cx+2-3, cy+2+3), fill=RED)
            draw.ellipse( (cx-2+3, cy-2+3, cx+2+3, cy+2+3), fill=RED)
            draw.ellipse( (cx-2-3, cy-2+7, cx+2-3, cy+2+7), fill=RED)
            draw.ellipse( (cx-2+3, cy-2+7, cx+2+3, cy+2+7), fill=RED)
        elif index == 6:
            draw.ellipse( (cx-2-5, cy-2-6, cx+2-5, cy+2-6), fill=BLUE)
            draw.ellipse( (cx-2-0, cy-2-4, cx+2-0, cy+2-4), fill=BLUE)
            draw.ellipse( (cx-2+5, cy-2-2, cx+2+5, cy+2-2), fill=BLUE)
            draw.ellipse( (cx-2-3, cy-2+3, cx+2-3, cy+2+3), fill=RED)
            draw.ellipse( (cx-2+3, cy-2+3, cx+2+3, cy+2+3), fill=RED)
            draw.ellipse( (cx-2-3, cy-2+7, cx+2-3, cy+2+7), fill=RED)
            draw.ellipse( (cx-2+3, cy-2+7, cx+2+3, cy+2+7), fill=RED)
        elif index == 7:
            draw.ellipse( (cx-2-4, cy-2-6, cx+2-4, cy+2-6), fill=BLUE)
            draw.ellipse( (cx-2+4, cy-2-6, cx+2+4, cy+2-6), fill=BLUE)
            draw.ellipse( (cx-2-4, cy-2-2, cx+2-4, cy+2-2), fill=BLUE)
            draw.ellipse( (cx-2+4, cy-2-2, cx+2+4, cy+2-2), fill=BLUE)
            draw.ellipse( (cx-2-4, cy-2+2, cx+2-4, cy+2+2), fill=BLUE)
            draw.ellipse( (cx-2+4, cy-2+2, cx+2+4, cy+2+2), fill=BLUE)
            draw.ellipse( (cx-2-4, cy-2+6, cx+2-4, cy+2+6), fill=BLUE)
            draw.ellipse( (cx-2+4, cy-2+6, cx+2+4, cy+2+6), fill=BLUE)
        elif index == 8:
            draw.ellipse( (cx-2-5, cy-2-6, cx+2-5, cy+2-6), fill=BLUE)
            draw.ellipse( (cx-2-0, cy-2-6, cx+2-0, cy+2-6), fill=BLUE)
            draw.ellipse( (cx-2+5, cy-2-6, cx+2+5, cy+2-6), fill=BLUE)
            draw.ellipse( (cx-2-5, cy-2+0, cx+2-5, cy+2+0), fill=RED)
            draw.ellipse( (cx-2-0, cy-2+0, cx+2-0, cy+2+0), fill=RED)
            draw.ellipse( (cx-2+5, cy-2+0, cx+2+5, cy+2+0), fill=RED)
            draw.ellipse( (cx-2-5, cy-2+6, cx+2-5, cy+2+6), fill=BLUE)
            draw.ellipse( (cx-2+0, cy-2+6, cx+2+0, cy+2+6), fill=BLUE)
            draw.ellipse( (cx-2+5, cy-2+6, cx+2+5, cy+2+6), fill=BLUE)

    elif index < 18:
        # Bamboo suit

        if index == 9:
            draw.line( (cx, cy-3, cx, cy+3), fill=GREEN, width=2)
        elif index == 10:
            draw.line( [(cx, cy-6), (cx, cy-2)], fill=GREEN, width=2)
            draw.line( [(cx, cy+2), (cx, cy+6)], fill=GREEN, width=2)
        elif index == 11:
            draw.line( (cx+0, cy-6, cx+0, cy-2), fill=GREEN, width=2)
            draw.line( (cx-3, cy+2, cx-3, cy+6), fill=GREEN, width=2)
            draw.line( (cx+3, cy+2, cx+3, cy+6), fill=GREEN, width=2)
        elif index == 12:
            draw.line( (cx-3, cy-6, cx-3, cy-2), fill=GREEN, width=2)
            draw.line( (cx+3, cy-6, cx+3, cy-2), fill=GREEN, width=2)
            draw.line( (cx-3, cy+2, cx-3, cy+6), fill=GREEN, width=2)
            draw.line( (cx+3, cy+2, cx+3, cy+6), fill=GREEN, width=2)
        elif index == 13:
            draw.line( (cx-3, cy-6, cx-3, cy-2), fill=GREEN, width=2)
            draw.line( (cx+3, cy-6, cx+3, cy-2), fill=GREEN, width=2)
            draw.line( (cx+0, cy-2, cx+0, cy+2), fill=RED, width=2)
            draw.line( (cx-3, cy+2, cx-3, cy+6), fill=GREEN, width=2)
            draw.line( (cx+3, cy+2, cx+3, cy+6), fill=GREEN, width=2)
        elif index == 14:
            draw.line( (cx-3, cy-6, cx-3, cy-2), fill=GREEN, width=2)
            draw.line( (cx+3, cy-6, cx+3, cy-2), fill=GREEN, width=2)
            draw.line( (cx-3, cy-2, cx-3, cy+2), fill=GREEN, width=2)
            draw.line( (cx+3, cy-2, cx+3, cy+2), fill=GREEN, width=2)
            draw.line( (cx-3, cy+2, cx-3, cy+6), fill=GREEN, width=2)
            draw.line( (cx+3, cy+2, cx+3, cy+6), fill=GREEN, width=2)
        elif index == 15:
            draw.line( (cx-0, cy-8, cx-0, cy-4), fill=RED, width=2)
            draw.line( (cx-0, cy-2, cx-0, cy+2), fill=GREEN, width=2)
            draw.line( (cx-3, cy-2, cx-3, cy+2), fill=GREEN, width=2)
            draw.line( (cx+3, cy-2, cx+3, cy+2), fill=GREEN, width=2)
            draw.line( (cx-0, cy+4, cx-0, cy+8), fill=GREEN, width=2)
            draw.line( (cx-3, cy+4, cx-3, cy+8), fill=GREEN, width=2)
            draw.line( (cx+3, cy+4, cx+3, cy+8), fill=GREEN, width=2)
        elif index == 16:
            draw.line( (cx-3, cy-8, cx-3, cy-4), fill=GREEN, width=2)
            draw.line( (cx+3, cy-8, cx+3, cy-4), fill=GREEN, width=2)
            draw.line( (cx-0, cy-2, cx-0, cy+2), fill=GREEN, width=2)
            draw.line( (cx-3, cy-2, cx-3, cy+2), fill=GREEN, width=2)
            draw.line( (cx+3, cy-2, cx+3, cy+2), fill=GREEN, width=2)
            draw.line( (cx-0, cy+4, cx-0, cy+8), fill=GREEN, width=2)
            draw.line( (cx-3, cy+4, cx-3, cy+8), fill=GREEN, width=2)
            draw.line( (cx+3, cy+4, cx+3, cy+8), fill=GREEN, width=2)
        elif index == 17:
            draw.line( (cx+0, cy-8, cx+0, cy-4), fill=RED, width=2)
            draw.line( (cx-3, cy-8, cx-3, cy-4), fill=GREEN, width=2)
            draw.line( (cx+3, cy-8, cx+3, cy-4), fill=GREEN, width=2)
            draw.line( (cx-0, cy-2, cx-0, cy+2), fill=RED, width=2)
            draw.line( (cx-3, cy-2, cx-3, cy+2), fill=GREEN, width=2)
            draw.line( (cx+3, cy-2, cx+3, cy+2), fill=GREEN, width=2)
            draw.line( (cx-0, cy+4, cx-0, cy+8), fill=RED, width=2)
            draw.line( (cx-3, cy+4, cx-3, cy+8), fill=GREEN, width=2)
            draw.line( (cx+3, cy+4, cx+3, cy+8), fill=GREEN, width=2)


    elif index < 27:
        # Characters suit
        colour = RED

        draw.rectangle(
            (4, 5, 12, 17),
            outline=colour, width=1
        )
        draw.line(
            (5, 8, 11, 8),
            fill=colour, width=1
        )
        draw.line(
            (5, 12, 11, 12),
            fill=colour, width=1
        )
        draw.line(
            (5, 15, 11, 15),
            fill=colour, width=1
        )

    elif index < 34:
        # Winds and dragons
        colours = [RED, GREEN, BLUE,
                   RED, GREEN, BLUE, RED]

        colour = colours[index - 27]

        draw.rectangle(
            (4, 5, 12, 17),
            outline=colour, width=1
        )
        draw.line(
            (4, 11, 12, 11),
            fill=colour, width=1
        )

    else:
        # Flowers and seasons
        colour = [
            RED, GREEN, BLUE, RED,
            GREEN, BLUE, RED, GREEN
        ][index - 34]

        for angle in range(0, 360, 90):
            a = math.radians(angle)
            px = cx + int(3 * math.cos(a))
            py = cy + int(3 * math.sin(a))

            draw.ellipse(
                (px-2, py-2, px+2, py+2),
                fill=colour
            )

        draw.ellipse(
            (cx-1, cy-1, cx+1, cy+1),
            fill=IVORY
        )

    return img


# Generate all 42 tile faces
for i in range(42):
    img = make_tile(i)

    filename = os.path.join(
        OUT_DIR, f"tile_{i:02d}.png"
    )

    img.save(filename)

print("Generated 42 Mahjong tile images.")

