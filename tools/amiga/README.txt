eSpeak NG @VERSION@ for @NAME@
====================================================

eSpeak NG (https://github.com/espeak-ng/espeak-ng) reads text aloud in more than
100 languages. It makes the voices by itself, without recordings, so it is
small and quick, and sounds like a machine.

The sound goes out through ahi.device with the mode chosen in the AHI
preferences (Unit 0).


THE PROGRAM

  espeak-ng "Hello from the Amiga"
  espeak-ng -v pl "Dzien dobry"              another language
  espeak-ng --voices                         all of them
  espeak-ng -v en+f3 -s 140 -p 60 -f text    a woman's voice, slower, higher,
                                             reading a file
  espeak-ng -w RAM:hello.wav "Hello"         into a file
  espeak-ng --ipa -q "Hello"                 how it is said, in signs

  CTRL-C ends it at once. "espeak-ng --help" lists everything.

  Text in files is UTF-8, or ISO 8859 if it is not that (-b 2: always the
  letters of the language's own ISO 8859).

Installation: put this drawer where you like. The program finds its voices in
"espeak-ng-data" beside it. To call it from anywhere, copy "espeak-ng" to C: and
say once where the voices are:

  SetEnv SAVE ESPEAK_DATA_PATH "Work:eSpeakNG-@VERSION@"

Every program with eSpeak NG in it finds them there then.

From ARexx:  ADDRESS COMMAND 'espeak-ng "Mail has come"'


THE LIBRARY

  include/, lib/libespeak-ng.a   for programs that speak by themselves
  examples/say.c                 the smallest one:

  @CC@-gcc @FLAGS@-O2 -Iinclude -c examples/say.c
  @CC@-g++ @FLAGS@-o say say.o -Llib -lespeak-ng -lm @LIBS@

It is linked with g++ because a part of it is C++. (@CC@-gcc @GCC@ was used
here.) AUDIO_OUTPUT_SYNCH_PLAYBACK plays through AHI, AUDIO_OUTPUT_RETRIEVAL
hands the sound to a callback. There is no playing in the background here
(USE_ASYNC). The library needs a stack of 256 KB.

A program linked with it falls under the GPL, version 3 or later.


WHAT IS MISSING

  MBROLA voices, libsonic (very fast speech), playing in the background.
  AmigaOS 4: built, but nobody has reported yet how it runs.


The port: https://github.com/kokosowy/espeak-ng (branch amiga). It was made with
the help of an AI (Claude). Problems with it belong there, not to the authors of
eSpeak NG. The licences are in the drawer licences; the program and the library
as a whole: GNU GPL 3 or later. The source of this version is there too, under
the tag @TAG@.
