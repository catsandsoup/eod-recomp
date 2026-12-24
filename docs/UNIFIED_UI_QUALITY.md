# Unified UI: what great is, and how to tell
For the LLM finishing the menus. `UNIFIED_UI_ACCEPTANCE.md` says when a task is done; this says what good looks like, how it feels, and how to find out through the game MCP, the code and play. Values: `UNIFIED_UI_HANDOFF.md` 2 and 3. Delete with the acceptance file.

## 1. The idea
A player on a sofa, pad in hand, wants to wreck cars. The menu is the first minute of that fun, not a form in front of it. Great = big real pictures of the game, one clear thing to do, and an answer to every press before the player has thought about it. Someone who never saw the game starts a race in under 30 s without reading a sentence twice; someone who has played for 100 hours crosses the same menus by muscle memory.

Three questions decide every design doubt, in this order:
1. Does the player know at a glance where they are, what is chosen, and what A does?
2. Did the press do exactly that, at once?
3. Is it beautiful? Only then add anything.

## 2. How great feels
| Moment | Great | Not good enough |
|---|---|---|
| Press a direction | The ring is on its way in the next frame, lands in 0.1 s, the tile warms and grows a little, the heading changes to match | Ring jumps, lags, or the heading still speaks of the old tile |
| Hold a direction | A steady walk with a clear stop: a nudge at the end of a shelf, lists wrap | Skips tiles, runs past, or stops dead with no sign |
| Press A | Something visible or audible at once, then the page moves in. Loading says what is happening | Nothing for a moment, so the player presses again and starts two things |
| Press B | Exactly one step back, on the very tile you left | Focus on the first tile; two levels lost; stuck |
| Change a value | The new value slides in from the side you turned to, the bar follows, the race really changes | Number changes and nothing else does |
| Press ten things fast | Every press counts, in order, the page never blanks, and you end where the presses say | Animations queue up, presses are eaten, a dialog opens under another |
| A risky choice | A calm question naming what is lost, opened on the safe answer | "Are you sure?" with Yes chosen |
| Something breaks | One sentence: what happened, and a button that helps | An error code, a black screen, silence |
| A race ends | The win or the wreck gets its moment, then your place, then what next | Cut to a table |
| Come back tomorrow | Everything as you left it, and the main button is what you most likely want | Setup again |

Calm beats busy: one thing moves at a time, and it moves because the player did something. Motion explains where things went; it never decorates and is never waited for. With "less movement" on, everything still makes sense.

## 3. How great looks
- Squint at the screenshot: one bright thing (what is chosen), one big title, one picture. If two things compete, one is too loud.
- The picture is this game: this track, this car, not a grey plate. An empty tile is a defect.
- Words sit in clear space. Same left edge down the page, same gaps between tiles, optically centred numbers. Off by a few pixels reads as cheap.
- Everything readable from 3 m: nothing under 26 units of 1080. Text shrinks before it is cut, and is never cut in a title, a value or a button.
- Ultrawide shows more picture, not wider text. 4:3 and large text drop the least important thing first, never a control.
- Words a mate would say: "Leave the race? You lose the points from this Eve." Verbs on buttons ("Race now", "Take this car"), never OK/Submit. No jargon, no exclamation marks, no blaming the player.
- Compare with the finished pages, not with an idea: `docs/mockups/main_menu/built/*.jpg`, Home, Quick Race, Workshop. A new page must look as if the same person made it on the same day.

## 4. Judging through the game MCP
One game at a time, a build newer than the last edit, real input only. `game_command` and `race` launch are for setup, never proof that a menu route works.
1. **Arrive as a player.** `game_launch` (1920x1080), walk there with `game_pad`. Use `game_wait` for a screen or widget; do not guess delays.
2. **Look before you read.** `game_screenshot`, and write down in one line what you see chosen and what you would press. Then `game_ui`: does the selected id agree? If you had to read the ids to understand the picture, the page fails.
3. **Zoom.** `region` returns full resolution: check title edges, tile corners, longest name, prompts, bottom right. The normal picture is 1280 wide and hides soft text and 1-2 px faults.
4. **Full loop.** Every tile: go there, press, come back. After Back the selected id must be the one you left.
5. **Rhythm.** Presses of 2 frames with 2-frame gaps, 10-20 in one `game_pad` call. Work out by hand where it must end, then compare with `game_ui`. Then opposites (right-left, A-B, LB-RB) and two buttons in one step.
6. **Three devices.** Same trip with pad, `game_key`, `game_click` / `game_mouse`. Leave the pointer resting on a tile and use the pad: focus must not be stolen. Prompts change with the device.
7. **Time.** `game_pad` and `game_mouse` return frame times. Look at the worst frame, not the average: one 100 ms frame on opening a page is felt. Repeat; first opening (pictures loading) and second opening are different results.
8. **Motion.** One screenshot cannot prove an animation. Take several during it: no blank frame, no old words over new ones, nothing outside its tile. Say that you judged frames, not motion.
9. **Worst data.** Longest track and mode names, 128 drivers, 0 and 1 items, no saves (`player_data: false`), no network, 200 % text, high contrast.
10. **Close.** `game_state` and `game_log` for faults, then `game_stop`.
Do not trust: "no error in the log", a page seen only once, a test that presses ids instead of walking, or your own memory of how a page looked. Open the screenshot.

## 5. Great in the code
- A page is a description, made anew each frame: `board::Screen` with groups, items, `hero`, `hints`, `back` (`runtime/ui/board.h`). It holds no drawing, sizes, colours or timers. `Board` moves and draws; `page_kit` and `crisp` own the look.
- Need something the Board cannot do? Improve the Board so that every page gets it. A special case in one page is how pages start to differ.
- One truth per value. The page reads the game or Menu and writes back there; no copy that can go stale. If page and game can disagree, they will (rank and money did).
- Say it once: one function names a track, one draws a car portrait. Before writing a helper, search for it.
- Every lambda survives its data: capture ids and values, not pointers into something rebuilt next frame. `Board::chosen(s)` points into `s`; never pass a temporary.
- Anything delayed dies with its page: headings, countdowns, joins, and films.
- Missing things are visible faults, not silent ones. No blind null check to hide a wrong state: find why it is wrong.
- Saved when chosen, not when the menu closes.
- Replacing means deleting: old branch, old setting and old id go in the same change.
- Tests ask what a player would notice ("after Back the same tile is chosen"), move by position, and fail if the page is blank.
- The mark of a good change: small diff, fewer lines than before, and the next page gets easier.

## 6. Great around the race
- From the couch to the start line: choice, one press, a picture of that track that says what is loading, green flag. The race is the one that was chosen: track, mode, car, paint, laps, AI count, difficulty. Check each in the race, not on the page.
- During the race the UI is almost not there. Labels are short, off the centre of the road, and gone when read.
- Pause is instant and really stops a race alone; online it says that the race goes on. It opens on Keep driving. The way out never depends on the race being healthy.
- Difficulty is felt: Rookie lets a beginner lead, Pro is a fight, Legend punishes a mistake. Numbers prove it; then watch one race each and describe what the AI did.
- Results answer in this order: where did I finish, how did it go, what next. "Again" is one press. In an Eve, the next event pulls you on.
- Going back lands where the player came from, with that choice still set.
- Sound follows the same rule: a soft move, a firmer select, a low refusal. Never two at once, never silence on a press.

## 7. Before calling a page great
Play through it once as each person, from Home, and write one honest line per person on what was slow, unclear or ugly:
- a child who has never seen it, mashing A
- a friend handed pad 2 in the middle
- a keyboard player who never touches the mouse
- someone with 200 % text and high contrast
- someone in a hurry who wants the same race again
- someone trying to break it
Fix what they found, then look again. If you hesitate over "is this good enough?", it is not: name the reason and fix that.

What you cannot judge: weight, rhythm, sound and taste in the hand. Report what you measured, attach the pictures, and label the rest "Awaiting Human Visual/Feel Sign-Off". Never write that something "feels great"; write what happens and how fast.
