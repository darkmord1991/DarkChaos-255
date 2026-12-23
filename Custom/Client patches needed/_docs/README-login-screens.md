# Login screens, Dark Chaos logo, loading screens

All files are under `Interface\` and go to `patch-5.MPQ` through plain `dc_mpq_deploy.py` routing. The generators, the
logo as PNG and the original loading screens are in `retroport_tools/dc_branding`.

| In-archive path | What |
|---|---|
| `Interface\GlueXML\DarkChaos\DCLoginScreens.lua` | the backdrops, their animation, the selector |
| `Interface\GlueXML\AccountLogin.lua`, `.xml` | load it, call `DCLoginScreens_Init`, skin the login page's buttons, close the panel on Escape; logo size and position; server alert box lower and shorter, clear of the logo |
| `Interface\Glues\DCLogin\*.blp` | the painted screens (two 2048 halves each, or nine tiles), animated layers, thumbnails, `logo_chaos.blp` (the second logo) |
| `Interface\Glues\Common\Glues-WoW-{WotLKLogo,BCLogo,Logo}.blp` | the logo "World of Warcraft - Dark Chaos 255"; login, character selection and creation all read the first |
| `Interface\Glues\Common\Glue-Panel-Button-*.blp` | black steel buttons for every glue template: character screens, options, dialogs; `-Blue` is the same art |
| `Interface\Glues\DCLogin\button_*.blp` | `steel` and `fel` fill the whole button (login page), `main` is the fel button with the margins of the Glue-Panel sheets |
| `Interface\Glues\LoadingBar\Loading-BarFill.blp` | the loading bar in fel green (`loadbar.py`). The client stretches it from the left end to the current progress, so its right edge is always the front; the frame is stock |
| `Interface\Glues\LoadingScreens\*.blp` | 135 loading screens with this logo in place of the World of Warcraft one |

## The selector

"Login Screen" at the top right opens a panel with ten choices. The standard, as long as the player has not picked
anything, is the first one (Seven Realms) with the first logo ("World of Warcraft"); see `DEFAULT_ID` and
`savedLogo` in `DCLoginScreens.lua`.

| Id | Screen | What it shows |
|---|---|---|
| 8 | Seven Realms (default) | all level areas side by side, all names and levels always visible; a soft light moves from one to the next |
| 9 | The Road to 255 | one long painting of the same areas that the view travels along, starting at a random place |
| 1-3 | The Rift, Ashen Citadel, The Black Sun | painted, animated |
| 4-7 | Legion, Wrath, Burning Crusade, Classic | the game's own login models |
| 99 | Random | another screen at every start |

The button "Logo: ..." below it switches between two logos: "World of Warcraft" (large, with a "Dark Chaos 255" plate)
and "Dark Chaos" (large, with a small "World of Warcraft" above and "255" below). It also changes the logo of the
character selection and creation. Loading screens have the first logo painted in, whatever the button says.

## The buttons

Black steel with gold text and a green edge under the mouse. Fel green is only for the one button that leads on: Login,
Enter World, Accept. The art is drawn by `buttons.py` in `retroport_tools/dc_branding`.

## Music and new screens

Each screen sets its own music (`CurrentGlueMusic`), which then also plays at the character selection.

A new screen is an entry in `SCREENS` with a new `id` (ids are what is saved, so never reuse one) and a 256x128
`thumb_*.blp`. `fitWidth = true` keeps the whole width visible on narrow windows (otherwise the sides are cropped);
`BuildArt` is for screens that draw themselves. Names and level ranges are in the table `AREAS`: change them there when
a level band changes. The paintings carry no text. The Broken Isles (230-255) are shown on the owner's wish before
that area is live.

## Traps

1. **The choice is saved in the CVar `readContest`** (100 + screen id, 199 for random; + 1000 for the second logo). Login screen
   Lua has no saved variables and `SetCVar` refuses unregistered names. This CVar is registered and archived in both
   clients and unused as long as nothing sets `SHOW_CONTEST_AGREEMENT`.
2. **Never call `ClearModel` on a `ModelFFX` frame.** `CSimpleModelFFX::SetModel` uses the model without a null check
   and the client crashes. Each stock model therefore has a frame of its own that is shown or hidden.
3. **`random()` is not seeded at the login screen**: it returns the same numbers after every start. The random pick
   adds `time()`.
4. The engine stretches a loading screen to 4:3 (`<name>Wide.blp` to 16:10), so a logo painted on one has to be
   squeezed: width fraction = height fraction x 2 / aspect.
5. **A new button on the login screen has to be added to `DC_LOGIN_BUTTONS` in `AccountLogin.lua`.** That list gives
   the buttons the art without margins and centres their text; without it a button of the same size is drawn smaller and
   its text sits too high.
6. `CharacterSelect_DeathKnightSwap` and `CharacterCreate_DeathKnightSwap` put the template's art back on a button when a
   Death Knight is picked. A button with other art (Enter World, Accept) needs its `OnUpdate` removed.
