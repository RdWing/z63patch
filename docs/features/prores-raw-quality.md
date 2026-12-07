# ProRes RAW quality

Status: 🟡 partly working, experimental. Never run on a camera.

## What it does

The Z6III records ProRes RAW in HQ only. z63patch adds the standard ProRes RAW grade, which Apple's format defines at a lower data rate, so files are smaller.

| Quality | Use |
| --- | --- |
| HQ | Stock. Highest quality |
| Normal | Standard ProRes RAW, smaller files |

## How you use it

With ProRes RAW as the file type, the **Video quality (ProRes RAW)** page in the video recording menu offers HQ and Normal. The choice is saved on its own, separately from the ProRes 422 grade, and survives a restart. While Normal is chosen the camera's labels read "ProRes RAW" without "HQ".

![Video quality (ProRes RAW) page with the options HQ and Normal and a Reset patch settings entry](../images/prores-raw-quality.png)

*Emulator screenshot: the Video quality (ProRes RAW) page with HQ and Normal.*

## Design notes

The camera's ProRes encoder takes a grade on every recording request, and the stock firmware always asks for HQ. With Normal chosen the patch asks for the standard grade instead and writes the matching format name into the file, so editing software identifies the clip correctly. Nothing else in the recording path changes.

## Tested so far

- The menu page, saving each choice, and restoring it after a restart.
- At recording start the camera asks the encoder for the standard grade when Normal is chosen, and for HQ otherwise.

The emulator can't record ProRes RAW, not even with stock firmware, so no recorded file has been checked.

## Still unknown

- Whether the hardware encoder accepts the standard grade for RAW. This needs a real camera.
- Actual data rates, remaining-time figures and whether editing software opens the files.
- Playback on the camera.

See also [known limits](../known-limits.md#going-back-to-an-earlier-build): choose HQ before installing an earlier build.
