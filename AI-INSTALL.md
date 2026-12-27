# Install Denpa FM-1 with an AI assistant

**For the owner:** give this file to an assistant that can run commands on the computer your synth is plugged into, and say
"install this for me". Stay near the synth: it must stay on and plugged in, and the assistant will ask you before it
overwrites anything.

**For the assistant:** everything below is for you. Follow it in order.

## Rules

1. The device is an **M-VAVE FM-1** synthesizer. This firmware is for nothing else (not the SMK-37).
2. **Ask the owner for a clear yes before the install in step 5.** Tell them first which firmware is on the synth now, that it will be
   replaced, and where the backup is. A yes given before the backup existed does not count.
3. If a check fails, **stop and say so**. Do not work around it. Never use a flag that skips the tool's own questions, such as `--yes`.
4. Do not install a bootloader. It is not needed.
5. Ask before you use administrator rights, and say what for.
6. During a write, the synth must not be unplugged or switched off, and the computer must not sleep.

## What is known to work

| System | Status of these steps |
|---|---|
| Linux x86-64 | Written and checked against M-Flasher 0.13.0's command line. The one real install so far was on a Linux computer |
| Windows, macOS | From M-Flasher's documentation only. **Not tried with this firmware** |

If a command answers differently from what is written here, trust the tool's `--help` and tell the owner.

## Files

- Firmware and checksum: `denpa-fm1-0.1.fwsc` and `SHA256SUMS`, from
  <https://github.com/b4k4kozmo/denpa-fm1-firmware/releases/tag/v0.1>
- SHA-256 of the firmware: `046d524a8356b7c7d2022f558db3596f0fdb6ab9244095345572a812b12c0803` (610,076 bytes)
- The tool: M-Flasher 0.13.0, <https://github.com/tidelands/m-flasher/releases/tag/v0.13.0>

## 1. Get the files

Make a folder for the backup that will survive, for example `fm1-backup` in the owner's documents. Download the firmware and check it:

- Linux: `sha256sum denpa-fm1-0.1.fwsc`
- macOS: `shasum -a 256 denpa-fm1-0.1.fwsc`
- Windows (PowerShell): `Get-FileHash denpa-fm1-0.1.fwsc -Algorithm SHA256`

It must equal the value above. If not, download again; if it still differs, stop.

## 2. Get M-Flasher

**Linux, x86-64** (the archive works on every distribution; `.deb` and `.rpm` packages also exist and set up the rule themselves):

```
curl -LO https://github.com/tidelands/m-flasher/releases/download/v0.13.0/m-flasher-0.13.0-linux-x86_64.tar.gz
echo "8e5b3ff14328caed7ea27984801b081fb4edf5505926d17d4935d7416f5f741d  m-flasher-0.13.0-linux-x86_64.tar.gz" | sha256sum -c
tar xzf m-flasher-0.13.0-linux-x86_64.tar.gz && cd m-flasher
```

The owner's account needs a device rule, once. These need administrator rights, so ask, or let the owner run them:

```
sudo cp 70-m-flasher.rules /etc/udev/rules.d/ && sudo udevadm control --reload
sudo modprobe sg
```

Then unplug the synth and plug it back in.

**Windows:** `M-Flasher-0.13.0-windows.zip` from the release page. **macOS:** `M-Flasher-0.13.0-macos.dmg`. Both also have a window; if the
command line is not available to you there, guide the owner through [INSTALL.md](INSTALL.md) instead.

Below, `m-flasher` means the program you just got (`./m-flasher` in its folder on Linux).

## 3. Check the synth (writes nothing)

The synth is on, charged, and plugged straight into the computer with a data cable.

```
m-flasher find
m-flasher download-mode
m-flasher info
```

- After `download-mode` the synth's screen freezes. That is normal.
- `info` must say model **FM-1** and flash chip **`0x856014`** or **`0xB36014`**. Anything else: **stop**.
- Write down the firmware it reports.
- Not found? If it runs Felucca or SLOOP, ask the owner to hold **OCT−** and **OCT+** for 5 seconds. For another custom firmware, take its port
  name from `find` and run `m-flasher download-mode --port NAME`.

## 4. Back up twice and compare (writes nothing to the synth)

```
mkdir -p fm1-backup/read1 fm1-backup/read2
m-flasher backup fm1-backup/read1
m-flasher backup fm1-backup/read2
cmp fm1-backup/read1/*.bin fm1-backup/read2/*.bin && echo SAME
```

(Windows: compare the two with `Get-FileHash`.)

Go on only if each folder has one `.bin` of exactly **1,048,576 bytes** with its `.json`, and the two `.bin` files are the same. Tell the owner
where they are, and suggest a second copy on another drive. This backup is the only way back to their own sounds and settings.

## 5. Ask, then install

Tell the owner: the firmware found in step 3, that Denpa FM-1 0.1 will replace it, that the way back is the backup, and that this is an early
release tried on one real FM-1. **Wait for their yes.** Then:

```
m-flasher firmware denpa-fm1-0.1.fwsc --restart
```

It shows its plan and asks for a typed `yes`. Read the plan first.

- A warning that the data layout differs: expected when coming from another firmware. Tell the owner.
- A refusal, or a message about another model: stop.
- A failed write: leave the synth on and connected, and run the same command again, or restore the backup.

## 6. Check it worked

Ask the owner to unplug the synth, switch it off and on, and tell you what they see:

- the SLOOP logo, then a green frog on a hill at night
- pressing a key makes a sound, and the frog hops
- **HOME** shows a TRACKS screen, and **HOME** again brings the frog back

After plugging it back in, the computer should list a USB MIDI device. Report what was checked and what was not.

## Go back

Get into download mode as in step 3 (holding **OCT−** and **OCT+** for 5 seconds works while Denpa runs). Ask the owner, then:

```
m-flasher restore fm1-backup/read1/NAME.bin --restart
```

For M-VAVE's own firmware without the old sounds and settings, the owner downloads the FM-1 firmware from m-vave.com, and you install that
`.fwsc` as in step 5.

## If it does not start

1. The owner holds **OCT−** alone while switching on (SLOOP USB RESCUE). Install again.
2. Otherwise run `m-flasher find`: a synth with damaged firmware often shows up in download mode by itself.
3. If neither works, it needs extra hardware (a USB_KEY dongle made from a Raspberry Pi Pico, or
   <https://github.com/kurogedelic/FM-1-transporter>). Say so plainly. Do not keep trying writes.
