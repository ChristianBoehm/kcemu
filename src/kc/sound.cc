/*
 *  KCemu -- The emulator for the KC85 homecomputer series and much more.
 *  Copyright (C) 1997-2010 Torsten Paul
 *
 *  This program is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation; either version 2 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License along
 *  with this program; if not, write to the Free Software Foundation, Inc.,
 *  51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.
 */

#include "kc/system.h"

#if ENABLE_SOUND
#include <SDL.h>
#include <stdio.h>
#endif /* ENABLE_SOUND */

#include "kc/sound.h"

#define SOUND_BUFFER_SIZE (1024)
#define SOUND_SAMPLE_FREQ (44100)

void
Sound::sdl_sound_callback(void *userdata, unsigned char *stream, int len)
{
  Sound *self = (Sound *)userdata;
  self->sound_callback(userdata, stream, len);
}

Sound::Sound(void)
{
  _audio_open = false;
  _audio_subsystem_initialized = false;
}

Sound::~Sound(void)
{
  close_sound();
}

void
Sound::close_sound(void)
{
#if ENABLE_SOUND
  if (_audio_open)
    {
      SDL_CloseAudio();
      _audio_open = false;
    }
  if (_audio_subsystem_initialized)
    {
      SDL_QuitSubSystem(SDL_INIT_AUDIO);
      _audio_subsystem_initialized = false;
    }
#endif /* ENABLE_SOUND */
}

bool
Sound::open_sound(void)
{
#if ENABLE_SOUND
  SDL_AudioSpec wanted, obtained;

  if ((SDL_WasInit(SDL_INIT_AUDIO) & SDL_INIT_AUDIO) == 0)
    {
      if (SDL_InitSubSystem(SDL_INIT_AUDIO) < 0)
        {
          fprintf(stderr, "Unable to initialize SDL audio: %s\n", SDL_GetError());
          return false;
        }
      _audio_subsystem_initialized = true;
    }
  
  wanted.freq = SOUND_SAMPLE_FREQ;
  wanted.format = AUDIO_U8;
  wanted.channels = 1;
  wanted.samples = SOUND_BUFFER_SIZE;
  wanted.callback = sdl_sound_callback;
  wanted.userdata = this;

  if (SDL_OpenAudio(&wanted, &obtained) < 0)
    {
      fprintf(stderr, "Unable to open SDL audio: %s\n", SDL_GetError());
      if (_audio_subsystem_initialized)
        {
          SDL_QuitSubSystem(SDL_INIT_AUDIO);
          _audio_subsystem_initialized = false;
        }
      return false;
    }

  _audio_open = true;
  SDL_PauseAudio(0);
  return true;
#else
  return false;
#endif /* ENABLE_SOUND */
}

void
Sound::lock(void)
{
#if ENABLE_SOUND
  if (_audio_open)
    SDL_LockAudio();
#endif
}

void
Sound::unlock(void)
{
#if ENABLE_SOUND
  if (_audio_open)
    SDL_UnlockAudio();
#endif
}
