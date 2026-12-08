# Known limits

These are the known limits of how the current build behaves. Each feature page lists its own open questions as well.

## Seen on a camera

v0.2.1 has been installed on the author's own Z6III (firmware C2.01). The camera starts, and the arm file switches the patch on. Seen on that camera so far:

- **Don't record in the H.265 3:2 modes.** Both H.265 3:2 sizes, 3840×2560 and 4800×3200, can be selected, but trying to record in either locked up the live display. Don't record in these modes until this has been investigated. See [Open gate H.265](features/h265-open-gate.md).
- After arming, menus sometimes show blank lines, for example in the video recording menu. They show properly after leaving the menu and opening it again.
- Some of the new 3:2 labels are cut off: in the Frame size/frame rate menu, and in the live view standby display with H.265 3:2 selected.
- With H.265 10-bit as file type, the Frame size/frame rate page lists the [3:2] 3840x2560 rows twice (30p, 25p and 24p, then the same three again). One of the two blocks does nothing when chosen; it will be removed in the next version.

Every other feature has not yet been checked on a camera.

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

## Going back to an earlier build

This build stores some choices in a form earlier builds don't know: a 60p or 50p 3:2 size, an H.265 3:2 size, ProRes RAW quality Normal, and Stills black level On. If one of them is stored and you then install an earlier build, that build doesn't recognise the stored settings: its features stay off, the menu shows "CFG error", and its settings can't be saved or reset. The camera itself starts and works as stock.

Before going back to an earlier build, choose **Reset patch settings** in this build, or choose a regular frame size, ProRes RAW quality HQ and Stills black level Off.

In this build, Reset patch settings also clears stored settings the build can't read, so a "CFG error" here can always be reset.

## Viewfinder playback of open gate RAW clips

**v0.2.0 only: don't play back open gate N-RAW clips in the viewfinder.** In v0.2.0 the viewfinder playback picture of these clips (6048×4032, 4032×2688 and their 1920×1080 proxy files) is larger than the memory the camera sets aside for one playback frame, by about 390 KB per frame. If you still have v0.2.0 installed, review these clips on the rear screen or a computer and set the monitor mode to monitor only.

From v0.2.1 the patch limits that picture to the memory available. It was found and fixed by reading the code; it has not been seen on a camera, and the emulator can't play clips, so the fix is checked by tests on the code only.

What the limit costs:

- In the viewfinder, an open gate RAW clip plays back at 1344×896, a little smaller than the viewfinder's full width.
- On some HDMI output modes the playback picture of these clips is smaller than it could be. The limit is deliberately cautious there.
- The rear screen, other clips and live view are unchanged.

## Open gate H.265

- **Don't record in the H.265 3:2 modes.** On the author's camera, trying to record in either 3:2 size locked up the live display. See [Seen on a camera](#seen-on-a-camera).
- At 4800×3200 the camera froze after recording in 2 of 20 emulator runs. See [Open gate H.265](features/h265-open-gate.md).
- The 8-bit 3:2 entries can also appear on the 10-bit list and the other way round. Choosing one that doesn't match the current file type does nothing.
- With a Desqueeze ratio set, a 3:2 H.265 recording shows in its desqueezed 3:2 shape from v0.2.1 (in v0.2.0 the view stayed squashed). While it records, AF points can't be moved into the top and bottom strips of the frame, the same as with Desqueeze Off.
- The i-menu has no H.265 3:2 entries. Turning its dial away from the stored entry switches to a regular frame size; turning back restores 3:2.
- Moving through the menu can clear an H.265 3:2 choice; if the 3:2 frame is gone, choose the entry again.

## RAW pre-capture

- Pre-capture RAW files are always High efficiency RAW, whatever RAW compression is set.
- If the card is removed while a pre-capture burst is still being written, the patch switches off as usual but stays off until the camera is switched off and on again, even if a card with the arm file is put back.
- RAW frames stay in the camera's buffer until they are written, so a RAW or RAW+JPEG burst fills the buffer sooner than a JPEG burst.
- What happens if the buffer runs out in the middle of a RAW burst has never been seen in the emulator. The camera freezing until it is switched off and on again, or one RAW file without image data, can't be ruled out.

## Black level flicker fix

- In video and live view there is no switch. The settings are sent whenever the patch is on.
- The sensor keeps the last value until the camera is switched off. Switching the patch off in the middle of a session doesn't undo it; a power cycle does.
- With Stills black level Off, single photos are captured as on stock, but a photo taken from live view follows a live view in which the slow value was sent. Its effect on stills has not been measured.
- The fast value is sent with every gain change, many times a second while the exposure is moving. This has not yet been checked on a Z6III sensor.
- At ISO 4500 to 5600 the fix doesn't help, and it can be slightly worse there than stock.

## Display

- The Log type is chosen on its own row in the video recording menu. The camera's tone mode page is Nikon's own and still reads N-Log whichever Log type you choose.
- Playback labels the new N-RAW tiers as High or Normal.
- Playback of clips is built to follow the Desqueeze ratio set at the time, not the ratio used when the clip was shot, and it applies to every clip. This is untested: the emulator can't play back recorded clips.
- In rare cases the live view can be one step behind a frame size change until you next move the lever, record or change cards. This affects only the screen, not the recording.
