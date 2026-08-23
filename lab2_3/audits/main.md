# Code Smell Audit — main (as received)

**Scope:** entire repository at the current commit. The only source file is `snake.cpp`
(247 lines); `snake.exe` / `snake_game.exe` are build artifacts and `IT603_final_project.pdf`
is documentation — neither is analyzed for smells.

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
| Primitive Obsession | C3 | LOW | `snake.cpp:16`, `snake.cpp:31`, `snake.cpp:59`, `snake.cpp:76` | Every coordinate in the game (`Snake::body`, `Snake::getHead()`, `Food::pos`) is a raw `pair<int,int>`. There is no `Point`/`Coordinate` type, so nothing stops an `(x,y)` from being compared to an unrelated `pair<int,int>`, and any future validation (e.g. "clamp to board") has nowhere to live. |
| Primitive Obsession | C3 | LOW | `snake.cpp:112`, `snake.cpp:116`, `snake.cpp:123`, `snake.cpp:130`, `snake.cpp:139`, `snake.cpp:142`, `snake.cpp:146`, `snake.cpp:202`, `snake.cpp:206` | Console colors are passed to `setColor()` as bare integers (`1`, `2`, `4`, `6`, `11`, `15`) with the meaning only in a trailing comment. A named enum (`BorderColor = 1`, `SnakeColor = 2`, ...) would make `setColor(4)` self-explanatory and stop two colors from silently colliding. |
| Data Clumps | C2 | NIT | `snake.cpp:57-62`, `snake.cpp:90`, `snake.cpp:95` | `width`/`height` are stored once in `Game` (`snake.cpp:90`) and then re-stored as a second, independent copy of the same two ints in `Food` (`snake.cpp:60`), re-passed through the constructor at `snake.cpp:95`. The two copies are not kept in sync by any mechanism other than both being constructed from the same literals — if `Game`'s width/height ever became mutable, `Food` would silently go stale. |
| Long Method | C3 | LOW | `snake.cpp:105-147` | `Game::draw()` is 43 lines doing three unrelated jobs in sequence: clear+redraw the grid (border/food/snake), render the scoreboard, and render the game-over banner. Each has a different reason to change. |
| Long Method | C3 | LOW | `snake.cpp:200-234` | `Game::run()` is 35 lines mixing three concerns: printing the one-time welcome banner, the per-frame draw/input/logic loop, and a second, nested input loop for the post-game-over restart/exit prompt. |



## Dispensables

| Smell | Confidence | Severity | file:line | Finding |
|---|---|---|---|---|
| Dead Code | C4 | LOW | `snake.cpp:65-66` | Two lines of commented-out food-spawn logic (`// int x = rand() % width;` / `// int y = rand() % height;`) left in place after being replaced by the border-avoiding version directly below them. |
| Dead Code | C4 | LOW | `snake.cpp:9`, `snake.cpp:20` | `Direction::STOP` is declared in the enum (`snake.cpp:9`) but `Snake`'s constructor always sets `dir = RIGHT` (`snake.cpp:20`) and no code path in the file ever assigns `STOP`. It is unreachable vocabulary. |
| Duplicate Code | C3 | LOW | `snake.cpp:156-159` vs. `snake.cpp:163-166` | `Game::input()` maps two different key encodings (arrow-key scan codes vs. WASD chars) to the same four `snake.setDirection(...)` calls in two separate `switch` blocks. A new direction, or a change to how directions are dispatched, has to be made twice. |
| Duplicate Code | C3 | LOW | `snake.cpp:167-168` vs. `snake.cpp:223-229` | The "R restarts, X exits" behavior is implemented twice with different shapes: once inside `input()`'s main-loop `switch` (int key codes), and again inside `run()`'s dedicated post-game-over `while` loop (char comparisons, `if`/`else`). A third input path (e.g. a menu) would need the same mapping a third time. |



## Investigated and not reported (C1 — dropped)

Per the calibration skill, these were considered and are **not** filed as findings; listed
here only for audit transparency, not as claims.

| Candidate | file:line | Why it does not hold |
|---|---|---|
| Switch Statement on `Direction` | `snake.cpp:35-41` | A single `switch` over 4 fixed cases, not duplicated elsewhere at scale (the *other* direction handling in `input()` is flagged separately, above, as Duplicate Code — a different smell). Replacing 4 cases with polymorphism would add more code than it removes. |
| Linear scan in `hitSelf()` | `snake.cpp:46-51` | O(n) over the snake's own body. `n` is bounded by board size (max ~500) and in practice stays small; no evidence of measurable cost. |
| `using namespace std;` | `snake.cpp:7` | Common and idiomatic in a single-file program this size; not in the Fowler smell catalog this audit is scoped to. |
| `conio.h` / `windows.h` dependency | `snake.cpp:5-6` | A platform-portability constraint, not a design smell — doesn't fit "Incomplete Library Class" (that's about a library lacking a *needed operation*, not about the library being Windows-only). |
