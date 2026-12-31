//  _  ___  _   _____ _     _
// / |/ _ \/ | |_   _| |__ (_)_ __   __ _ ___
// | | | | | |   | | | '_ \| | '_ \ / _` / __|
// | | |_| | |   | | | | | | | | | | (_| \__ \.
// |_|\___/|_|   |_| |_| |_|_|_| |_|\__, |___/.
//                                  |___/.
//
// Copyright (c) Jonathan P Dawson 2025
// filename: ram_monitor.h
// description: A utility to monitor stack and heap usage
// License: MIT
//

#pragma once
#include <Arduino.h>
#include <malloc.h>

// ---------------------------------------------------------
// RP2040 RAM Monitor
// Works with Earle Philhower Arduino-Pico core
// ---------------------------------------------------------

extern "C" {
extern char __StackLimit; // bottom of stack (low address)
extern char __StackTop;   // top of stack   (high address)
extern char __end__;      // start of heap
char* sbrk(int);
}

#define STACK_PAINT_BYTE 0xAA

class RamMonitor
{
public:
  // Call once early in setup()
  static void paintStack()
  {
    uint8_t* stackBottom = (uint8_t*)&__StackLimit;

    // get current stack pointer
    uint8_t* stackTop;
    asm volatile("mov %0, sp" : "=r"(stackTop));

    // paint from SP down to bottom
    while (stackTop > stackBottom) {
      *(--stackTop) = 0xAA;
    }
  }

  // -------- Stack Measurement --------
  static size_t stackTotal() { return (size_t)(&__StackTop - &__StackLimit); }

  static size_t stackUsed()
  {
    uint8_t* p = (uint8_t*)&__StackLimit;
    uint8_t* end = (uint8_t*)&__StackTop;
    while (p < end && *p == STACK_PAINT_BYTE)
      p++;
    return (size_t)(end - p);
  }

  static size_t stackFree() { return stackTotal() - stackUsed(); }

  // -------- Heap Measurement --------

  // Total heap allocated by user
  static size_t heapUsed()
  {
    struct mallinfo mi = mallinfo();
    return mi.uordblks;
  }

  // Free inside heap allocator
  static size_t heapFree()
  {
    struct mallinfo mi = mallinfo();
    return mi.fordblks;
  }

  // Distance from end of heap to current stack (overall remaining RAM)
  static size_t ramFree()
  {
    char stack;
    char* heapEnd = sbrk(0);
    return &stack - heapEnd;
  }

  // Debug print all metrics
  static void printStats(Stream& out = Serial)
  {
    out.println(F("---- RP2040 RAM Monitor ----"));
    out.print(F("Heap used:     "));
    out.println(heapUsed());
    out.print(F("Heap free:     "));
    out.println(heapFree());
    out.print(F("Stack used:    "));
    out.println(stackUsed());
    out.print(F("Stack free:    "));
    out.println(stackFree());
    out.print(F("Total RAM free:"));
    out.println(ramFree());
    out.println();
  }
};
