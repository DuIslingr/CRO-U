# CRO-U v0.8.0: every fix

This page lists every bug fix made since v0.7.5. Most come from CodeRabbit's review of the whole source, where each finding was checked by hand before anything changed; the rest come from pull requests #23 to #32.

## Bugs the original game has too

Every fix below that changes how the game plays was checked against the original's code (the iOS
release, version 3.1.0). These bugs are in the original too; the port fixes them anyway. The rest of
the list is the port's own bugs.

- **Oz stolen by an enemy could come back doubled.** When you defeated a thief, the Oz it took was
  added to the battle's earnings, and an Oz-doubling effect then doubled the whole amount, so a theft
  could turn a profit. Now only what the battle earned is doubled; stolen Oz comes back as it was.
- **A save the device couldn't write went unnoticed.** The original never checks whether a save was
  written, so "Save and Return to Title" could lose the game in play on a full or failing device. The
  port says so and asks "Save data?" again.
- **A Progress Tracker point that couldn't be removed came back.** After a save, the original deletes
  the point without checking; if that failed, the next start offered the older point over the newer
  save. The port no longer offers a point older than the save.
- **Reset Data reported success when files couldn't be deleted.** The original doesn't check its
  deletes. The port names the files it couldn't remove.
- **The floor height after a wall push** was taken from the spot the step was trying to reach, not
  where the character ended up. Found in the original's code; not seen in play.
- **The test for a point inside a slanted wall** could count one exact point beyond its sloping sides
  as inside. Found in the original's code; in practice it can't be hit.

Apart from the stolen Oz, which anyone with an Oz-doubling effect can meet, these show only on a full or
failing device, or not in play at all.

## Saves and the resume point

Fixes without a link came with the review ([#22](https://github.com/DuIslingr/CRO-U/pull/22)).

- If a save failed during "Save and Return to Title", the game went to the title once the error had shown, and the game in play was lost. It now goes back to "Save data?": Yes tries again, No asks whether to leave without saving.
- Answering Yes to the Progress Tracker's resume offer deleted the resume point at once, so closing the game during the fade, or a load that failed, lost it. The point is now set aside while it loads, put back if the load fails and removed once it has loaded; one a crash left aside is offered again.
- Answering No to the Progress Tracker's resume offer deleted the resume point. It is now kept, as in the original: the next Start offers it again, and a save or Reset Data ends it ([#34](https://github.com/DuIslingr/CRO-U/pull/34)).
- A resume point that a save couldn't remove was offered again at the next start, over the newer save. A point older than the save is no longer offered; it is removed instead.
- Reset Data now also removes a resume point set aside by a load that crashed, so it isn't offered after the reset.
- Reset Data ignored files it couldn't delete and still reported a full reset. It now names them and asks you to check the save folder and reset again.
- When data.dat existed but couldn't be read (a sync tool holding it, say), the game wrote the old-format save1..4.dat over it. It now leaves it alone: a save first keeps the unreadable file as `data-unreadable-<time>.dat`, and the title keeps its new-content marks in settings.ini, so the new-content board isn't shown again at every start.
- The title's play time was read from the old save1..4.dat files only, so it showed zero or an old time. It now comes from data.dat.
- The save and load boards showed Olgar's or Dante's face, name and level cap as the game in play has them, not as the save on the board has them. They now follow the save.
- A damaged party record loaded as zeros. Such a save is now marked "incomplete". Numbers in a save are read in full and kept in range, and item counts are capped at 99.
- A party member's missing gene plates were filled in from scenario 0's start whatever the save's scenario, and a short record could put start plates over a whole one's. They now come from the record's own scenario, record by record.
- The Vita save import in Options replaced the saves one at a time, so a crash partway left a mix of old and imported saves without a word. It now records the import before changing anything; the next start finishes it before any save is read, never puts a save back over a slot saved or deleted since, and tells you before the title if it could only partly finish. ([#25](https://github.com/DuIslingr/CRO-U/pull/25))
- A lock file, `.vita-import.lock`, now keeps the game's import, the start's recovery, an archive's preparation and `tools/import_vita_save.py` from running over each other. ([#25](https://github.com/DuIslingr/CRO-U/pull/25))
- A new Vita save import renamed its record over an earlier unfinished import's, losing track of that import's backup. The earlier record is now kept beside it, and put back if the new import is taken back. ([#26](https://github.com/DuIslingr/CRO-U/pull/26))
- A Vita save import that was taken back could make an earlier, finished import look unfinished, so every start after a save reported "Partial". A finished earlier import is now cleared first; if its record can't be removed, the import stops. ([#30](https://github.com/DuIslingr/CRO-U/pull/30))
- A Vita save import stopped at the wrong moment could hide an earlier unfinished import, and the next start took the profile for idle. The earlier record now gets its second name before the new one replaces it, in one step. ([#30](https://github.com/DuIslingr/CRO-U/pull/30))
- A Vita save import whose old data.dat couldn't be replaced went on to a title that still showed the old saves. It now says so and stays on the board.
- Vita save import: malformed values (ids, counts, item sheet ids, HP) are refused with a message instead of being written into a broken save.
- Vita save import: a successful import whose message couldn't be formatted was reported as a failure. It now reports success, in English if need be.
- Vita save import: taking back a failed import copied each backup through `<name>.restore` beside the save - overwriting a file of that name - and a failed copy could leave the live save damaged. Each backup is now copied in the import's own staging folder and renamed over the save, so a failed copy leaves the save as it was.
- Vita save archives picked on Android: what isn't a save is now limited too (1 GiB and 10000 entries), as a solid .7z has to decode it just to skip it.
- `tools/import_vita_save.py` (Omega): Dante's scenario-0 stats lost 10 HP and 1 point per stat for each level from 20 to 32. They no longer do. A suspend point in a place the port doesn't have falls back to the manual save.
- `tools/import_vita_save.py`: a CR3 save whose sections aren't the right kind is refused with a clear error; a restore after a failure stages every copy first, rolls back by rename and lists what failed with the backup folder; save files that are links are refused; the manifest's checksums come from the very bytes converted.
- `tools/import_vita_save.py`: new files go in without overwriting anything, and a marker written before the first replacement makes the next run refuse until the earlier one is sorted out.
- `tools/import_vita_save.py`: where hard links can't be made (FAT / exFAT), a new save was written in place, so a kill mid-write left a cut-off save. It is now renamed into place whole, or the import refuses and nothing is made. ([#26](https://github.com/DuIslingr/CRO-U/pull/26))

## Field and puzzles

Fixes without a link came with the review ([#22](https://github.com/DuIslingr/CRO-U/pull/22)).

- Esc on the field or the title closed the game at once, even mid-conversation, and so did one press of Android's Back. Both now ask "Quit the game?" with No selected. The window's close button still quits at once, and a controller's × never quits. ([#31](https://github.com/DuIslingr/CRO-U/pull/31))
- Hiding the leader (P, or `--no-player`) froze the field: scenes, fades and Options' Return to Title stopped. They now carry on.
- With Show Background on (the default), a room with no fixed camera, such as the prologue's d0550, never started its entry scene. It now does.
- On the first frame after a room change, the new room's painting and people could be drawn through the old room's camera, and a script's camera lagged a step behind the models. Both now use the camera from after the step.
- A short warp (under 40 units) slid the leader to his new place over one step. He now appears there at once.
- A warp to a map that couldn't be loaded left the leader on the old room's floor as if it had worked. The warp now fails.
- Losing a battle when the Ark couldn't be loaded ran the Ark's scene on the battle's field. It now returns to the title, as a game over does.
- Pressing T in a puzzle room already cleared read past an empty grid. It now does nothing.
- Holding T repeated the ability about 30 times a second: grabbing and dropping a PK block in turn, teleporting, or spending ESP. Key repeats of T and F5-F7 are ignored in puzzle rooms, and Toughness takes one tap at a time, so one action costs one ESP.
- After the window lost focus or a controller was swapped, the first R3 press was refused, so a lifted PK block couldn't be taken again. The first press now works.
- With the Vita layout, the field bar moved again on a stick still held through a focus loss. It now waits for the stick to come back to the middle.
- Field Speed also sped up the map screen's fades and pages. It no longer does.
- The test for a step crossing a wall could be fooled by a wall wider at the bottom than the top, stopping a step that passed above it. It now checks properly, whichever way the wall's corners run.
- After a wall pushed the leader back, the floor height was still that of the spot before the push. Floor and body height are now read at the corrected spot.
- Event scripts with bad data could overflow: sums now wrap in a defined way, dividing the smallest number by -1 is defined, and calls nested too deep stop with a script error instead of running over.
- Event scripts: a jump to a frame of an empty scene uses frame 0; a loop's counter starts afresh the next time the loop is entered; a warp or an expression whose data can't be read now stops instead of going on with bad values.

## Battles

Fixes without a link came with the review ([#22](https://github.com/DuIslingr/CRO-U/pull/22)).

- The Infinite HP cheat also refilled enemies at Risk Breaker and at moves that cost the user HP. It now refills the party only.
- A revive blocked by the story still showed the member rising. It no longer does.
- A revive in the story battle where the enemies hold the Break did nothing: the port ran it through that battle's no-healing rule, which the original applies to heals only. It now brings the member back, as in the original ([#34](https://github.com/DuIslingr/CRO-U/pull/34)).
- A party member knocked out during a round kept statuses, element, guard and pair. They are now cleared at the end of the round.
- Taking back a Defend (choosing that member's command again, or going back to the first page) left the guard pose up, which also hid the member's flinches. The member now stands up; choosing Defend again plays the pose again.
- The pad's cursor could stop on Items when nothing there could be used. It now skips it, as the Items list does. The button stays lit, as in the original, so a tap still explains why.
- A set-piece stage change whose stage file couldn't be read left an empty stage. The current stage now stays, and the battle goes on.
- A counter with no valid action fell back to a plain attack even for enemies, using a character that isn't set for them. Only party counters fall back now; otherwise nothing is queued.
- Oz won back from a thief was doubled by the double-Oz bonus, and the result screen counted differently from the purse. Only earnings are doubled now, and the result screen shows what is added.
- Plates 501 to 504 didn't count as owned, so a battle could drop one you already had. They now count.
- When an item or MP shortage cancelled an action, its queued extra turn still went ahead. It is now dropped too.
- A class check could shift a number by a negative or too large amount, which C++ leaves undefined. The shift is now kept in range.
- Gene growth was added up in a type that could overflow. It is now summed wider and kept in range.
- The battle animation table was read past its first row by pointer arithmetic, which C++ leaves undefined. It is now indexed by row and column; the same animations play.
- Battle effects copied the skeleton's pose for every mesh they drew. They now share it.

## Camp, menus and Options

Fixes without a link came with the review ([#22](https://github.com/DuIslingr/CRO-U/pull/22)).

- Opening Options or the manual over a scene with the skip held (X, the pad's □ or the skip corner) left the skip on, and the scene's dialogue turned unseen behind Options. Opening them now lets go of everything held, and no skip is taken up while they are open. ([#29](https://github.com/DuIslingr/CRO-U/pull/29))
- The question board ("Quit the game?", and Options' and the title's questions) darkened only the 4:3 screen, leaving a bright band at the sides in a wider window. It now darkens the whole window. ([#31](https://github.com/DuIslingr/CRO-U/pull/31))
- Camp Items opened on the current category even when it was empty, showing "Nothing here" with items elsewhere, and a list emptied by using an item stayed empty. It now moves on to the first category holding something, as the original does.
- Options > Vita Assets / Android Assets showed "None (next start)" for a copy found in `vita/` or `android/` and in use. It now shows that folder's name. ([#25](https://github.com/DuIslingr/CRO-U/pull/25))
- A found Vita or Android copy couldn't be turned off, and `vita=none` in settings.ini was ignored for it. Left / Right now turn the add-on on and off; a copy that is the whole game stays the game. ([#25](https://github.com/DuIslingr/CRO-U/pull/25))
- Options' Vita / Android Assets said "Used from the next start" even when settings.ini couldn't be written. They now say it wasn't saved, and picking the folder again retries.
- After a focus loss, a pressed menu control stayed lit until the next click. It is now let go.
- A Yes / No held down when Options opened over it was answered when you let go. Letting go now does nothing while Options or the manual is open.
- Character Select read data.dat two or three times a frame. It now reads it once when the page opens.

## Text and sound

Fixes without a link came with the review ([#22](https://github.com/DuIslingr/CRO-U/pull/22)).

- Outlined text had a faint see-through ring between the letter and its outline. The outline now covers it.
- Invalid UTF-8 in text (overlong forms, surrogates, values past U+10FFFF) was decoded as if valid. It now shows the replacement character.
- A translated message with an over-long placeholder number could stop the game. Such a placeholder is now shown as written.
- Fonts: a glyph neither font has was taken as covered by the Cyrillic fallback; coverage now asks for the glyph itself, as drawing does.
- Fonts: some glyphs came out wrong in fonts whose character map adds an offset to its glyph list; the offset is now applied, as the OpenType spec says.
- Fonts: a font file is checked to hold its tables before it is opened; a font that fails to load no longer leaves the old face in use under its name; switching fonts no longer reuses labels drawn in the old one.
- Android's fonts.xml written with single quotes or spaces around `=` wasn't read. It is now.
- A sound fade jumped to full volume when a volume was changed mid-fade. The fade now carries on.
- A music track that couldn't be refilled, or looped to a point past what could be decoded, spun forever. It now ends.
- Switching to a Vita music track that couldn't be opened stopped the current music first. The new track is now checked before the old one stops.
- Voice lines: the clip count came from the old list when the Vita list was in use, so lines past the Vita list's end were asked for and failed. The count now comes from the list in use.
- Starting the sound system again didn't release the old device and voices. It now does.
- Damaged sound files are refused instead of read past their end: CAF packets of zero length or past the data, impossible sample rates, chunk sizes that wrap, AT9 files with negative counts, AAC set-up data with deep nesting or past its box, and frames whose channel count differs from the file's.
- An AAC decoder that couldn't be opened was used anyway. It is now checked.
- Decoded sound effects are now cached by position, length and channel count, with a 512 MiB limit, and one that fails to decode leaves an empty slot, not part of a sound.
- The music cache's checksum started from the wrong value. It now uses the standard one.

## Graphics

Fixes without a link came with the review ([#22](https://github.com/DuIslingr/CRO-U/pull/22)).

- With Widescreen off in a window wider than 4:3 (fullscreen on a 16:9 monitor, say), a painted room spilled into the black bar on one side, so the picture looked pushed aside. The bars are now kept black in every layout. ([#32](https://github.com/DuIslingr/CRO-U/pull/32))
- See-through texels in PVRTC textures (258 room layers and one character, c101) were drawn fully solid at their most opaque. They now blend at 238/255 at most, as iOS hardware decodes them.
- Options > Graphics offered FSR 4 on Android, ARM and 32-bit builds, where it can't run. The Upscaler row now wraps past it to Off there.
- The Anti-aliasing row showed "Off" or the MSAA setting while FSR 4 was on. It now shows "FSR 4" or "FSR 4 Native AA".
- Changing the frame-rate limit (30 to 60 with VSync off, say) could leave the limiter never waiting again. It now starts afresh when the limit changes.
- OpenGL: the Sharp texture option didn't apply to magnified 3D textures, as it does on Vulkan. It now does.
- Menus: a slanted bar cut by a scrolling band lost its slope at the band's edge. It now keeps it.
- Vita layout: the top edge used for touch areas ignored the shift of two screen layers. It now includes it.
- Vulkan: when the window's surface was lost or couldn't be made again, the swapchain was built from a failed query or reused after a failed rebuild. The surface is now marked stale and tried again next frame.
- Vulkan: a frame the GPU refused (out of memory, say) could leave the next frame waiting forever. The frame is now skipped with its slot released, the swapchain is rebuilt, and FSR's first-run set-up is redone if it was in that frame.
- Vulkan: a failed texture or mesh upload left half-made resources behind or was waited on without end. Uploads now roll back whole, a failed wait is retried, and memory is freed only once the GPU is done with it.
- Vulkan: a draw whose texture binding or pipeline couldn't be made went ahead with stale bindings. It is now skipped, and a failed pipeline isn't kept.
- Vulkan: a screenshot read could see the image before the GPU had finished writing it. It now waits for the write.
- Vulkan: changing texture filtering kept nothing if the new samplers failed. The current ones now stay until the new ones exist.
- Vulkan: MSAA could ask for a sample count the GPU doesn't support. It now picks only supported counts.
- Vulkan: the pipelines named a stencil format no pass uses. It is no longer named.
- DLSS: a failure at one window size turned it off for good. It is now tried again when the window size changes - and only then, so the DLSS / MSAA choice no longer flips every frame.
- FSR 3: two of its fixed samplers weren't passed to the GPU, and its mip pass failed at very small render sizes. Both are fixed.
- FSR 4: the GPU features it needs (cooperative matrix, 8-bit floats) are now switched on where the GPU has them.
- macOS and iOS: the Vulkan instance now asks for the Metal objects MetalFX needs, as the Vulkan extension requires. (Not tested: no Mac.)
- OpenGL: a shader that failed to compile or link went on with an empty program and leaked its partner. Both are now checked.
- A HUD texture that couldn't be uploaded replaced the old one with nothing. The old one now stays. The renderer refuses to start if its plain white texture can't be made.
- Motion vectors for points at or behind the camera came out huge, upsetting upscalers. They are now zero there.
- Vita textures in two formats weren't marked as having no transparency, as the others are. They now are.
- HD textures in DDS: rows were read at the wrong width when the file states its own, and the image was made before its pixels were checked to be there. Both are fixed.
- Replacement models (.glb): a texture that failed to decode left the mesh untextured instead of falling back; sparse data, data outside its buffer and node loops are now refused before the original model is replaced.
- A model mesh with no positions is dropped, and skinning no longer reads past the mesh's points.

## Setup, game files and shared folders

Fixes without a link came with the review ([#22](https://github.com/DuIslingr/CRO-U/pull/22)).

- A decrypted Prequel Trilogy dump copied into `vita/` as it comes (its `app/` and `addcont/` folders) was never found, because Omega's data is in the add-on, where no start looked. It is now copied into `vita/PCSG00457/` ([#35](https://github.com/DuIslingr/CRO-U/pull/35)).
- The four Chaos Rings ports can share one game folder. Setting up CRO-U's Vita copy deleted the other ports' copies in the shared `vita/PCSG00457/`. They are now kept, and put back if the setup fails.
- A setup cut short could put a part-copied Vita game in place. The setup now writes down what it moves, `PCSG00457.carried`, and a recovery puts back only that; a list left by an earlier run is cleared, and a recovery by any port puts back every game's moved copy.
- A `PCSG00457.carried` list that existed but couldn't be read counted as empty, so recovery dropped the other ports' copies with it. The list and the copies are now kept, and the next setup stops before them. ([#23](https://github.com/DuIslingr/CRO-U/pull/23))
- Dropped-file installs (`ios/`, `android/`, `vita/`, `translation/`) ran with no lock, so one could sweep away another run's copy mid-write. Each takes its folder's `prepare.lock`, and the trilogy's setup and recovery take `vita/PCSG00457.lock`, shared by all four ports. ([#23](https://github.com/DuIslingr/CRO-U/pull/23))
- CRO-U's setup cleaned up every temporary and backup file it found, so it could delete or restore another port's install in progress. Its files now carry a `cro` tag (`.cro.part`, `.cro.old` and so on) and it cleans up only its own. ([#24](https://github.com/DuIslingr/CRO-U/pull/24))
- Another port marking a dropped archive as done in a shared `.unpacked` record made CRO-U skip it for good. Each port now keeps its own record. ([#24](https://github.com/DuIslingr/CRO-U/pull/24))
- A new copy of the game removed the copy already there before it was checked, so a copy that didn't read replaced a working one, and a failed rename left neither. The new copy is now checked first, the old one set aside until the new one is in, and put back if anything fails. Folders left as `.part` or `.old` are never taken for game data.
- A rejected `.ipa` replaced the working app before it was found wanting. It is now checked first. An `.ipa` whose app name holds `\`, `:` or starts with a dot is refused.
- A dropped Vita archive whose install failed was marked done and never tried again. It now stays to be tried at the next start.
- Records of unpacked archives matched part of a name, so a different file of the same size could be skipped. Whole records are now matched.
- Zip archives: an entry is held to its stated size and its CRC checked; a failed close counts as a failed write; a directory that runs past its end, or an entry name holding a NUL, is refused.
- A Vita install whose `config.yml` pointed back at itself looped. Redirects now stop after two.
- The Vita decryption's HMAC copied from an empty key's null pointer, which C++ leaves undefined. An empty key is now skipped.
- A folder that couldn't be listed during a copy was copied in part without a word. It now fails the copy.
- A setup attempt that failed could report the results of the one before it, and one that stopped early left the setup's scripted mode changed. Both are fixed.
- The setup's progress window showed a translated label as garbage, since its text drawing is plain ASCII. A translated label now goes in the window title. The window also starts and stops SDL's video properly.
- Portable mode: the first portable start switched to the portable folder before every file was copied, and a marker that couldn't be written or removed could later copy older files over newer ones. The per-user folder now stays in use until the copy is complete and its marker is right; it is tried again at the next start. A copy into a folder inside the one being copied is skipped.
- Damaged game files are refused instead of read past their end: models (headers, index runs, section counts), animations, battle data, collision, events, OBB and its classes.dex, PSARC archives, PVRTC sizes, Vita PFS pages and SELF programs, and compressed data. Battle data is also cleared before a reload, and a model whose skeleton loops back on itself has the loop cut instead of being refused.

## Android and iOS

Fixes without a link came with the review ([#22](https://github.com/DuIslingr/CRO-U/pull/22)).

- Android wrote no log file, only the system log, which needs a computer to read. `chaosrings.log` is now written to the game folder, `Android/data/local.preservation.chaosringsomega/files/`, and the log records the screen size the GPU was given ([#36](https://github.com/DuIslingr/CRO-U/pull/36)).
- With the Vita copy as the game, Options' Android Assets row is off, but its hint still offered Left / Right. It now says the game runs from the Vita copy alone ([#36](https://github.com/DuIslingr/CRO-U/pull/36)).
- The APK named no icon, so launchers showed Android's robot. It now has the port's own icon, adaptive with a themed layer on Android 13+. ([#28](https://github.com/DuIslingr/CRO-U/pull/28))
- Options' Vita / Android Assets rows did nothing on Enter on Android, which has no folder dialog, and their hint didn't say where to put the files. Enter now turns the add-on on and off, and the hint names the game folder's `vita/` and `android/`. ([#25](https://github.com/DuIslingr/CRO-U/pull/25))
- APKs unpacked from a dropped `.apks` / `.xapk` were called `base.apk`, so another port's in a shared `android/` could replace CRO-U's. They are now named after the package. ([#25](https://github.com/DuIslingr/CRO-U/pull/25))
- On phones, changing a video setting stalled for about a second, waiting for a window resize that never comes. It no longer waits.
- A picked `.zip` holding the OBB was dropped. It is now accepted.
- Android setup: a failed root lost the files picked for it, and a failed import could lose a working OBB. Picks are now given back, and files being replaced are set aside and put back if the release doesn't come out whole; a file made earlier in the same try is replaced, not set aside as an original.

## Command line

Fixes without a link came with the review ([#22](https://github.com/DuIslingr/CRO-U/pull/22)).

- `--selftest` wrote your settings.ini: the orientation check left the lock on and flipped, and the Progress Tracker check wiped the list of tutorial messages already seen. Both now use a test folder of their own, and each settings test checks the redirect before writing.
- `--android` didn't find the APK beside a bare OBB name or a Windows path with backslashes, and with several `main.*.obb` files the folder's order decided. Both are fixed: every OBB is tried against every APK.
- `--android none` (or `CR_ANDROID` / settings.ini `none`) was overridden by a stored path or an `android/` beside the build. It is now honoured.
- `--prepare` said "Your copy is set up" and exited 0 even when it couldn't write prepared.txt, and the next check then said it wasn't. It now fails with exit 1.
- `--set` values written differently from how the game saves them (050, or out of range) leaked into settings.ini. They no longer do.
- `--translation sys.evt` (a bare name) was refused. It now works. In a translation folder holding two files of one name, the shallowest one is used.
- `--capture` saved an unrelated picture when `--event`'s script couldn't start, ignored `CR_CAPTURE_EVERY` frames it couldn't write, and opened the save screen after `--save-screen clear` failed to write its save. Each now fails with a non-zero exit.
- `--give-items` ranges backwards or outside 1 to 1000 could run away. They are now refused. `--at` values are kept to each menu's range.
- `--explore` stopped "stuck" when an exit it remembered had since gone. It now searches on through the exits the room offers.
- `--export-models` exited 0 when some models failed; it now fails, still writing the rest. Exported animations: rotations near a sign flip, actions with empty tails, impossible lengths and skeletons with several roots are now handled.
- `--export-textures` and `--export-models` wrote straight to the file, so a failed write left a cut-off file that later runs took as done. They now write through a temporary file.
- `--export-textures`: an alias (`.cralias`) was written to a Vita picture that failed to save. The iOS picture is now exported in its own right then, and a failed alias counts as a failure.

## Tools, builds and tests (developers)

Fixes without a link came with the review ([#22](https://github.com/DuIslingr/CRO-U/pull/22)).

- CI: pull-request builds got the Android release key; they no longer do. A release tag without the key now fails instead of publishing a debug-signed APK that can't update earlier installs.
- CI: linuxdeploy is pinned to a release and checked against its SHA-256 digest, instead of running whatever "continuous" held.
- CI: the macOS Homebrew-link check never failed the job; it now does. The iOS version comes only from an X.Y.Z tag, and no empty version is passed without one.
- Linux builds use the bundled faad2 instead of the runner's, and the archives carry the libatrac9, FidelityFX, HEVAG and faad2 licences.
- CMake: the text catalogue list reruns when a catalogue is added or removed; glslc is looked for in the right folder; the fetched liblzma is set up again on every configure.
- Docs: Vulkan on macOS needs 12 (macOS 11 runs OpenGL); the llvm-mingw toolchain path is given from `engine/`; the README's HD-texture step mentions `--source <folder>`.
- Paths are turned into text in a way that builds as C++17 and C++20.
- crtool: folder listings are checked; empty arguments are refused; a missing model, an unreadable file, a failed file in `mctinfo`, a rest pose off by more than 1% in `smooth`, a missing data220 bank and an empty comparison in `vitasfx` now count as failures; `trace` exits non-zero on a missing script, a script error or the step limit.
- crtool: `effects` checks header offsets and payload ranges; `npcloads` exercises the real loader, uses a seeded generator and fails on unfinished trials; `vitaaudio` reads samples byte by byte; `events -v` resolves the same-map markers; `trace` checks its numbers; `gltfcheck` removes its .glb after a failed import; `music` compares with the selected track count.
- `ui_strings.py --check` with `--new` is now an error.
- Tests: the Android font test and the atomic-file test no longer pass on a missing entry or file; AES-256's FIPS-197 answer and a split in-place CBC decrypt are checked; the outline test expects the fixed coverage; the Vita-import tool's bad-nibble and failed-restore tests now test what they claim; tests run with a non-ASCII temp folder on Windows.
- Self-test checks: missing fixtures, actors, action definitions and NPC models are reported instead of crashing; the graphics recovery check keeps the GL context alive until the new one is ready; the candle-puzzle search refuses more than 20 switches; the exit check reloads the source room first.
- `tools/hd_textures.py`: waifu2x and Real-ESRGAN are found with `.exe` on Windows; the edge fill pads instead of wrapping; `--max` is capped at 8192; aliases are made beside and renamed in, and an alias is redone when its picture changed.
- `tools/mct.py`: see-through PVRTC alpha as the engine now decodes it, PVRTC RGB textures opaque, and 4-bit palettes read the right number of bytes.
- `tools/evt.py`: overlapping instructions counted properly, negative offsets refused, only the zero marker skipped, both entry tables walked, optional blocks bounds-checked, headers checked up front, nesting limited to 64, Break ends a block, and EvrStart's table ends where code starts.
- `tools/gen_tables.py`: the generated files keep the stage alpha-model table and the battle animation table width, are written through a temporary file, and reads are bounds-checked.
- `tools/anim_check.py`, `cmp.py`, `descx.py`, `dis.sh`, `annotate_stubs.py`, `hilzw.py`, `macho.py`, `mca.py`: the reverse rotation, surplus empty segments, an empty ratio, header and section checks, predicated and multiple stores, literal pools outside the file, missing symbols, the KwKwK case, sub-blocks past the input, ranges inside the segment and truncated keys are now handled.
- Ghidra scripts: names read as UTF-8; name agreement and mangled names taken only from confident matches; exports fail on a write error; a stale movw no longer pairs with a later movt; function matching keeps held pairs out and searches the right length buckets without dividing by zero; renames are checked before any is made; functions start at exact instruction starts in executable blocks; Vita set-up rows and failed imports are checked.
- `tools/re_setup_android.sh` keeps each ABI's library apart; `tools/vita_self.py` checks segment ranges and writes the ELF in full before reporting success.
