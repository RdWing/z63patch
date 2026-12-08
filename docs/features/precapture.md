# RAW pre-capture

Status: 🟢 works in the emulator. Not yet checked on a camera.

## What it does

The C15 and C30 release modes include pre-release capture: the camera keeps buffering frames while you half-press, then saves the ones from just before the full press. On the stock Z6III these bursts are JPEG only.

With z63patch, C15 and C30 bursts can be saved as RAW, RAW+JPEG or JPEG.

## How you use it

Select C15 or C30 in the release-mode bar. The burst follows the camera's ordinary **Image quality** setting:

| Image quality | What a C15 or C30 burst saves |
| --- | --- |
| RAW + JPEG | A RAW file and a JPEG for every frame |
| RAW | A RAW file for every frame, no JPEG |
| JPEG | JPEG only, exactly as stock |

There is no extra menu row and no setting of the patch's own for this.

## Why the RAW files are High efficiency

Pre-capture RAW files are always High efficiency RAW. The camera already holds each frame of these bursts in that form, at about 3 bits per pixel, so the RAW file is that data as it is: nothing is compressed a second time and nothing is thrown away on the way to the card. A frame comes to roughly 9 MB. Choosing RAW + JPEG writes both files for each frame.

High efficiency★ and lossless would mean holding larger frames, so fewer would fit in the buffer. They aren't offered for these bursts.

## Design notes

The camera's own file writer writes the RAW files. The patch keeps each frame's RAW data until that writer has used it and then lets the camera free it as usual. The patch itself writes nothing to the card and keeps no list of frames of its own, so the number of RAW frames in a burst is limited only by the camera's buffer.

Each RAW file carries the usual embedded previews, taken from the JPEG the camera makes for that frame anyway. Files use the camera's usual names and folders.

## Tested so far

All in the emulator:

- C30 RAW + JPEG: 17 RAW files and 17 JPEGs for a 17-frame burst, in matching pairs. C15 the same with 10 and 10.
- C30 RAW: 18 RAW files and no JPEG.
- C30 JPEG: identical to stock.
- Every RAW file has the full 6064×4040 sensor image and previews that decode; the large previews are the same picture as the paired JPEG.
- Two bursts in a row, and holds of 4 and 8 seconds, with the camera's buffer fully released afterwards.
- A single RAW + JPEG photo outside these modes is unchanged from stock.

## Still unknown

- How many RAW frames a real camera can buffer, and how fast it writes them. The emulator's timing isn't the camera's.
- What happens when the buffer runs out in the middle of a RAW burst. The emulator never got there, so this has not been seen.
- Whether Nikon's and other RAW converters accept the files, and how in-camera playback shows them.
- Battery and heat during long pre-capture sessions.
- Sustained C30/C60 RAW bursts without pre-capture are a separate item [under investigation](../../README.md#under-investigation).

See also [known limits](../known-limits.md#raw-pre-capture).
