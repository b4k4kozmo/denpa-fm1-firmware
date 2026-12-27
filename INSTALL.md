# Install Denpa FM-1

About 15 minutes, most of it the backup. You need:

- an **M-VAVE FM-1**, charged
- a USB **data** cable, plugged straight into the computer (no hub)
- a computer with Windows, macOS or Linux
- **`denpa-fm1-0.1.fwsc`** from the [latest release](../../releases/latest). That file is the firmware

> **Never unplug or switch off the synth while it is being written.** Custom firmware is at your own risk.
> The button names below come from M-Flasher's own guide. They have not been tried with Denpa on every system.

## The usual way: M-Flasher

[M-Flasher](https://github.com/tidelands/m-flasher) is a free program with a window. It backs up the synth, checks the file and
checks every write. These steps follow version 0.13.0.

### 1. Get M-Flasher

Download it from [its download page](https://jvitkauskas.github.io/m-apps/flasher/).

- **Windows 10 / 11:** unzip it and run `M-Flasher.exe`. The first time, Windows may stop it: **More info → Run anyway**.
- **macOS:** open the `.dmg` and drag it to Applications.
- **Linux:** install the `.deb` or `.rpm`. For the `.tar.gz`, follow its `README.txt` (it needs one device rule).

### 2. Connect the synth

Switch the FM-1 on, plug it in, and press **DOWNLOAD MODE** in M-Flasher. The synth's screen freezes. That is normal.

If the synth is not found:

- it runs Felucca or SLOOP: hold **OCT−** and **OCT+** together for 5 seconds
- it runs another custom firmware: use **CHOOSE ITS MIDI PORT**

### 3. Check the chip

Look at **Device info**. The model must be **FM-1** and the flash chip **`0x856014`** or **`0xB36014`**.
**Anything else: stop.** This firmware does not know that chip.

### 4. Back up

Choose **Back up the whole flash**, then **Save full backup…**. You get a `.bin` file of exactly 1,048,576 bytes and a `.json`.
Keep the two together, and copy them somewhere else too. **This is the only way to get your own sounds and settings back.**

### 5. Install

Choose **Install firmware (.fwsc)** and pick `denpa-fm1-0.1.fwsc`. M-Flasher shows what will change before it writes. A
warning that the data layout differs is normal when you come from another firmware. A refusal, or a message about another model,
means stop.

M-Flasher may also offer to install **m-bootloader**. That is a separate project and Denpa does not need it.

### 6. Check

Unplug the synth, switch it off and on. The SLOOP logo appears, then Denpa. Press a key: you hear it, and he hops.

## Other ways

**Command line, with M-Flasher:** the exact commands are in [AI-INSTALL.md](AI-INSTALL.md). They work for people too.

**Python, over MIDI** (for a synth that already runs Felucca or SLOOP). It makes no backup, so do step 4 first:

```
pip install mido python-rtmidi
python tools/fm1_install.py denpa-fm1-0.1.fwsc
```

**Web installers:** SLOOP's and Felucca's pages install their own firmware, not this file.

## Go back

- **Everything as it was (best):** in M-Flasher, connect as in step 2, then **Restore a backup** and pick your `.bin`.
- **M-VAVE's own firmware only:** download the FM-1 firmware from m-vave.com and install that `.fwsc` as in step 5. It does
  not bring back your sounds and settings.

## If something goes wrong

| What you see | What to do |
|---|---|
| The install stopped half-way | Leave the synth on and plugged in. Install again |
| The synth does not start Denpa | Hold **OCT−** alone while switching it on (SLOOP USB RESCUE), then install again |
| Still nothing | Connect it to M-Flasher anyway: a synth with broken firmware often shows up there by itself |
| M-Flasher never sees it | It needs extra hardware: a USB_KEY dongle made from a Raspberry Pi Pico (see M-Flasher) or [FM-1-transporter](https://github.com/kurogedelic/FM-1-transporter) |
| Installed, but no USB sound input on the computer | Unplug the synth and plug it back in once |
