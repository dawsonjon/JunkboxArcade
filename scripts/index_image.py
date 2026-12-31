#!/usr/bin/env python3

import argparse
from pathlib import Path
from PIL import Image
import numpy as np
import copy
import os


def rgb888_to_rgb565(r, g, b):
    """Convert 8-bit RGB components to a 16-bit RGB565 colour."""
    pixel = ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3)
    pixel = ((pixel & 0xff00)>>8) | ((pixel&0xff)<<8)
    return pixel

def reduce_palette_contrast(palette, img):
    res = img.resize((1, 1))
    mean_r, mean_g, mean_b = res.getpixel((0, 0))

    for i in range(len(palette)//3):
        palette[i * 3] = int(palette[i * 3]*0.5 + mean_r)
        palette[i * 3+1] = int(palette[i * 3+1]*0.5 + mean_g)
        palette[i * 3+2] = int(palette[i * 3+2]*0.5 + mean_b)

    return palette

def reduce_contrast_rgb565(palette, amount=0.5):
    """
    Generate a lower-contrast RGB565 palette.

    amount = 0.0: original palette
    amount = 0.5: half contrast
    amount = 1.0: all colours become the average colour
    """

    # Extract RGB565 components
    palette = [((pixel & 0xff00)>>8) | ((pixel&0xff)<<8) for pixel in palette]
    colours = [
        ((c >> 11) & 0x1F,
         (c >> 5) & 0x3F,
         c & 0x1F)
        for c in palette
    ]

    # Calculate average component values
    avg_r = sum(c[0] for c in colours) / len(colours)
    avg_g = sum(c[1] for c in colours) / len(colours)
    avg_b = sum(c[2] for c in colours) / len(colours)

    # Move each colour towards the average
    result = []

    for r, g, b in colours:
        r = round(avg_r + (r - avg_r) * (1 - amount))
        g = round(avg_g + (g - avg_g) * (1 - amount))
        b = round(avg_b + (b - avg_b) * (1 - amount))

        result.append((r << 11) | (g << 5) | b)

    result = [((pixel & 0xff00)>>8) | ((pixel&0xff)<<8) for pixel in result]
    return result


def convert_image(input_file, output_prefix, max_colours=256):
    output_prefix_upper = output_prefix.upper()

    # Load the image and convert to RGB
    image = Image.open(input_file).convert("RGB")

    # Quantise to an indexed image with at most max_colours colours
    indexed = image.quantize(
        colors=max_colours,
        method=Image.Quantize.MEDIANCUT
    )

    width, height = indexed.size
    pixels = list(indexed.getdata())

    # Determine the number of palette entries actually needed
    num_colours = max(pixels) + 1

    # Extract the RGB888 palette
    rgb_palette = indexed.getpalette()

    # Convert the palette to RGB565
    palette = []
    for i in range(num_colours):
        r = rgb_palette[i * 3]
        g = rgb_palette[i * 3 + 1]
        b = rgb_palette[i * 3 + 2]
        palette.append(rgb888_to_rgb565(r, g, b))

    low_contrast_palette = reduce_contrast_rgb565(
        palette,
        amount=0.5
    )

    # Write a C/C++ header
    header_file = Path(f"{output_prefix}.h")

    with header_file.open("w") as f:
        f.write("#pragma once\n")
        f.write("#include <stdint.h>\n\n")

        f.write(f"#define {output_prefix_upper}_WIDTH {width}\n")
        f.write(f"#define {output_prefix_upper}_HEIGHT {height}\n")

        # 2D array of palette indices
        f.write(
            f"const uint8_t {output_prefix}"
            f"[{output_prefix_upper}_HEIGHT][{output_prefix_upper}_WIDTH] = {{\n"
        )

        if args.bu == "true":
            print("bottom up")
            for y in reversed(range(height)):
                row = pixels[y * width:(y + 1) * width]
                f.write("    {")
                f.write(", ".join(str(p) for p in row))
                f.write("},\n")
        else:
            print("top down")
            for y in range(height):
                row = pixels[y * width:(y + 1) * width]
                f.write("    {")
                f.write(", ".join(str(p) for p in row))
                f.write("},\n")

        f.write("};\n\n")

        # 1D array of RGB565 colours
        f.write(
            f"const uint16_t {output_prefix}_palette"
            "[256] = {\n"
        )


        for i in range(0, num_colours, 8):
            row = palette[i:i + 8]
            f.write("    ")
            f.write(", ".join(f"0x{c:04X}" for c in row))
            f.write(",\n")

        f.write("};\n")

        f.write(
            f"const uint16_t {output_prefix}_rc_palette"
            "[256] = {\n"
        )


        for i in range(0, num_colours, 8):
            row = low_contrast_palette[i:i + 8]
            f.write("    ")
            f.write(", ".join(f"0x{c:04X}" for c in row))
            f.write(",\n")

        f.write("};\n")

    print(f"Input:   {input_file}")
    print(f"Size:    {width} x {height}")
    print(f"Colours: {num_colours}")
    print(f"PNG:     {output_prefix}.png")
    print(f"Header:  {output_prefix}.h")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(
        description="Convert an image to indexed pixels and RGB565 palette."
    )
    parser.add_argument("input", help="Input image filename")
    parser.add_argument("bu", help="Bottom up")
    args = parser.parse_args()
    output_prefix = os.path.split(args.input)[-1].split(".")[0]
    convert_image(args.input, output_prefix, 256)
