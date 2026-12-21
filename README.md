# Sornyak

> **Sornyak is a fork of [CoralFlower](https://github.com/FicusFicusov/CoralFlower)** by FicusFicusov. It keeps
> CoralFlower's instrument and replaces its plants with two night scenes that grow with your recording: the torch
> and the Sornyak.
> Everything else in this README is CoralFlower's work, described under the fork's name.

**Your M-VAVE FM-1, made for chords.** Sornyak is free firmware for the FM-1. Press a chord key, and every note
you play becomes a whole chord, with a bass underneath. While you play, a small moose on the screen listens.

Sornyak is inspired by the Telepathic Instruments Orchid. Its controls are redesigned for the FM-1's keys and
buttons, because every instrument is played differently.

<p align="center"><img src="docs/images/grow.gif" width="480" alt="A small yellow moose on a night hill shines a torch into the sky while butterflies gather round it in a loose cloud, more for each track recorded"></p>
<p align="center"><img src="docs/images/sornyak.gif" width="480" alt="The Sornyak growing from a sprout, a tier for each of three tracks, shining with the fourth; butterflies wander round its top while someone plays live"></p>

Install it from your browser at **<https://polrus.github.io/CoralFlower/>** (see [Install](#install) below). The
browser version and the installer of [CoralFlower's site](https://ficusficusov.github.io/CoralFlower/) run CoralFlower,
not Sornyak.

## What it does

- **Notes or chords.** The lower keys play the notes of a scale you choose. Press an upper key, and each note
  becomes a chord: major, minor, sus2 or sus4, plus major and minor 6, 7 and add9. Press two upper keys together to
  combine them. The chord stays on until you choose another one. The key marked Off turns chords off, and the keys
  play single notes, several at once. Choose from 27 scales, chromatic included, starting on any note. Chord glide (off by default) slides
  each note into the next chord.
- **Two layouts, each with a Lock mode.** In the Top layout, the upper row picks the chord type and the lower row the
  root. In the Side layout, a few keys on the left pick the type and the rest play roots. Lock mode keeps the chord
  type you tapped, so you don't have to hold its key. A new FM-1 starts in Top with Lock; without Lock, a chord
  plays only while you hold its key.
- **An arpeggiator** with nine patterns, including a strum like the one on the Orchid chord synth. It locks to the
  metronome or to an external MIDI clock.
- **A sequencer** with eight patterns and a song made of them. Each pattern has four tracks, top to bottom: HIGH,
  MID, LOW and DRUMS. HIGH, MID and LOW each play any sound from the one list (by default LOW a bass, MID an FM
  organ, HIGH a soft lead) and record chords and notes as the main screen plays them, each with its own ARP.
  PRESETS on a track changes that track's sound in that pattern only; on LOW it steps through the basses only (the
  factory basses and your own mono sounds), since most other sounds play nothing down there. REC works on the SEQUENCER's screens only:
  pick a track and press REC; after a count-in it records what you play. GLOBAL > Record sets the count-in (off, one
  bar or two) and how the chords land (on the steps, on eighths, or where you played them).
- **A rhythm machine** with ready-made rhythms from Pop to Breakcore, each with its own kit and swing. PLAY plays the
  rhythm on screen; EDIT makes it a pattern.
- **Change the beat without stopping.** While a pattern or the song plays (recording too), open the rhythm machine,
  pick a rhythm and press PLAY: from the next bar line it plays instead of the pattern's drums, and nothing is
  written. Turn SELECT to bring in another one at the next bar line; PLAY on it again gives the pattern its own drums
  back. To keep it, press EDIT: the playing pattern is copied to the next free letter with that rhythm as its drums,
  and the copy takes over at the next bar line. Only rhythms in the pattern's TIME SIG go over it; stop from HOME or
  the SEQUENCER.
- **HOME is an instrument of its own**, a fifth one that is never recorded: its sound and its PRESETS are its own,
  whatever plays. Pressing HOME during a take ends the take and keeps it; PLAY on HOME plays the last pattern.
- **ENV, EDIT and SAVE** work on the sound of the place you opened them from: HOME's sound from HOME, the track's sound
  in that pattern from the SEQUENCER. The top line says whose sound it is.
- **Six effects** in an order you choose: filter, drive, chorus, phaser, delay and reverb. They work on the whole
  mix, and each track can also have reverb, delay and chorus of its own: in FX, turn SELECT past the last effect to
  **Sends**. K1 picks the track (HOME, LOW, MID, HIGH or DRUMS), and K2 to K4 set how much of it goes into the reverb,
  the delay and the chorus. A track's send works even when the effect itself is off; the effect's own page still sets
  how it sounds (the reverb's type and decay, the delay's time and feedback). Sends are kept with the settings.
- **The bass under the drums.** While LOW plays a note, the drums' low end dips by about 8 dB, so the kick doesn't
  cover the bass on the FM-1's small speaker.
- **About 60 sounds** from two synth engines, virtual analogue and FM: pads, keys, strings and basses. Many pads
  change slowly on their own. Every sound has an editor, and you can save your own.
- **The torch** (the Top layout). A small round yellow moose sits on a hill at night and shines a torch into the
  stars; the beam swings slowly and moths drift up it. Butterflies wander round it in a loose cloud, near and far,
  more of them for each track of the playing pattern that has something recorded. Their wings beat on the beat, the
  cloud lifts on the first beat of each bar, and they settle in the grass when the music stops. Every note makes some
  of them flash, and the moose nods along.
- **The Sornyak** (the Side layout). A pale weed in tiers grows on a night meadow while the music plays: one tier for
  each of the first three tracks of the playing pattern that have something recorded, and with the fourth the crown
  shines over the whole sky. When it falls quiet, it shrinks back to a small sprout. On the beat it sways, dips and
  stretches with the loudness, and its crown and caps turn round once a bar. Its light follows the sound: the rays and the halo breathe with the loudness, a strong chord flashes
  the sky, and every note lights a bud. When you play live over the pattern (the fifth instrument), butterflies come
  and wander round the top of the Sornyak at the song's tempo; the reverb scatters them. A small round yellow moose with
  headphones sits in the grass and listens.
- **The start.** A comet falls into the meadow and leaves a glowing crater, and the title drops in letter by letter
  with a sound of its own (GLOBAL > Display > BOOT SND turns it off). The interface colours to choose from follow
  the title's letters.
- **Live over a pattern.** While a pattern plays, HOME's keys and PRESETS play HOME's own sound over it; the pattern's
  tracks keep theirs.
- **MIDI over USB.** HOME and the sequencer's HIGH, MID, LOW and DRUMS go out on five channels you set (GLOBAL >
  Channels). The FM-1 follows an external MIDI clock or sends its own.

<table>
  <tr>
    <td><img src="docs/images/home.png" width="260" alt="HOME: the chord name above the moose with its torch"></td>
    <td><img src="docs/images/sornyak.png" width="260" alt="The Side layout: the Sornyak swaying and shining while a pattern plays, a small yellow moose listening"></td>
    <td><img src="docs/images/chord.png" width="260" alt="CHORD: a chord button's notes on a piano"></td>
  </tr>
  <tr>
    <td><img src="docs/images/fm-voice.png" width="260" alt="The FM editor: the algorithm's operators"></td>
    <td><img src="docs/images/arp.png" width="260" alt="ARPEGGIO: the pattern as a little piano roll"></td>
    <td><img src="docs/images/take.png" width="260" alt="A take being recorded into a pattern's track"></td>
  </tr>
</table>

## Visuals on a projector

The FM-1 has no video out, but a computer can show its scenes large. `sh tools/visuals/build.sh --serve` builds a page
with the same torch, Sornyak and butterflies as the firmware (its drawing code, as WebAssembly) and serves it at
<http://localhost:8017>. Open it in Chrome or Edge with the FM-1 plugged in over USB, allow MIDI, and press F for full
screen. The page follows the notes and the clock the FM-1 sends (GLOBAL > Channels: chords 1, bass 2, layer 3, drums
10) and shows the scene you pick (T: the torch, S: the Sornyak). When the FM-1 is switched on or plugged in, the page plays its intro too
(silent: the start sound is the synth's). Demo (D) plays a pattern of its own. It needs the Emscripten SDK in `~/emsdk`.

## Install

Sornyak's installer is <https://polrus.github.io/CoralFlower/>, this repository's site (`web/`, published by
`.github/workflows/pages.yml`). It installs Sornyak over CoralFlower too, and keeps CoralFlower's backups working.
CoralFlower's own installer does not know Sornyak and refuses to update it.

1. Open [Sornyak's installer page](https://polrus.github.io/CoralFlower/) in **Chrome or Edge** on a computer. Only these browsers can talk
   to the FM-1 over USB.
2. Connect the FM-1 straight to the computer. Don't use a USB hub, and use a cable that carries data, not a
   charge-only one.
3. Press **Install on your FM-1**. Keep the page open and the cable in for about a minute. The FM-1 restarts as
   Sornyak.

If the FM-1 runs Sornyak, ChoralRoot or Felucca, the installer saves your sounds to a file first. The official firmware's sounds can't be backed up. To return to the stock firmware, download FM-1
V15 from [m-vave.com](https://www.m-vave.com) and install it from the same Sornyak page. Installing firmware is at
your own risk.

## Build it yourself

- **From a fresh clone.** Nothing generated is in git: every build first writes the fonts, icons, tables and samples
  into `build/gen/`, with Python 3, Pillow and fontTools. `python3 tools/build.py --gen-only` does that step alone, for
  any other way of building the firmware. On GitHub, the check workflow (`.github/workflows/check.yml`) builds a fresh
  clone on every push.
- **The emulator and the site.** Install the [Emscripten SDK](https://emscripten.org), then run
  `sh tools/emu/web/build_web.sh` and `sh tools/make_site.sh build/site`. The site lands in `build/site/`, with the
  emulator in `build/site/play/`.
- **The headless runner.** `sh tools/emu/cf_headless.sh SCRIPT` plays a script of key presses, takes screenshots and
  records audio. The tests use it.
- **The firmware package.** `./build.sh --release X.Y` needs the toolchain from JieLi, the maker of the FM-1's chip.
  The toolchain runs on Linux x86-64 only, and `tools/get_toolchain.sh` fetches it. On GitHub, the release workflow
  (`.github/workflows/release.yml`) builds the package for you.
- **The sampler and its flash.** The firmware carries the SAMPLE engine (`eng_sample.c`) with its built-in PERC kit,
  eleven generated drums in 46 KB, and one user sample slot (USR1, 80 KB at flash 0xA0000) that the web editor fills.
  With it the firmware takes 554,728 B of the 573,440 B of flash (96.7%) and 97.4% of the RAM; the build prints both.
  `FELUCCA_SAMPLE=0 ./build.sh` leaves the sampler out (506,664 B, 88.4%); `FELUCCA_SMP_BUILTIN=0` keeps the sampler
  but not the kit (507,976 B, 88.6%, for a smaller kit later: per drum 0.9 to 5.5 KB). `FELUCCA_SLICE=1` would add
  the SLICE engine's 22 KB drum loop to the samples, and that no longer fits beside the kit; this firmware has no SLICE.

## Credits and licence

Sornyak is a fork of [CoralFlower](https://github.com/FicusFicusov/CoralFlower) by FicusFicusov, which is a fork of
[ChoralRoot FM-1](https://github.com/Quixotic7/ChoralRootFM1) by Quixotic7, itself
a fork of [Felucca](https://github.com/hugelton/Felucca) by Leo Kuroshita (Hügelton Instruments). The FM engine comes
from [Melodee](https://github.com/keremimo/melodee) by Kerem Kilic, and the screens use
[Departure Mono](https://departuremono.com), a font by Helena Zhang; the title is set in
[Pixelify Sans](https://github.com/eifetx/Pixelify-Sans) by Stefie Justprince. Thank you all.

Sornyak is free software under the GPL-3.0. `LICENSE` and `LICENSING.md` have the details.

M-VAVE and FM-1 are trademarks of their respective owners. Orchid is a product of Telepathic Instruments. Sornyak
is not affiliated with M-VAVE, Cuvave or Telepathic Instruments.

## Feedback and support

For Sornyak, open an issue in this repository, or write to porus.void@gmail.com or
[@porus_void](https://t.me/porus_void) on Telegram. For everything else, the
instrument is CoralFlower's: its author takes feedback through
[CoralFlower's issues](https://github.com/FicusFicusov/CoralFlower/issues), and the **Support** button on the site
sends donations to CoralFlower's author.
