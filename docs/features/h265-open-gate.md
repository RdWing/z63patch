# Open gate H.265

Status: 🟡 partly working, experimental. On a camera, both sizes can be selected, but trying to record locked up the live display.

> [!WARNING]
> **Don't record in the H.265 3:2 modes.** On my own Z6III, both 3:2 sizes, 3840×2560 and 4800×3200, could be selected, but trying to record in either locked up the live display. Don't record in these modes until this has been investigated.

## What it does

[Open gate RAW](open-gate.md) records the full 3:2 sensor area in N-RAW. This adds 3:2 recording in H.265, for smaller files that need no RAW workflow:

| File type | 3:2 frame size | Frame rates |
| --- | --- | --- |
| H.265 8-bit | 3840×2560 | 30p, 25p, 24p |
| H.265 10-bit | 3840×2560 | 30p, 25p, 24p |
| H.265 10-bit | 4800×3200 | 30p, 25p, 24p |

Both sizes are scaled down from the full sensor height.

## How you use it

With H.265 as the file type, the Frame size/frame rate page of the video recording menu lists the 3:2 entries marked **[3:2]**: the 3840×2560 entries come first on the list and the 4800×3200 entries last. Choose one as you would any frame size. To leave 3:2, choose any regular frame size.

**The i-menu can't choose these sizes yet.** The i-menu's frame-size strip and list have no 3:2 entries for H.265, so a 3:2 size can only be chosen on the Frame size/frame rate page of the video recording menu. While one is stored, the strip's cursor sits on the regular 3840×2160 entry of the same frame rate and the strip's title reads **[3:2]** there. Turning the dial to another entry switches to that regular frame size; turning back to the entry you started from brings 3:2 back. Proper 3:2 entries in the i-menu are planned.

**Desqueeze.** From v0.2.1, with a [desqueeze](desqueeze.md) ratio set, a 3:2 H.265 recording shows in its desqueezed 3:2 shape, and AF areas and touch follow it, as with open gate RAW. In v0.2.0 the view stayed squashed while recording. One limit remains: while a 3:2 H.265 clip records, AF points can't be moved into the top and bottom strips of the frame. Checked in the emulator on the rear screen only.

![Frame size/frame rate page for H.265 8-bit with [3:2] 3840x2560; 30p highlighted, followed by 25p and 24p](../images/h265-open-gate-frame-size-8bit.png)

*The [3:2] 3840x2560 entries at 30p, 25p and 24p on the Frame size/frame rate page with H.265 8-bit as file type.*

![Frame size/frame rate page for H.265 10-bit with [3:2] 4800x3200; 30p highlighted, followed by 25p and 24p](../images/h265-open-gate-frame-size-10bit.png)

*The [3:2] 4800x3200 entries at 30p, 25p and 24p, which come last on the page with H.265 10-bit as file type.*

## Design notes

Each 3:2 size is recorded as a taller version of a regular size the camera already has: 3840×2560 on the 4K UHD path and 4800×3200 on the 5.4K path. The camera's stored frame size stays the regular one, and the patch keeps the 3:2 choice in its own settings, so stock firmware never meets a frame size it doesn't know.

## Tested so far

- In the emulator, one short clip each at 3840×2560 8-bit, 3840×2560 10-bit and 4800×3200 10-bit was recorded and closed, with the right size in the file.
- Choosing a 3:2 entry stores a regular frame size in the camera's own settings every time, from the menu and from the i-menu.

## Still unknown

- Whether the sensor and H.265 encoder can record these sizes. On a camera, trying to record in either size locked up the live display. The cause is being investigated.
- **4800×3200 is the riskier of the two.** It needs more encoder memory than any stock mode, with a calculated margin of about 2 MB. In the emulator the camera froze after recording in 2 of 20 runs at this size, and never in 18 runs of the matching stock size. The cause is not known and may lie in the emulator.
- 50p and 60p, which are not built.
- Real-length clips, heat, sustained recording time, and the remaining-time figures.
- The 3:2 view while recording and playback of these clips on the camera.

See also [known limits](../known-limits.md#open-gate-h265).
