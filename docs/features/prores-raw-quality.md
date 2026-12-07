# ProRes RAW quality

Status: 🟡 partly working, experimental. Never run on a camera.

## What it does

The Z6III records ProRes RAW in HQ only. z63patch adds the standard ProRes RAW grade, which Apple's format defines at a lower data rate, so files are smaller.

| Quality | Use |
| --- | --- |
| HQ | Stock. Highest quality |
| Normal | Standard ProRes RAW, smaller files |

## How the two differ

Both record the same sensor data: the same frame size, the same 12-bit RAW values and the same latitude for white balance and exposure changes in post. The only difference is how hard the data is compressed.

- **Data rate.** Apple describes ProRes RAW HQ as landing between ProRes 422 HQ and ProRes 4444 in data rate, and standard ProRes RAW between ProRes 422 and ProRes 422 HQ. Expect Normal files to be clearly smaller, though the real figures on this camera aren't known yet. Both are variable-rate, so the rate also depends on the scene.
- **Quality.** Apple's description is that visible compression artefacts are very unlikely with standard ProRes RAW and extremely unlikely with HQ. The extra margin of HQ matters most with noisy footage (high ISO, deep shadows), very fine detail, and heavy grading or visual effects work, where the image is pushed far from how it was shot.
- **Rule of thumb.** Normal for long takes, interviews and most well-exposed material; HQ when the footage will be pushed hard or shot at high ISO.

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
