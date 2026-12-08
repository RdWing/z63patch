# Open gate RAW

Status: 🟢 works in the emulator. Never run on a camera.

## What it does

The Z6III records video from a 16:9 window of its sensor. Open gate records the full 3:2 sensor height instead, so you get more image above and below the frame to reframe, stabilise or crop for vertical delivery later.

Ten frame size and rate combinations are added, all in N-RAW:

| Menu entry | Recorded size | Frame rates |
| --- | --- | --- |
| [FX 3:2] 6048x4032 | 6K, full sensor | 60p, 50p, 30p, 25p, 24p |
| [FX 3:2] 4032x2688 | 4K, scaled from the full sensor | 60p, 50p, 30p, 25p, 24p |

## How you use it

Open gate is a frame size. With N-RAW as the file type, choose one of the `[FX 3:2]` entries in either place:

- **Frame size/frame rate** in the video recording menu. The entries use the same 6K and 4K icons as the regular sizes, with an `[FX 3:2]` label.
- The frame size control in the **i-menu**. The 3:2 options come after the regular ones, and the line above the strip reads `[FX 3:2]` for them.

Open gate is on only while a 3:2 frame size is selected. Choosing any regular frame size, in either place, or switching to another file type, turns it off.

N-RAW needs an exFAT-formatted card. This is the camera's own rule and applies to open gate too.

When open gate is on:

- Live view switches to a 3:2 picture, and the red recording border surrounds the whole 3:2 frame.
- AF areas and touch focus cover the 3:2 frame.
- Recorded files carry the full-frame size and crop information, so editing software sees a 3:2 clip.
- It combines with [anamorphic desqueeze](desqueeze.md).

<img src="../images/open-gate-frame-size-60p.png" width="640" alt="Frame size/frame rate page for N-RAW with [FX 3:2] 6048x4032; 60p highlighted, followed by 50p, 30p, 25p and 24p">

<sub>Emulator screenshot: the five `[FX 3:2]` 6048x4032 entries, 60p to 24p, on the Frame size/frame rate page for N-RAW.</sub>

<img src="../images/open-gate-frame-size-4k-60p.png" width="640" alt="Frame size/frame rate page for N-RAW with [FX 3:2] 4032x2688; 60p highlighted, followed by 50p, 30p, 25p and 24p">

<sub>Emulator screenshot: the five `[FX 3:2]` 4032x2688 entries, 60p to 24p.</sub>

<img src="../images/open-gate-frame-size-rows.png" alt="Six views (from the earlier build, before 60p and 50p were added) of the Frame size/frame rate page with the [FX 3:2] 6048x4032 and 4032x2688 entries at 30p, 25p and 24p">

<sub>Emulator screenshot: the `[FX 3:2]` entries at 30p, 25p and 24p on the Frame size/frame rate page, each highlighted in turn. This is from the earlier build; the current build also lists 60p and 50p.</sub>

<img src="../images/open-gate-imenu-strip.png" alt="i-menu frame size strip with the title [FX 3:2] 6048x4032; 30p">

<sub>Emulator screenshot: the i-menu frame size strip on a 3:2 option. The colour bars stand in for the image sensor.</sub>

## Design notes

Open gate reuses the sensor's full-height readout, which the camera already has for stills, and feeds it into the normal N-RAW recording path. The patch also updates the menus, the i-menu, live view, AF and playback to handle the taller frame.

In 6K open gate the frame is about 18% taller than 16:9 6K, so the data per second would go up by the same amount. To stay within the rates the camera already handles, High quality uses 2.5 bits per pixel in 6K open gate instead of 3.0. The other [N-RAW tiers](nraw-quality.md) are unchanged.

## Tested so far

All in the emulator:

- Choosing the 3:2 sizes on the frame size page and on the i-menu strip, saving the choice, and turning it off again with a regular size or another file type.
- Live view, the recording border, AF areas and touch in 3:2, also with desqueeze.
- Removing the card while open gate is on.
- A short 6K 3:2 test clip with 6048x4032 size information in the file.
- 6K 3:2 at 60p and 4K 3:2 at 50p: the rows appear, live view goes to 3:2, and short clips carry the right size and frame rate.
- Switching the camera on with a 60p 3:2 size stored: 3:2 with the patch on, the regular 16:9 60p size without the arm file.

The emulator stands in for the image sensor and the RAW encoder, so it can't judge the picture itself.

## Fixed in v0.2.1

In v0.2.0, playing an open gate N-RAW clip in the viewfinder wrote past the memory for one playback frame. v0.2.1 limits the viewfinder playback picture so it fits. See [known limits](../known-limits.md#viewfinder-playback-of-open-gate-raw-clips).

## Still unknown

- Whether the real sensor and RAW encoder accept full-height readout at video frame rates. This is the biggest open question, and only a camera can answer it.
- **60p and 50p.** At 60p the full-height frame is about 18% more pixels per second than the camera's own 6K 60p, which is more than this camera ever reads out or encodes on stock firmware. The data written to the card stays just under stock 6K 60p. Whether the sensor and the encoder keep up can only be shown on a camera.
- Whether a proxy file is written at 60p and 50p.
- Real-length clips, heat and sustained recording time.
- Remaining-time and bitrate figures in the menus haven't been checked against real files. The remaining time shown is the camera's estimate for the matching 16:9 size.

See also [known limits](../known-limits.md): after power-on in movie mode a stored 3:2 choice takes effect only at the next recording, lever move, card change or changed setting, and pressing OK on the highlighted regular size in the i-menu list doesn't switch 3:2 off.

Open gate in H.265 is a separate, experimental feature: see [Open gate H.265](h265-open-gate.md). Open gate in ProRes isn't in the build.
