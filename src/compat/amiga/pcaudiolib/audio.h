/*
 * Sound output through ahi.device for AmigaOS 4, MorphOS and AROS
 *
 * Copyright (C) 2026 Konrad Kostecki
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, see: <http://www.gnu.org/licenses/>.
 */

// The part of pcaudiolib's interface that espeak-ng uses. pcaudiolib itself has not been ported to these systems.

#ifndef ESPEAK_NG_AMIGA_AUDIO_H
#define ESPEAK_NG_AMIGA_AUDIO_H

#include <stddef.h>
#include <stdint.h>

enum audio_object_format {
	AUDIO_OBJECT_FORMAT_S16LE,
};

struct audio_object;

struct audio_object *create_audio_device_object(const char *device, const char *application_name, const char *description);
int audio_object_open(struct audio_object *object, enum audio_object_format format, uint32_t rate, uint8_t channels);
void audio_object_close(struct audio_object *object);
void audio_object_destroy(struct audio_object *object);
int audio_object_write(struct audio_object *object, const void *data, size_t bytes);
int audio_object_drain(struct audio_object *object);
int audio_object_flush(struct audio_object *object);
const char *audio_object_strerror(struct audio_object *object, int error);

#endif
