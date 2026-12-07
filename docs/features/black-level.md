# Black level flicker fix

Status: 🟢 in the build, experimental. The build sends the settings in the emulator. The effect of the main setting was measured on a real camera with a temporary change, not with this build, and the full sequence has never run on a Z6III.

## What it does

In dark video the Z6III's whole-frame black level jumps a little from one frame to the next, and the shadows flick between green and magenta along with it. You see it as shadows that pump or shimmer while nothing in the scene changes.

The ZR's firmware 2.00 lists "reduced noise in dark areas". One of its changes is a sensor setting that no Z6III firmware sends, which appears to control how quickly the sensor settles its black level: a fast value and a slow one. z63patch sends them the way the ZR does. The fast value goes out right after the camera changes the sensor's gain, so the black level catches up at once, and the slow value follows as soon as the gain is steady, which is what smooths the flicker.

## How you use it

**In video and in live view the fix is always applied while the patch is on. There is nothing to set and no way to switch it off.** The slow value is sent when a live view or movie mode starts, and after each exposure update once the gain has stopped changing.

The only menu control is for single photos, and it has no effect on video. It is off by default: **Stills black level** in the Custom Settings menu, in the shooting/display group next to the burst rows. Off leaves the camera's own capture untouched. On sends the slow value at the start of each single capture as well. High-speed bursts with pre-release take their frames from the live view stream, so they get the slow value either way.

![Custom Settings menu, Shooting/display group, with the row Stills black level: Off highlighted](../images/stills-black-level-row.png)

*Emulator screenshot: the Stills black level row in the Shooting/display group of the Custom Settings menu, set to Off.*

![Stills black level page with the options Off and On](../images/stills-black-level-options.png)

*Emulator screenshot: the Stills black level page with Off and On.*

## Measured on a camera

I tried the slow value on my own Z6III as a temporary change that the camera forgets at power off. Nothing was flashed. Lens cap on, 6K N-Log H.265, 59 clips at 14 ISOs from 800 to 51,200:

| ISO | Black level flicker vs stock | Tint flicker vs stock |
| --- | --- | --- |
| 2500, 3200 | about 0.1× | 0.2× to 0.25× |
| 6400 | 0.2× | 0.25× |
| 800, 1600 | 0.3× to 0.4× | 0.5× to 0.6× |
| 4000 | 0.7× | 0.5× |
| 8000 to 51,200 | 0.4× to 0.9× | 0.6× to 0.8× |
| 4500 to 5600 | no help (up to 1.2×) | no help |

Per-pixel noise, fixed-pattern noise and banding stayed within 2% of stock, and the average black level moved by less than one code value out of 1023. Stock flickers most at ISO 2500 to 5600, so the setting helps most where it's needed, except at 4500 to 5600. The fast value held on its own measured the same as stock.

## Design notes

The patch adds one short message to the sensor after messages the camera already sends, using the camera's own routine for sending it, and changes nothing else about how the sensor is programmed. It keeps no state of its own: it follows the camera's own record of whether the gain is still changing. The stills switch is stored with the patch's other settings.

## Tested so far

- In the emulator, in photo live view, an ISO change from 800 to 3200: each gain change is followed by the fast value, and the slow value returns about a twentieth of a second after the last change.
- In the emulator, in movie mode: the slow value follows each mode start, and during a recording every fast value was followed by the slow one.
- The Stills black level row appears only while the patch is on, switches on and off, and keeps its choice through a restart.
- Without the arm file, and on stock firmware, nothing is sent and the row is hidden.
- On a camera: the measurements above, made with the slow value sent by a temporary test tool.

## Still unknown

- The whole sequence on a real sensor. The camera trials held the slow value; the build also sends the fast value with every gain change, which the Z6III's sensor has never been asked to do.
- The single-photo path with the switch on. The emulator can't take a single photo far enough to show it, so this part rests on reading the code and on replay tests only.
- N-RAW, and dim real scenes instead of a capped lens.
- Any effect on photos. No photo has been measured with either value.
- In the emulator the photo live view histogram was sometimes missing for a moment. Stock firmware did the same once in ten runs there, so it may be unrelated; whether a camera does it is unknown.

See also [known limits](../known-limits.md#black-level-flicker-fix).
