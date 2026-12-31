//  _  ___  _   _____ _     _
// / |/ _ \/ | |_   _| |__ (_)_ __   __ _ ___
// | | | | | |   | | | '_ \| | '_ \ / _` / __|
// | | |_| | |   | | | | | | | | | | (_| \__ \.
// |_|\___/|_|   |_| |_| |_|_|_| |_|\__, |___/.
//                                  |___/.
//
// Copyright (c) Jonathan P Dawson 2025
// filename: sounds.h
// description: Sound synthesiser
// License: MIT
//

#ifndef _SOUNDS_H__
#define _SOUNDS_H__

#include "PWMAudio.h"
#include <cstdint>
#include <deque>
#include <vector>

static const uint8_t sin_wave = 0;
static const uint8_t triangle_wave = 1;
static const uint8_t sawtooth_wave = 2;
static const uint8_t square_wave = 3;

static const uint16_t audio_buffer_length = 400u; // 50ms
static const uint16_t sample_rate_Hz = 8000u;     // 50ms

struct note_t
{
  uint16_t pitch_Hz;
  uint16_t duration_frames;
};

class c_noise
{

  uint32_t m_num_samples = 0;
  uint32_t m_half_time_samples = 0;
  int32_t m_envelope = 0;
  int32_t m_alpha = 0;
  uint32_t m_sample_num = 0;
  int16_t m_x = 0;
  uint8_t m_quantisation;
  uint8_t m_repeat;
  uint8_t m_repeat_count;
  uint8_t m_amplitude = 0;

public:
  c_noise(uint32_t time_ms, uint8_t quantisation, uint8_t repeat, uint16_t half_time_ms,
          uint8_t amplitude);
  int16_t get_sample();
  bool is_alive();
};

class c_tone
{

  uint32_t m_num_samples = 0;
  uint32_t m_sample_num = 0;
  uint32_t m_envelope = 0;
  int32_t m_alpha = 0;
  uint32_t m_step1 = 0;
  uint32_t m_step2 = 0;
  uint32_t m_phase = 0;
  uint8_t m_waveform_type = 0;
  uint8_t m_amplitude = 0;

public:
  c_tone(uint16_t frequency, uint16_t frequency2, uint32_t time_ms, uint16_t half_time_ms,
         uint8_t waveform_type, uint8_t amplitude);
  int16_t get_sample();
  bool is_alive();
};

class c_sound_generator
{

  double m_Fs_Hz;
  uint32_t m_phase;
  uint32_t m_residue_f16;
  uint16_t m_audio_buffer[2][audio_buffer_length];
  PWMAudio m_audio_output;
  uint8_t m_ping_pong = 0;

public:
  std::deque<c_tone> tones;
  std::vector<c_noise> noises;

  // call this at least every 50ms. will block until next 50ms boundary
  void run();
  c_sound_generator(uint32_t cpu_frequency);
};

enum e_track_state
{
  stop,
  play,
  repeat
};

class c_track
{

  c_sound_generator& m_sound_generator;
  uint16_t m_timer;
  uint16_t m_note_idx;
  const note_t* m_notes;
  uint16_t m_num_notes;
  uint8_t m_waveform_type;
  e_track_state m_state = stop;
  uint8_t m_amplitude;

public:
  c_track(c_sound_generator& sound_generator, const note_t* notes, const uint16_t num_notes,
          uint8_t waveform_type, uint8_t amplitude);
  void run();
  void play();
  void repeat();
};

#endif
