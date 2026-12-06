# Known limits

These are the known limits of how the current build behaves. Each feature page lists its own open questions as well.

## Power-on in movie mode with a stored 3:2 choice or desqueeze ratio

If you switch the camera on with the lever at movie and a 3:2 frame size or a desqueeze ratio was already selected, the patch switches on but the 3:2 frame and the desqueezed view don't appear straight away. They take effect at the first of these:

- starting a recording,
- moving the photo/movie lever,
- inserting or removing a card,
- changing a setting in a menu. Opening and closing a menu without changing anything doesn't count.

A half-press, AF-ON or DISP doesn't trigger it.

## The i-menu and 3:2 frame sizes

- **Leaving open gate.** Open gate is on only while a 3:2 frame size is selected. To leave it, choose any regular frame size: on the Frame size/frame rate page of the video recording menu, or by turning the sub-command dial on the i-menu's frame-size strip. Both switch 3:2 off at once.
- **One quirk in the i-menu's full list.** If you open the full list from the i-menu while a 3:2 size is selected, the list has no 3:2 entries, so it opens with the matching regular size highlighted (for example 6048×3402 30p for 3:2 6048×4032 30p). Pressing OK there without moving the cursor changes nothing, and 3:2 stays on. Move to any other entry, or use the dial or the menu page as above.
- On the i-menu strip, every step onto or off a 3:2 option saves the setting at once. Turning the dial across all ten 3:2 options saves up to eleven times.
- The 3:2 options come after all the regular entries, not next to their 16:9 equivalents.

## A 3:2 choice can come back

The stored 3:2 choice belongs to one frame size and frame rate. Choosing any other size or rate turns it off. One exception: if you change the size or rate while the patch is off, and later return to exactly the same size and rate, the earlier 3:2 choice is active again the next time the patch is on.

## Recording at the moment the patch switches on

If a recording is started by remote, app or HDMI trigger at the moment the patch switches on, that one ProRes clip could be recorded at an inconsistent grade. The patch waits while the record button is pressed, so this concerns only other ways of starting a recording.

## Downgrading with a 60p or 50p 3:2 size selected

The 60p and 50p 3:2 sizes are new in this build. If one of them is selected and you then install the earlier build, that build doesn't recognise the stored choice: its features stay off, the menu shows "CFG error", and its settings can't be saved until you choose a regular frame size. The camera itself starts and works as stock. Choose a regular frame size before going back to an earlier build.

## RAW pre-capture

- Pre-capture RAW files are always High efficiency RAW, whatever RAW compression is set.
- If the card is removed while a pre-capture burst is still being written, the patch switches off as usual but stays off until the camera is switched off and on again, even if a card with the arm file is put back.
- RAW frames stay in the camera's buffer until they are written, so a RAW or RAW+JPEG burst fills the buffer sooner than a JPEG burst.
- What happens if the buffer runs out in the middle of a RAW burst has never been seen in the emulator. The camera freezing until it is switched off and on again, or one RAW file without image data, can't be ruled out.

## Black level flicker fix

- There is no menu switch. The setting is sent whenever the patch is on and the camera sets up the sensor's readout for live view, in movie mode and in photo mode.
- The sensor keeps the setting until the camera is switched off. Switching the patch off in the middle of a session doesn't undo it; a power cycle does.
- Photos taken after the setting has been sent are taken with it still in place. Its effect on stills has not been measured.
- In the emulator the photo live view histogram disappeared for a moment after the setting was sent. Whether a camera does this is unknown.
- At ISO 4500 to 5600 it doesn't help, and it can be slightly worse there than stock.

## Display

- The Log type is chosen on its own row in the video recording menu. The camera's tone mode page is Nikon's own and still reads N-Log whichever Log type you choose.
- Playback shows anamorphic clips squeezed and labels the new N-RAW tiers as High or Normal.
- In rare cases the live view can be one step behind a frame size change until you next move the lever, record or change cards. This affects only the screen, not the recording.
