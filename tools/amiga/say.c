// The smallest program with the library: says its arguments.
#include <stdio.h>
#include <string.h>

#include <espeak-ng/speak_lib.h>

#ifdef __MORPHOS__
unsigned long __stack = 262144; // the library needs that much
#elif defined(__amigaos4__)
__attribute__((used)) static const char stack_cookie[] = "$STACK: 262144";
#endif // AROS has nothing like it: see src/espeak-ng.c for a way, or use the Stack command

int main(int argc, char **argv)
{
	if (argc < 2) {
		printf("Usage: say \"some text\" [voice]\n");
		return 5;
	}
	// 0: espeak-ng-data is beside the program, or where ESPEAK_DATA_PATH says
	if (espeak_Initialize(AUDIO_OUTPUT_SYNCH_PLAYBACK, 0, NULL, 0) < 0) {
		printf("No voices, or no sound\n");
		return 20;
	}
	if (espeak_SetVoiceByName(argc > 2 ? argv[2] : "en") != EE_OK)
		printf("There is no such voice\n");
	espeak_Synth(argv[1], strlen(argv[1]) + 1, 0, POS_CHARACTER, 0, espeakCHARS_AUTO, NULL, NULL);
	espeak_Synchronize();
	espeak_Terminate();
	return 0;
}
