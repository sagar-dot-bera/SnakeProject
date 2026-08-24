# Code Smell Audit — HEAD (multiplayer)

**Scope:** `snake.cpp` (289 lines) at branch `feature/multi`, commit `60bfea2` ("Add LLM log";
last touch to `snake.cpp` itself was `c20ad41` "fix: snake collision issue"). This is the
two-player build — `Snake snake1`/`snake2`, `Food`, `Game`. `snake.exe` / `snake_game.exe` are
build artifacts and `IT603_final_project.pdf` is documentation; neither is analyzed for smells.
An earlier audit of the single-player predecessor of this file lives at
`lab2_3/audits/main.md` — several findings below are carried-forward variants of findings
there, now re-verified against the current multiplayer code and line numbers.

**Method:** `detect-code-smells` catalog, filtered through `review-accuracy-calibration`
(false-positive heuristics + confidence scoring) before anything was written down. Report
only — no source was edited.

**Confidence legend** (per `review-accuracy-calibration`):

| Level | Meaning |
|---|---|
| C4 — Certain | Directly verifiable in the file, no interpretation required |
| C3 — High | Established anti-pattern, reasoning stated, no missing context needed |
| C2 — Medium | Plausible, but depends on intent/context not visible in this one file |
| C1 — Low | Speculative — investigated and dropped; listed at the bottom for transparency |

Severity below is the *review* severity from the calibration matrix (which caps pure code
smells at LOW/NIT so they don't get treated as blocking bugs), not the intrinsic
Bloaters/Couplers/etc. severity label from the smell catalog itself.

---

## Bloaters

| Smell | Confidence | Severity | file:line | Finding |
|---|---|---|---|---|
| Primitive Obsession | C3 | LOW | `snake.cpp:16`, `snake.cpp:38-39`, `snake.cpp:66`, `snake.cpp:210-211` | Every coordinate (`Snake::body`, `Snake::getHead()`, `Food::pos`, the food-eaten comparisons) is a raw `pair<int,int>`. There is no `Point`/`Coordinate` type, so an `(x,y)` can be compared against any unrelated `pair<int,int>` and nothing stops it; validation such as "clamp to board" has nowhere to live. |
| Primitive Obsession | C3 | LOW | `snake.cpp:128`, `snake.cpp:132`, `snake.cpp:139`, `snake.cpp:148`, `snake.cpp:156`, `snake.cpp:165`, `snake.cpp:168`, `snake.cpp:175`, `snake.cpp:246`, `snake.cpp:250` | Console colors are passed to `setColor()` as bare integers (`1`, `2`, `4`, `6`, `11`, `15`) with meaning only in a trailing comment. A named enum (e.g. `BorderColor=1, P1Color=2, FoodColor=4, ScoreColor=6, P2Color=11, DefaultColor=15`) would make each call self-explanatory and stop two roles from silently colliding on the same value. |
| Data Clumps | C3 | LOW | `snake.cpp:95-99` (fields), usages at `snake.cpp:206-213`, `snake.cpp:236-239` | `snake1`/`score1` and `snake2`/`score2` are two parallel pairs that are always read, updated, and reset together (see `logic()` and `restart()`) but are never grouped into a `Player{snake, score}`-style abstraction. Adding a third player currently means adding a fourth parallel field plus editing every method that enumerates "1 and 2" by hand. |
| Long Method | C3 | LOW | `snake.cpp:121-176` | `Game::draw()` is ~55 lines doing four separable jobs in sequence: clear+redraw the grid (border/food/snake1/snake2), the scoreboard line, and the game-over banner (win/lose/draw text plus the restart prompt). Each has a different reason to change. |
| Long Method | C3 | LOW | `snake.cpp:244-276` | `Game::run()` is ~30 lines mixing three concerns: the one-time welcome banner and keypress-to-start, the per-frame draw/input/logic loop, and a second, nested input loop for the post-game-over restart/exit prompt. |
| Long Method | C2 | LOW | `snake.cpp:203-233` | `Game::logic()` mixes four distinct concerns for two players: moving both snakes, food-eating/scoring for each, growing on eat, and border/self/opponent collision detection (4 separate boolean checks combined into one `hit` flag). Shorter than `draw()`/`run()`, so kept at C2 — plausible but a matter of degree. |

## Change Preventers

| Smell | Confidence | Severity | file:line | Finding |
|---|---|---|---|---|
| Divergent Change | C3 | LOW | `snake.cpp:93-278` (class `Game`); representative methods `draw()` at `121`, `input()` at `179`, `logic()` at `203`, `run()` at `244` | `Game` owns rendering for two snakes, dual keyboard-input schemes (WASD + arrow keys), two-player collision/scoring rules, and static UI text (welcome banner, game-over banner) in one 185-line class. A new color scheme, a new control scheme, a new scoring rule, and new title-screen copy are four unrelated reasons to edit the same class. |

## Dispensables

| Smell | Confidence | Severity | file:line | Finding |
|---|---|---|---|---|
| Dead Code | C4 | LOW | `snake.cpp:72-73` | Two lines of commented-out food-spawn logic (`// int x = rand() % width;` / `// int y = rand() % height;`) left in place after being replaced by the border-avoiding version directly below them. |
| Dead Code | C4 | LOW | `snake.cpp:9` | `Direction::STOP` is declared in the enum but grep confirms no code path in the file ever assigns or checks it (both snakes are always constructed with `RIGHT`/`LEFT`). It is unreachable vocabulary. |
| Duplicate Code | C4 | LOW | `snake.cpp:24` vs. `snake.cpp:27` | In `Snake`'s constructor `switch`, the `RIGHT` case and the `default` case push the identical expression `body.push_back({initX - i, initY})`. The duplication is literal and directly observable — `default` should simply fall through to `case RIGHT:` (or the two should share one line). |
| Duplicate Code | C4 | LOW | `snake.cpp:137-144` vs. `snake.cpp:146-153` | `Game::draw()`'s per-cell body scan is written out twice with the same shape — iterate a snake's body, compare to `(x,y)`, set a color, print a char, set `snakePart=true`, `break` — once for `snake1` (green `O`) and once for `snake2` (cyan `X`). A third snake, or a change to how "is this snake here?" is decided, means editing this shape a third time. |
| Duplicate Code | C4 | LOW | `snake.cpp:222` vs. `snake.cpp:223`; `snake.cpp:225-226` vs. `snake.cpp:228-229` | `Game::logic()` repeats the border-collision formula verbatim for `head1` and `head2` (`222`/`223`), and separately repeats the "does my head land in the other snake's body" scan for `body2 vs head1` and `body1 vs head2` (`225-226`/`228-229`). Both pairs are the same logic with the two snakes' roles swapped. |
| Duplicate Code | C3 | LOW | `snake.cpp:196-197` vs. `snake.cpp:262-266` | Restart/exit ("R"/"X") is implemented twice with different shapes: once inside `input()`'s main-loop `switch` (int key codes, only reachable when *not* already showing the game-over prompt loop) and again inside `run()`'s dedicated post-game-over `while` loop (char comparisons, `if`/`else`). A third entry point for the same two keys would need the mapping a third time. |




## Investigated and not reported (C1/C2 — dropped)

Per the calibration skill, these were considered and are **not** filed as findings; listed
here only for audit transparency, not as claims.

| Candidate | file:line | Why it does not hold |
|---|---|---|
| `rand() % (width - 2)` / `rand() % (height - 2)` with no lower-bound check | `snake.cpp:74-75` | If `Game` were ever constructed with `width<=2` or `height<=2` this is a modulo-by-zero/negative (UB), but the only call site in the file is `Game game(25, 20)` in `main()` (`snake.cpp:285`) — never triggered as the code stands. It is also a correctness/robustness risk, not a Fowler code smell, so it's out of this audit's scope; noting it here rather than filing it. |
| Nested `switch` in `input()` (arrow keys → `snake2`, WASD → `snake1`) | `snake.cpp:182-198` | Looks parallel to the Duplicate Code finding above at first glance, but the two `switch` blocks drive *different* snakes — this isn't the same behavior implemented twice, it's two players' controls that happen to share a shape. Not filed as Duplicate Code. |
| Switch Statement on `Direction` in `Snake`'s constructor | `snake.cpp:22-28` | A single `switch` over 4 fixed cases (plus the `default` dup filed above separately), not duplicated elsewhere at scale. Replacing 4 cases with polymorphism would add more code than it removes for a value this stable. |
| Linear scan in `hitSelf()` | `snake.cpp:53-58` | O(n) over the snake's own body. `n` is bounded by board size (max ~460 cells) and stays small in practice; no evidence of measurable cost on its own (the *cross-class* copying cost is filed separately above, under Feature Envy). |
| `using namespace std;` | `snake.cpp:7` | Common and idiomatic in a single-file program this size; not in the Fowler smell catalog this audit is scoped to. |
| `conio.h` / `windows.h` dependency | `snake.cpp:5-6` | A platform-portability constraint, not a design smell — doesn't fit "Incomplete Library Class" (that's about a library lacking a *needed operation*, not about the library being Windows-only). |
| Mixed tab/space indentation | e.g. `snake.cpp:74-76`, `116-118`, `175-176`, `245-254` | Directly observable but pure formatting, not a Fowler code smell (would be a linter/`.editorconfig` fix, not a refactoring). |
