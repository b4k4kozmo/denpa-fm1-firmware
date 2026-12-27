# Denpa FM-1

**Firmware for the M-VAVE FM-1 with a frog who listens.** Denpa the frog tengu lives on the synth's screen. He dances to
what you play, hops with your notes, and dozes off when it goes quiet. Behind him is all of
[SLOOP](https://github.com/isod89/sloop-fm1) 2.8.5: three synths, a drum machine, 153 sounds and 37 drum kits.

<p align="center"><img src="docs/pictures/denpa-playing.gif" alt="Denpa dancing while a pattern plays" width="320"> <img src="docs/pictures/denpa-sleepy.gif" alt="Denpa asleep when it is quiet" width="320"></p>

**[Download](../../releases/latest)** · **[Install it yourself](INSTALL.md)** · **[Let an AI assistant install it: AI-INSTALL.md](AI-INSTALL.md)** · **[How to play it](GUIDE.md)**

> **Early release (0.1).** Installed and played on **one** real FM-1: the screen, keys and presets work there.
> Everything else was checked on a computer, not on the synth ([details](#what-has-been-tested)).
> Custom firmware is at your own risk. Make a backup first; the guide shows how.

## What is new

- **Denpa is the first screen.** At the top, your sound, USB and battery. In the middle, Denpa. At the bottom, tempo,
  the four tracks and the 16 steps.
- **He reacts.** Music makes him happy; a lot of music makes him jump. After about 9 quiet seconds he gets sleepy, then asks
  you to press a key. Notes float up in the color of the track that played them.
- **HOME always brings you back to him.** HOME on Denpa opens the TRACKS screen. HOME anywhere else returns to Denpa.
- **New colors.** Every screen uses a 16-color set of greens, purples and night blues with one amber (KAMI, the default).
  SLOOP's own color sets are still in the menu.

<p align="center"><img src="docs/pictures/denpa-moods.png" alt="Six moods of Denpa's screen: hello, playing, dancing, asleep, and recording" width="720"></p>
<p align="center"><img src="docs/pictures/synth-pages-kami16.png" alt="The tracks, envelope, effects, arp, steps and spectrum screens in the new colors" width="720"></p>

## What is the same

| If you know... | You will find |
|---|---|
| **SLOOP 2.8.5** | Everything where it was: sounds, keys, knobs, sequencer, song mode, 27 punch-in effects, USB audio, MIDI, samples, the web editor. Only the first screen, the colors and what HOME does have changed |
| **Felucca** | Its engines and its way of installing. SLOOP builds a live groovebox on top |
| **M-VAVE's own firmware** | The same keys and knobs, but a different instrument: four tracks you play live, not the factory sounds and menus. Your factory setup comes back from your backup |

Notes at once: 8 synth voices shared by the three synth tracks, plus the drums. The same as SLOOP.

## First minute

1. Switch on. Denpa says hi.
2. Press keys. You hear the sound named at the top.
3. **PRESETS** changes the sound. **PLAY** starts and stops the sequencer.
4. **HOME** shows the four tracks. **HOME** again goes back to Denpa.
5. **SELECT** on Denpa's screen turns to twelve other displays, such as the spectrum. Turn back to return to him.

The full manual is SLOOP's [GUIDE.md](GUIDE.md) ([en français](DEMARRAGE-RAPIDE-FR.md)). SLOOP's own
[web editor](https://isod89.github.io/sloop-fm1/webapp/editor/) should work with this firmware, since the connection is
unchanged; that has not been tried here on a real synth.

## What has been tested

| | |
|---|---|
| On a real FM-1 (one unit, December 2026) | It installs over another custom firmware and starts; Denpa reacts to notes; the keys and presets work |
| On a computer only | SLOOP's test suite plus Denpa's own: moods, every screen's colors, 10,000 frames of random use |
| Not tried on a real FM-1 | Installing over M-VAVE's own firmware, going back to it, USB audio, samples, the web editor, the MIDI jack, long sessions |
| Flash chips | The code supports both FM-1 chips, `0x856014` (older) and `0xB36014` (from late 2026). Which one the tried unit has was not recorded |

Tell us how it goes on yours: [open an issue](../../issues) with your FM-1's flash chip and the firmware it had before.

## Build it

```
tools/get_toolchain.sh            # JieLi's compiler, once
sh build.sh                       # makes build/felucca.fwsc
SOAK_MIN=0 sh tests/run_tests.sh  # the tests
```

You also need three files from JieLi's SDK: see [BUILDING.md](BUILDING.md). The source here gives the released firmware byte
for byte, except the build date shown on the ABOUT screen.

## Credits and license

- **[SLOOP](https://github.com/isod89/sloop-fm1)** by **isod89**: the groovebox this is built on. Its README is kept as
  [README-SLOOP.md](README-SLOOP.md), with thanks to everyone it credits.
- **[Felucca](https://github.com/hugelton/Felucca)** by **Leo Kuroshita / Hügelton Instruments**: the firmware SLOOP is built on.
- Sounds by Versilian Studios and the Sonic Pi project (CC0), the Terminus font (OFL), and more: [LICENSING.md](LICENSING.md).

**GPL-3.0-only**, like SLOOP and Felucca ([LICENSE](LICENSE)). This is a modified version of SLOOP; [CHANGES.md](CHANGES.md)
lists every change. If you share it, share the source too.

Not made or supported by M-VAVE, isod89 or Hügelton Instruments. Please report Denpa's bugs here, not to them. M-VAVE and FM-1 are
trademarks of their owners.
