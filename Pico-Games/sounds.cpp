//  _  ___  _   _____ _     _
// / |/ _ \/ | |_   _| |__ (_)_ __   __ _ ___
// | | | | | |   | | | '_ \| | '_ \ / _` / __|
// | | |_| | |   | | | | | | | | | | (_| \__ \.
// |_|\___/|_|   |_| |_| |_|_|_| |_|\__, |___/.
//                                  |___/.
//
// Copyright (c) Jonathan P Dawson 2025
// filename: sounds.cpp
// description: Sound Synthesiser
// License: MIT
//

#include "sounds.h"
#include <algorithm>
#include <cmath>
// #include "Arduino.h"

// simple pseudo-random generator (fast, no stdlib overhead)
static uint32_t lfsr = 0xACE1u;
static uint32_t lfsr_rand()
{
  lfsr ^= lfsr >> 7;
  lfsr ^= lfsr << 9;
  lfsr ^= lfsr >> 13;
  return lfsr;
}

// Use lokkup tables for waveforms
int16_t waveform[4][1024];

c_noise ::c_noise(uint32_t time_ms, uint8_t quantisation, uint8_t repeat, uint16_t half_time_ms,
                  uint8_t amplitude)
    : m_quantisation(quantisation), m_repeat(repeat), m_amplitude(amplitude)
{
  m_num_samples = (sample_rate_Hz * time_ms / 1000);
  m_sample_num = 0;
  m_repeat_count = 0;
  uint32_t half_time_samples = (sample_rate_Hz * half_time_ms / 1000);
  m_envelope = 16384;
  m_alpha = 16384 * pow(0.5, 1.0 / half_time_samples);
}

int16_t c_noise ::get_sample()
{
  if (m_sample_num < m_num_samples) {
    if (m_repeat_count == (m_repeat - 1)) {
      m_x = lfsr_rand() << (16 - m_quantisation);
      m_repeat_count = 0;
    } else {
      m_repeat_count++;
    }
    m_envelope = (m_envelope * m_alpha) >> 14;
    int16_t sample = (int32_t)m_x * m_envelope >> 14;
    m_sample_num++;
    return sample >> m_amplitude;
  }
  return 0;
}

bool c_noise ::is_alive()
{
  return m_sample_num < m_num_samples;
}

c_tone ::c_tone(uint16_t frequency, uint16_t frequency2, uint32_t time_ms, uint16_t half_time_ms,
                uint8_t waveform_type, uint8_t amplitude)
    : m_waveform_type(waveform_type), m_amplitude(amplitude)
{
  m_num_samples = (sample_rate_Hz * time_ms / 1000);
  uint32_t half_time_samples = (sample_rate_Hz * half_time_ms / 1000);
  m_envelope = 16384;
  m_alpha = 16384 * pow(0.5, 1.0 / half_time_samples);
  m_step1 = (static_cast<uint64_t>(frequency) << 32) / sample_rate_Hz;
  m_step2 = (static_cast<uint64_t>(frequency2) << 32) / sample_rate_Hz;
}

int16_t c_tone ::get_sample()
{
  if (m_sample_num < m_num_samples) {
    m_envelope = (m_envelope * m_alpha) >> 14;
    int16_t sample = (int32_t)waveform[m_waveform_type][m_phase >> 22] * m_envelope >> 14;
    uint32_t step =
        m_step1 + (m_sample_num * ((int64_t)m_step2 - (int64_t)m_step1)) / (int64_t)m_num_samples;
    m_phase += step;
    m_sample_num++;
    return sample >> m_amplitude;
  }
  return 0;
}

bool c_tone ::is_alive()
{
  return m_sample_num < m_num_samples;
}

// call this at least every 50ms. will block until next 50ms boundary
void c_sound_generator ::run()
{

  while (tones.size() > 4) {
    tones.pop_front();
  }

  // Serial.println("audio frame");
  for (uint16_t idx = 0; idx < audio_buffer_length; ++idx) {

    int32_t sample = 0;

    for (auto& tone : tones) {
      sample += tone.get_sample();
    }

    for (auto& noise : noises) {
      sample += noise.get_sample();
    }

    if (sample > 32767)
      sample = 32767;
    if (sample < -32767)
      sample = -32767;
    uint16_t scaled_sample = ((sample + 32767) >> 5);
    m_audio_buffer[m_ping_pong][idx] = scaled_sample;
    // Serial.println(scaled_sample);
  }

  tones.erase(std::remove_if(tones.begin(), tones.end(), [](c_tone& e) { return !e.is_alive(); }),
              tones.end());

  noises.erase(
      std::remove_if(noises.begin(), noises.end(), [](c_noise& e) { return !e.is_alive(); }),
      noises.end());

  m_audio_output.output_samples(m_audio_buffer[m_ping_pong], audio_buffer_length);
  m_ping_pong ^= 1;
}

c_sound_generator ::c_sound_generator(uint32_t cpu_frequency)
{
  m_phase = 0;
  m_residue_f16 = 0;
  m_audio_output.begin(0, sample_rate_Hz, cpu_frequency);

  // waveform 0 sin wave
  for (uint16_t idx = 0; idx < 1024; ++idx) {
    waveform[sin_wave][idx] = round(32767.0f * sin(2.0f * idx * M_PI / 1024.0f));
  }

  // waveform 1 triangle wave
  for (uint16_t idx = 0; idx < 512; ++idx) {
    waveform[triangle_wave][idx] = idx * 65534.0f / 511.0f - 32767.0f;
  }
  for (uint16_t idx = 0; idx < 512; ++idx) {
    waveform[triangle_wave][idx + 512] = 32767.0f - idx * 65534.0f / 511.0f;
  }

  // waveform 2 sawtooth wave
  for (uint16_t idx = 0; idx < 1024; ++idx) {
    waveform[sawtooth_wave][idx] = 32767.0f - idx * 65534.0f / 511.0f;
  }

  // waveform 3 square wave
  for (uint16_t idx = 0; idx < 1024; ++idx) {
    waveform[square_wave][idx] = idx > 127 ? -32767 : 32767;
  }
}

c_track ::c_track(c_sound_generator& sound_generator, const note_t* notes, const uint16_t num_notes,
                  uint8_t waveform_type, uint8_t amplitude)
    : m_sound_generator(sound_generator), m_notes(notes), m_num_notes(num_notes),
      m_waveform_type(waveform_type), m_amplitude(amplitude)
{
  m_timer = 0;
  m_note_idx = num_notes;
  m_state = e_track_state::stop;
}

void c_track ::play()
{
  m_state = e_track_state::play;
  m_note_idx = 0;
}

void c_track ::repeat()
{
  m_state = e_track_state::repeat;
}

void c_track ::run()
{

  if (m_timer == 0) {
    if (m_note_idx == m_num_notes) {
      // restart
      if (m_state == 2) {
        m_note_idx = 0;
      }

      // stop at end
      if (m_state == 1) {
        m_state = e_track_state::stop;
      }

    } else {

      uint16_t duration = m_notes[m_note_idx].duration_frames;
      uint16_t pitch = m_notes[m_note_idx].pitch_Hz;
      m_sound_generator.tones.emplace_back(pitch, pitch, duration * 50, 100, m_waveform_type,
                                           m_amplitude);
      m_sound_generator.tones.emplace_back(pitch * 1.01, pitch * 1.01, duration * 50, 100,
                                           m_waveform_type, m_amplitude);

      m_timer = duration;
      m_note_idx++;
    }
  } else {
    m_timer--;
  }
}
