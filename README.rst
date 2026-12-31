Junkbox Arcade
==============

.. image::  images/circuit.png

Junkbox Arcade is a tiny retro-style game console built around a Raspberry Pi Pico, using only common “junk drawer” parts like an SPI TFT display and a few buttons. It includes a lightweight C++ graphics engine, simple audio synthesis, and a breadboard-friendly design that makes it easy to assemble, hack on, and extend. Whether you’re just getting started with the Pico or you want a fun platform for experimenting with small games and graphics, this project gives you a compact, approachable way to explore it all.

Documentation
-------------

For technical details refer to the `technical documentation <https://101-things.readthedocs.io/en/latest/junkbox_arcade.html>`__.

3D-Printed Enclosure
--------------------

A 3D printed enclosure can be found `here <https://github.com/dawsonjon/JunkboxArcade/tree/main/enclosure>`__, including stl files and FreeCAD design files.


Install Arduino Pico
--------------------

JunkboxArcade is written in pure C++, with a demo application is provided as an `Arduino sketch <https://github.com/dawsonjon/JunkboxArcade/tree/main/invaderoids>`__. The `Arduino Pico <https://github.com/earlephilhower/arduino-pico>`__ port by Earle Philhower is probably the easiest way to install and configure a C++ development environment for the Raspberry Pi Pico. Its possible to install the tool and get up-and running with example applications in just a few minutes. Refer to the `installation instructions <https://github.com/earlephilhower/arduino-pico?tab=readme-ov-file#installing-via-arduino-boards-manager>`__ and the `online documentation <https://arduino-pico.readthedocs.io/en/latest/>`__ to get started.


Update!
-------

Five additional games added:

+ Chess (wrapper for micromax chess by H.G.Muller).
+ Tetroids (tetris clone).
+ Snake.
+ Mahjong Solitaire.
+ TerrorForm (turns based artillery game).

For more details see `part 2 of the docs <https://101-things.readthedocs.io/en/latest/junkbox_arcade_part2.html>`__.

Adding Touch Capability
-----------------------

The ILI 9341 display's available in two flavours: with or without touchscreen capability. If your display has the touchscreen option, you can enable it using this simple circuit.

.. image:: images/touchscreen_circuit.png

I've shared the SPI bus between the display and the touchscreen controller, reducing the number of IO pins consumed. The driver automatically changes the SPI speed when it switches between the two. If you don't have the touch controller in your display, the games will still work using the buttons. These types of touchscreens work best if they are calibrated. The calibration process starts the first time the firmware is used, and the calibration settings are stored in flash, so you don't need to repeat it.



Credits
-------

This project uses the following libraries:

+ `ILI934X display driver by Darren Horrocks. <https://github.com/bizzehdee/pico-libs/tree/master/src/common/ili934x>`__
+ `The excellent 133-line Micromax Chessimplementation  by HG Müller <https://home.hccnet.nl/h.g.muller/max-src2.html>`_

