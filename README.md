# Molette

A click-wheel music player for standalone MPCs. Put your albums, demos and bounces on the drive, turn the wheel, press play. No phone, no computer.

![Now playing](docs/play.png)

## What it does
- Plays MP3, FLAC, WAV, AIFF and Ogg Vorbis from any folder on the SD card, a USB drive or the internal drive
- Library by genre, artist and album, search, favourites, queue, shuffle, repeat, recently added, most played
- Covers you flick through with a finger
- One wheel, two ways: the notched wheel on screen and the MPC data wheel do the same thing
- 32 effects to hold on the pads (loops, roll, brake, reverse, echo, freeze and more), 16 cue points and transport controls
- 5-band EQ, varispeed, sleep timer
- 8 visuals and 24 light shows on the pads
- 16 looks

| | |
|---|---|
| ![Covers](docs/covers.png) | ![Library](docs/library.png) |
| ![Effects](docs/effects.png) | ![Visuals](docs/visuals.png) |

## Install
Use the [Open MPC](https://open-mpc.github.io) Plugin Manager, or by hand on MPC OS 3.10.1 and later: unzip `Molette-<version>-mpc-sdk.zip` from the [releases](../../releases) into a folder named `VST2 Plugins` at the top of your drive, then restart the MPC. Load Molette as an instrument on a new track.

MPC OS 3.x only. Not supported: M4A/AAC, Opus, protected files.

## Good to know
- **Covers:** on the first run they show as soft previews while the drive is read. Restart the MPC once and they are sharp. The 82 most recent albums get a sharp cover, the others keep the preview.
- **Sample folders** (Samples, Splice, Expansions, Drums, Loops, Kits...) are left out of the library. You can still open them from Folders.
- **PLAY and STOP** on the MPC also start and pause the music. Turn it off on the Sound page.
- **Pads:** set them to chromatic notes from C1 (note 36). Bank A and B: effects. Bank C: cue points. Bank D: transport.

## What it writes
- A `Molette` folder at the top of the drive: index, favourites, play counts, look.
- Inside its own folder: the cover images it draws. `apercus.bin` holds the small colour previews of those covers; it is not a sample or a ROM.
- While music plays, colour messages to the device's internal MIDI port, to light the pads. Akai does not document this. Visuals > Pad lights turns it off; changing pad bank brings the usual colours back.

No network, no root, nothing in the MPC's own settings.

## Build
The source is in `plugins/Molette`. Copy it into Akai's MPC Plugin Builder SDK 1.2, then:

```
python3 plugins/Molette/ecran.py en && python3 plugins/Molette/ecran.py fr
python3 tools/build.py plugins/Molette
```

## Who made this
Ricardo, from the darkwave band White Ritual (Strasbourg, France). One of our songs, "Blue Shadow", is inside so the player isn't empty the first time you open it: it is our own recording, and you can delete it.

If you like it, [come and say hello](https://www.whiteritual.fr/links/) or [buy us a coffee](https://buymeacoffee.com/whiteritual).

Our other MPC plugins: [NOCT-SYNTH](https://github.com/Supraheadstudio/noct-synth), a synth, and [Molette DJ](https://github.com/Supraheadstudio/molette-dj), two decks. All of them: https://www.whiteritual.fr/software/

## Licence
Code: MIT. Third-party parts, with thanks to GreasyCratez, Emilie Gillet (Mutable Instruments), Jordan Berg (butterchurn), David Reid and Sean Barrett: [LICENCES-TIERS.txt](LICENCES-TIERS.txt).
The song, its cover, the band photo and the logo are not under the MIT licence: [LICENSE-AUDIO.txt](LICENSE-AUDIO.txt).

Not affiliated with Akai Professional or inMusic.
