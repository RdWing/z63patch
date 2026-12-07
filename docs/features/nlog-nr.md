# High ISO NR in N-Log

Status: 🟢 works in the emulator. Never run on a camera.

## What it does

On the stock Z6III, **High ISO NR** in the video recording menu is greyed out while the tone mode is N-Log, and the camera uses its lowest noise reduction level whatever the row says.

The ZR's firmware 2.00 made the setting available in N-Log and added noise reduction tables for it. Nikon tuned those for N-Log, so they aren't the same as the tables for the normal picture modes. z63patch does the same on the Z6III, with the same tables.

## How you use it

With N-Log selected and H.265 or ProRes 422 HQ as the file type, set **High ISO NR** to Off, Low, Normal or High as you would in SDR.

- **Off** switches the frame-to-frame (temporal) noise reduction off.
- **Low** uses a gentle temporal setting.
- **Normal** and **High** share one stronger temporal setting.

It applies to all three [Log types](log.md), since S-Log3 and Log3G10 are chosen under the N-Log tone mode. N-RAW and ProRes RAW are not affected.

![Video recording menu in N-Log with the High ISO NR row highlighted and set to NORM, while Set Picture Control, HLG quality and Active D-Lighting are greyed out](../images/nlog-nr-row.png)

*Emulator screenshot: High ISO NR available in the video recording menu with N-Log and H.265 10-bit, while the rows N-Log doesn't use stay greyed out.*

![High ISO NR page with the options High, Normal, Low and Off](../images/nlog-nr-options.png)

*Emulator screenshot: the High ISO NR options with N-Log selected.*

## Design notes

The patch lifts the two places where the firmware ignores the setting in N-Log: the menu row, and the point where each video frame's settings are put together. When a Log recording asks for its noise reduction tables, the patch supplies the N-Log ones. SDR, HLG and photos use the camera's own tables, unchanged.

## Tested so far

All in the emulator:

- The menu row can be changed in N-Log for H.265 and ProRes 422 HQ, and stays as stock for the RAW file types.
- An N-Log H.265 recording with High ISO NR at Normal: the level reaches the noise reduction and the N-Log tables are used. SDR and HLG recordings and photo live view never use them.
- For every level and every table family, the tables handed to the noise reduction equal the ZR's.

The emulator has no image sensor, so it says nothing about how the result looks.

## Still unknown

- How strong each level looks on real footage, and whether Normal and High are visibly different.
- ProRes 422 HQ in N-Log: the emulator can't record ProRes, so only the menu and the settings path were checked.
