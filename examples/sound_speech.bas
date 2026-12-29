' AmigaBasic Sound, Waveform & Speech (TRANSLATE$ / SAY) Demo
PRINT "Generating 440Hz tone metadata and speech phonemes..."
BEEP
DIM Wave%(255)
FOR I = 0 TO 255
    Wave%(I) = INT(SIN(I * 6.2831853 / 256.0) * 120.0)
NEXT I
WAVE 0, Wave%
SOUND 440, 10, 200, 0
PH$ = TRANSLATE$("Hello Amiga 68060")
PRINT "Phonemes: "; PH$
SAY PH$
PRINT "Audio/Speech demo completed cleanly."
END
