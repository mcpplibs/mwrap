# Test fixtures

Made for this repository from the signal below (no third-party content), contributed under the
wrapper's licence (Apache-2.0).

| File | Bytes | sha256 | What it is |
|---|---|---|---|
| `tone.ogg` | 3622 | `d9d96e65b0fb292a53868f6a412dcc4ade47e30586bae10822802263823017fd` | 4000 samples (0.25 s) of a 440 Hz sine, 16000 Hz mono, Ogg Vorbis (libvorbis, quality 0), no tags |

## The signal and how it was made

`ffmpeg`'s `sine` source (amplitude 1/8 of full scale), encoded by libvorbis:

```sh
ffmpeg -f lavfi -i "sine=frequency=440:sample_rate=16000:duration=0.25" -ac 1 -c:a libvorbis -q:a 0 \
       -map_metadata -1 -fflags +bitexact -flags:a +bitexact tone.ogg
```

`vorbis_test.cpp` checks what the stream says (1 channel, 16000 Hz, 4000 samples) and that its decode is a
tone: about 220 sign changes (110 cycles) and a peak well above silence. It does not compare bytes with an
encoder, so a different libvorbis build would still do.
