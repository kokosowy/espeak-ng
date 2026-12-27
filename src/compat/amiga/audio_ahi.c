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

// The sound goes out in blocks of about 0.1 s, each queued behind the one before with ahir_Link. CTRL-C makes it silent at once;
// what is still written after that is thrown away.

#ifdef __amigaos4__
#define __USE_INLINE__ // the functions without IExec->
#endif

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include <exec/types.h>
#include <exec/memory.h>
#include <dos/dos.h>
#include <devices/ahi.h>
#include <proto/exec.h>

#include <pcaudiolib/audio.h>

#ifndef MEMF_SHARED
#define MEMF_SHARED MEMF_PUBLIC // AmigaOS 4 has a name of its own for memory that other tasks may use
#endif

struct audio_object {
	struct MsgPort *port;
	struct AHIRequest *io[2]; // [0] has opened the device, [1] is a copy of it
	short *buffer[2];
	bool sent[2];
	int current;
	int samples;   // room in one buffer
	int filled;    // samples in the current one
	uint32_t rate;
	bool stopped;  // CTRL-C
};

static struct audio_object audio;

static void finish(struct audio_object *a, int n, bool abort)
{
	if (!a->sent[n]) return;
	struct IORequest *io = (struct IORequest *)a->io[n];
	while (!abort && !CheckIO(io)) {
		ULONG got = Wait((1UL << a->port->mp_SigBit) | SIGBREAKF_CTRL_C);
		if (got & SIGBREAKF_CTRL_C) {
			SetSignal(SIGBREAKF_CTRL_C, SIGBREAKF_CTRL_C); // the program shall see it too
			a->stopped = true;
			abort = true;
		}
	}
	if (abort && !CheckIO(io))
		AbortIO(io);
	WaitIO(io);
	a->sent[n] = false;
}

static void silence(struct audio_object *a)
{
	// the newer one first, or it would begin when the other ends
	finish(a, a->current ^ 1, true);
	finish(a, a->current, true);
	a->filled = 0;
}

static void send(struct audio_object *a)
{
	int n = a->current;
	struct AHIRequest *io = a->io[n];

	if (a->filled == 0) return;
	io->ahir_Std.io_Message.mn_Node.ln_Pri = 0;
	io->ahir_Std.io_Command = CMD_WRITE;
	io->ahir_Std.io_Data = a->buffer[n];
	io->ahir_Std.io_Length = a->filled * 2;
	io->ahir_Std.io_Offset = 0;
	io->ahir_Type = AHIST_M16S;
	io->ahir_Frequency = a->rate;
	io->ahir_Volume = 0x10000;
	io->ahir_Position = 0x8000;
	io->ahir_Link = a->sent[n ^ 1] ? a->io[n ^ 1] : NULL;
	SendIO((struct IORequest *)io);
	a->sent[n] = true;
	a->filled = 0;
	a->current = n ^ 1;
	finish(a, a->current, false); // its buffer is the next one to be filled
	if (a->stopped) silence(a);
}

static void close_at_exit(void)
{
	audio_object_close(&audio);
}

struct audio_object *create_audio_device_object(const char *device, const char *application_name, const char *description)
{
	(void)device; // the unit and its mode are the user's choice in the AHI preferences
	(void)application_name;
	(void)description;
	static bool registered = false;
	if (!registered) {
		atexit(close_at_exit); // nothing may be left playing from memory that has been given back
		registered = true;
	}
	return &audio;
}

int audio_object_open(struct audio_object *a, enum audio_object_format format, uint32_t rate, uint8_t channels)
{
	if (a->port != NULL || format != AUDIO_OBJECT_FORMAT_S16LE || channels != 1) return -1;

	memset(a, 0, sizeof(*a));
	a->rate = rate;
	a->samples = rate / 10;
	if ((a->port = CreateMsgPort()) == NULL) return -1;
	a->io[0] = (struct AHIRequest *)CreateIORequest(a->port, sizeof(struct AHIRequest));
	if (a->io[0] != NULL) {
		a->io[0]->ahir_Version = 4;
		if (OpenDevice((CONST_STRPTR)AHINAME, AHI_DEFAULT_UNIT, (struct IORequest *)a->io[0], 0) != 0) {
			DeleteIORequest((struct IORequest *)a->io[0]);
			a->io[0] = NULL;
		}
	}
	a->io[1] = (struct AHIRequest *)AllocVec(sizeof(struct AHIRequest), MEMF_SHARED | MEMF_CLEAR);
	a->buffer[0] = (short *)AllocVec(a->samples * 2, MEMF_SHARED | MEMF_CLEAR);
	a->buffer[1] = (short *)AllocVec(a->samples * 2, MEMF_SHARED | MEMF_CLEAR);
	if (!a->io[0] || !a->io[1] || !a->buffer[0] || !a->buffer[1]) {
		audio_object_close(a);
		return -1;
	}
	memcpy(a->io[1], a->io[0], sizeof(struct AHIRequest));
	return 0;
}

void audio_object_close(struct audio_object *a)
{
	if (a == NULL || a->port == NULL) return;
	if (a->io[0] != NULL) {
		silence(a);
		CloseDevice((struct IORequest *)a->io[0]);
		DeleteIORequest((struct IORequest *)a->io[0]);
	}
	if (a->io[1] != NULL) FreeVec(a->io[1]);
	if (a->buffer[0] != NULL) FreeVec(a->buffer[0]);
	if (a->buffer[1] != NULL) FreeVec(a->buffer[1]);
	DeleteMsgPort(a->port);
	memset(a, 0, sizeof(*a));
}

void audio_object_destroy(struct audio_object *a)
{
	audio_object_close(a);
}

int audio_object_write(struct audio_object *a, const void *data, size_t bytes)
{
	const unsigned char *p = (const unsigned char *)data;

	if (a == NULL || a->port == NULL) return -1;
	for (size_t n = bytes / 2; n > 0 && !a->stopped; n--, p += 2) {
		a->buffer[a->current][a->filled++] = (short)(p[0] | (p[1] << 8)); // AHI wants the order of the machine
		if (a->filled == a->samples)
			send(a);
	}
	return 0;
}

int audio_object_drain(struct audio_object *a)
{
	if (a == NULL || a->port == NULL) return -1;
	if (!a->stopped) send(a);
	finish(a, a->current, a->stopped);
	finish(a, a->current ^ 1, a->stopped);
	return 0;
}

int audio_object_flush(struct audio_object *a)
{
	if (a == NULL || a->port == NULL) return -1;
	silence(a);
	return 0;
}

const char *audio_object_strerror(struct audio_object *a, int error)
{
	(void)a;
	return error == 0 ? "no error" : "ahi.device cannot be used (is AHI installed, and a mode chosen in its preferences?)";
}
