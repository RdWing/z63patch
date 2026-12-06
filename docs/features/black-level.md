# Black level flicker fix

Status: 🟡 partly shown. The build sends the setting in the emulator. The effect was measured on a real camera with a temporary setting, not with this build.

## What it does

In dark video the Z6III's whole-frame black level jumps a little from one frame to the next, and the shadows flick between green and magenta along with it. You see it as shadows that pump or shimmer while nothing in the scene changes.

The ZR's firmware 2.00 lists "reduced noise in dark areas". One of its changes is a sensor setting that no Z6III firmware sends. z63patch sends it.

## How you use it

There is nothing to set. While the patch is on, the setting is sent each time the camera sets up the sensor's readout for live view: when movie live view starts, and at the start and end of a recording. The camera sets the readout up the same way in photo live view, for example when you leave the zoomed view or close a menu, so the setting is sent there too. The sensor keeps it until the camera is switched off.

## Measured on a camera

I tried the setting on my own Z6III as a temporary change that the camera forgets at power off. Nothing was flashed. Lens cap on, 6K N-Log H.265, 59 clips at 14 ISOs from 800 to 51,200:

| ISO | Black level flicker vs stock | Tint flicker vs stock |
| --- | --- | --- |
| 2500, 3200 | about 0.1× | 0.2× to 0.25× |
| 6400 | 0.2× | 0.25× |
| 800, 1600 | 0.3× to 0.4× | 0.5× to 0.6× |
| 4000 | 0.7× | 0.5× |
| 8000 to 51,200 | 0.4× to 0.9× | 0.6× to 0.8× |
| 4500 to 5600 | no help (up to 1.2×) | no help |

Per-pixel noise, fixed-pattern noise and banding stayed within 2% of stock, and the average black level moved by less than one code value out of 1023. Stock flickers most at ISO 2500 to 5600, so the setting helps most where it's needed, except at 4500 to 5600.

## Design notes

The patch adds one short message to the sensor right after the one the camera already sends when a video mode starts. It uses the camera's own routine for sending it and changes nothing else about how the sensor is programmed. The ZR also sends a second value briefly at each gain change; on the Z6III that value measured the same as stock, so the patch doesn't send it.

## Tested so far

- In the emulator: with the patch on, the message follows the camera's own at movie live view start, record start and record end, and in photo live view after leaving the zoomed view and after closing a menu. Without the arm file, and on stock firmware, it is never sent.
- In the emulator, in photo live view, the histogram overlay was missing from the screen for a moment after the message (seen in two runs of two with the fix, in none of four without). The picture and the menus were the same. The emulator's sensor is a model, so this may not happen on a camera.
- On a camera: the measurements above, made with the same message sent by a temporary test tool.

## Still unknown

- N-RAW, and dim real scenes instead of a capped lens.
- Whether the sensor keeps the setting through exposure and ISO changes during a take. All test clips were at a fixed ISO.
- Any effect on photos. The setting is also sent in photo live view and stays until power off, and no photo has been measured with it.
- Whether the brief loss of the histogram overlay seen in the emulator happens on a camera.
- That the installed build has the same effect as the temporary test.

See also [known limits](../known-limits.md#black-level-flicker-fix).
