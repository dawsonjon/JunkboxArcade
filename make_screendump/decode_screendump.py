#  _  ___  _   _____ _     _
# / |/ _ \/ | |_   _| |__ (_)_ __   __ _ ___
# | | | | | |   | | | '_ \| | '_ \ / _` / __|
# | | |_| | |   | | | | | | | | | | (_| \__ \
# |_|\___/|_|   |_| |_| |_|_|_| |_|\__, |___/
#                                  |___/
#
# Copyright (c) Jonathan P Dawson 2024
# filename: image2c.py
# description:
#
# Converts an image file into a C array
# License: MIT
#

import imageio
import numpy as np
from matplotlib import pyplot as plt
import sys

input_file = sys.argv[1]

height, width = 240, 320

def rgb565torgb(data):
    data = (data >> 8) | ((data << 8) & 0xff00)
    R5 = (data >> 11) & 0x1F
    G6 = (data >> 5) & 0x3F
    B5 = data & 0x1F
    R8 = (R5 * 255) // 31
    G8 = (G6 * 255) // 63
    B8 = (B5 * 255) // 31
    return R8, G8, B8

y = -1
x = -1
frame = 0
state = "idle"
audio = []
with open(input_file) as inf:
    for line in inf:
        print(line)
        if line.startswith("frame"):
            state = "decode_video"
            image = np.zeros((height, width, 3), dtype=np.uint8)
            y = 0
            x = 0
            continue
        elif line.startswith("audio frame"):
            state = "decode_audio"
            continue

        if(state == "decode_video"):
            if y == height-1:
                y = 0
                if x == width-1:
                    x = 0
                    print(frame)
                    imageio.imwrite("frame%u.png"%frame, image)
                    frame += 1
                else:
                    x += 1
            else:
                y += 1

            sample = line.strip()
            if not sample:
                continue
            image[y][x] = rgb565torgb(int(sample, 16))

        if(state == "decode_audio"):
            sample = line.strip()
            try:
                audio.append(int(sample))
            except ValueError:
                continue

audio = np.array(audio, dtype="int16")
with open('audio.pcm','wb') as outf:
    audio.tofile(outf)

plt.plot(audio)
plt.show()
