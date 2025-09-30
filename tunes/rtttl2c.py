#  _  ___  _   _____ _     _                 
# / |/ _ \/ | |_   _| |__ (_)_ __   __ _ ___ 
# | | | | | |   | | | '_ \| | '_ \ / _` / __|
# | | |_| | |   | | | | | | | | | | (_| \__ \
# |_|\___/|_|   |_| |_| |_|_|_| |_|\__, |___/
#                                  |___/    
#
# Copyright (c) Jonathan P Dawson 2024
# filename: rtttl2c.py
# description:
# License: MIT
#

import sys

def calculate_frequencies():
  f = 32.703 #middle C
  notes = ["c", "c#", "d", "d#", "e", "f", "f#", "g", "g#", "a", "a#", "b"]
  ratio = pow(2, 1/12)
  frequencies = {}
  for octave in [1, 2, 3, 4, 5, 6, 7, 8]:
    for note in notes:
      frequencies["%s%u"%(note, octave)] = round(f)
      f *= ratio
  return frequencies
frequencies = calculate_frequencies()

def sanitise_name(name):
  new_name = []
  for c in name:
    if c.isalpha():
      new_name.append(c)
  return "".join(new_name)

def parse_rtttl(rtttl, output_file):
  title, header, body = rtttl.split(":")
  title = title.strip()
   
  header_dict = {"o":6, "b":63, "d":4}
  for key_value in header.split(","):
    key, value = key_value.split("=")
    key = key.strip()
    value = value.strip()
    header_dict[key.lower()] = value.lower()


  output_file.write("const note_t %s[] = {\n"%sanitise_name(title))
  num_notes = 0
  for note in body.split(","):
    note = note.strip()
    if not note:
      break

    duration = ""
    dotted = False

    while note and note[0].isdigit():
      duration += note[0]
      note = note[1:]
    if duration:
      duration = int(duration)
    else:
      duration = int(header_dict["d"])

    if note and note[0]==".":
      dotted = True
      note = note[1:]
    
    pitch = note[0]
    note = note[1:]
    if note and note[0] == "#":
      pitch += "#"
      note = note[1:]

    if note and note[0]==".":
      dotted = True
      note = note[1:]

    if note and note[0].isdigit():
      octave = int(note[0])
      note = note[0]
    else:
      octave = int(header_dict["o"])

    if note and note[0]==".":
      dotted = True
      note = note[1:]

    #convert duration to samples
    if dotted:
      print(duration)
      duration = (60*3*4)/(duration*int(header_dict["b"]))
      duration = int(round(duration / 0.05))
      print(duration)
    else:
      print(duration)
      duration = (60*4)/(duration*int(header_dict["b"]))
      duration = int(round(duration / 0.05))
      print(duration)

    #convert pitch to frequency
    frequency = frequencies.get("%s%u"%(pitch, octave), 0)

    output_file.write("{%u, %u},//%s%u\n"%(frequency, duration, pitch, octave))
    num_notes += 1

  output_file.write("};\n")

  return sanitise_name(title), num_notes

with open("tunes.h", "w") as output_file: 
  output_file.write('struct note_t {uint16_t pitch_Hz; uint32_t duration_frames;};\n')
  titles_num_notes = []
  with open(sys.argv[1], "r") as input_file:
    rtttl = input_file.read()
    titles_num_notes = parse_rtttl(rtttl, output_file)
