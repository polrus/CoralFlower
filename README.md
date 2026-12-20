# Sornyak

**Your M-VAVE FM-1 plays chords, and a little weed grows on its screen while you play.**
Sornyak is free firmware for the FM-1, grown out of [CoralFlower](https://github.com/FicusFicusov/CoralFlower).

<p align="center"><img src="docs/images/sornyak.gif" width="480" alt="The Sornyak, a pale weed in tiers, grows a tier for each recorded track and its crown shines over the night sky while a small yellow moose listens"></p>

**Install it from your browser: <https://polrus.github.io/CoralFlower/>** (Chrome or Edge on a computer, about a
minute). You can also [play it in the browser](https://polrus.github.io/CoralFlower/play/) first.

## What it does

- **Chords from one key.** The lower keys play a scale (27 to pick from); an upper key turns every note into a chord.
- **A four-track sequencer.** HIGH, MID, LOW and DRUMS, each with its own sound, eight patterns and a song. LOW
  offers just the basses.
- **Record a track:** press SEQ, pick a track, press REC, play. PRESETS on a track changes its sound in that pattern.
- **Change the beat live.** 36 rhythms from Pop to Breakcore. In the rhythm machine, PLAY drops one in under a
  playing pattern at the next bar; EDIT keeps it as a new pattern. Nothing stops.
- **HOME is a fifth instrument** you play live over the pattern. It is never recorded.
- **Two night scenes** that grow with every recorded track and move on the beat: a moose with a torch, and the
  Sornyak.
- Also: an arpeggiator, six effects, about 60 sounds, MIDI over USB, and the visuals on a projector
  (`sh tools/visuals/build.sh --serve`).

## Sornyak and CoralFlower

Sornyak plays CoralFlower's instrument and its sound library. What is different:

| | CoralFlower | Sornyak |
|---|---|---|
| Screen | Garden plants | Two night scenes: the moose with a torch, and the Sornyak |
| Sequencer | Patterns and a song | Four tracks in every pattern (HIGH, MID, LOW, DRUMS), each with its own sound |
| Live playing | | HOME as a fifth, live instrument over the pattern |
| Drums | Rhythm machine, 23 rhythms | 36 rhythms, swapped under a playing pattern without a stop |
| Extras | | A comet at the start, the "Sornyak" arp, a sampler, GLOBAL > Record, COLOR from the title, projector visuals |
| Installer | ficusficusov.github.io | polrus.github.io/CoralFlower (CoralFlower's installer refuses Sornyak) |

Patterns saved by CoralFlower aren't read by Sornyak's sequencer; the installer keeps them in your backup file.

## Build it

`python3 tools/build.py --gen-only` writes the generated files into `build/gen/`. The firmware package needs JieLi's
Linux toolchain (`tools/get_toolchain.sh`, then `./build.sh --release X.Y`), or let GitHub build it with
`.github/workflows/release.yml`. The emulator and the site: `sh tools/emu/web/build_web.sh`, then
`sh tools/make_site.sh build/site` (needs the Emscripten SDK). `sh tools/emu/cf_headless.sh SCRIPT` runs the firmware
headless for tests.

## Thank you

- [CoralFlower](https://github.com/FicusFicusov/CoralFlower) by FicusFicusov: the instrument, the chords and the
  sound library Sornyak plays.
- [ChoralRoot FM-1](https://github.com/Quixotic7/ChoralRootFM1) by Quixotic7, and
  [Felucca](https://github.com/hugelton/Felucca) by Leo Kuroshita (Hügelton Instruments), the forks underneath.
- The FM engine of [Melodee](https://github.com/keremimo/melodee) by Kerem Kilic.
- The moose is a nod to the Russian cartoon *Smeshariki*. The chord idea is inspired by the Telepathic Instruments
  Orchid.
- Fonts: [Departure Mono](https://departuremono.com) by Helena Zhang and
  [Pixelify Sans](https://github.com/eifetx/Pixelify-Sans) by Stefie Justprince on the FM-1;
  [Unbounded](https://github.com/googlefonts/unbounded) and [Nunito](https://github.com/googlefonts/nunito) on the site.

Sornyak is free software under the GPL-3.0, with no warranty (`LICENSE`, `LICENSING.md`). Installing firmware is at
your own risk. M-VAVE and FM-1 are trademarks of their owners; Orchid is a product of Telepathic Instruments. Sornyak
is not affiliated with M-VAVE, Cuvave or Telepathic Instruments.

## Say hi

Played something, found a bug, want a feature? [Open an issue](https://github.com/polrus/CoralFlower/issues), or
write to porus.void@gmail.com or [@porus_void](https://t.me/porus_void) on Telegram.
