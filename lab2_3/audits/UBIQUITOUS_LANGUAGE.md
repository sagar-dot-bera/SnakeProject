# Ubiquitous Language

Scope: conversation so far (no domain discussion occurred beyond the invocation itself) +
`snake.cpp` only, per `/ubiquitous-language SnakeProject/snake.cpp`.

## Snake anatomy

| Term         | Definition                                                                 | Aliases to avoid | In code                                          |
| ------------ | --------------------------------------------------------------------------- | ----------------- | ------------------------------------------------- |
| **Segment**  | One unit of the snake's occupied space, stored as an (x, y) grid coordinate | Part, cell, block  | `pair<int,int>` element of `body` — `snake.cpp:16` |
| **Body**     | The ordered sequence of Segments making up the whole snake                  | —                  | `body` — `snake.cpp:16`, `getBody()` — `snake.cpp:32` |
| **Head**     | The foremost Segment of the Body; the one that advances on each Move        | Front              | `getHead()` — `snake.cpp:31`, `body.front()` — `snake.cpp:34` |
| **Direction**| The compass heading the snake currently travels: `LEFT`, `RIGHT`, `UP`, `DOWN` (plus unused `STOP`) | Heading | `enum Direction` — `snake.cpp:9`, `dir` — `snake.cpp:17` |
| **Move**     | Advancing the Head one cell along the current Direction, dropping the tail Segment unless growing | Step | `move()` — `snake.cpp:33` |
| **Grow**     | A Move that keeps the tail Segment instead of dropping it, lengthening the Body by one | — | `grow` param — `snake.cpp:33,43` |
| **Self-collision** | The Head occupying the same cell as any other Segment of its own Body | Hit self | `hitSelf()` — `snake.cpp:46` |

## World / Board

| Term             | Definition                                                                 | Aliases to avoid | In code                                    |
| ---------------- | --------------------------------------------------------------------------- | ----------------- | -------------------------------------------- |
| **Border**       | The impassable outer ring of the grid, one cell thick, drawn with `#`       | Wall, boundary     | comment "Blue border" — `snake.cpp:112`, boundary test — `snake.cpp:188` |
| **Food**         | A single item placed on an empty, non-Border, non-Snake cell; eating it scores a point and triggers Grow | Fruit, apple | `class Food` — `snake.cpp:57` |
| **Forbidden cells** | The set of cells Food must not spawn on — currently the Snake's own Body | — | `forbidden` param — `snake.cpp:63,71` |

## Game state

| Term          | Definition                                                                 | Aliases to avoid | In code                              |
| ------------- | --------------------------------------------------------------------------- | ----------------- | --------------------------------------- |
| **Score**     | Count of Food eaten in the current run; resets to 0 on Restart              | Points             | `score` — `snake.cpp:91,181`           |
| **High score**| The largest Score achieved since the program started; persists across a Restart | Best score     | `highScore` — `snake.cpp:91,182`       |
| **Game over** | The state entered when the Snake collides with the Border or itself; freezes Move and scoring until Restart. | Death, end state | `gameOver` — `snake.cpp:92,175,188-190` |
| **Restart**   | Resetting the Snake, Score, and Food to a fresh starting state without leaving Game Over's outer loop | New game, reset | `restart()` — `snake.cpp:193` |

## Relationships

- A **Game** has exactly one **Snake**, one **Food** item, a **Score**, and a **High score**.
- A **Snake** is composed of an ordered list of **Segments**, one of which is the **Head**.
- Eating **Food** increments **Score**, may raise **High score**, and causes the next **Move** to **Grow** the **Snake**.
- **Food** never spawns on a **Forbidden cell** (a **Segment** of the **Snake**).
- Colliding with the **Border** or a **Self-collision** ends the round by setting **Game over**.
- **Restart** clears **Game over** and returns the **Snake**, **Score**, and **Food** to initial state, but **High score** survives.

## Example dialogue

> **Dev:** "When the **Head** reaches the **Food**'s cell, does the **Snake** grow immediately?"
> **Domain expert:** "Yes — that **Move** is called with `grow=true`, so the tail **Segment** isn't dropped. The **Score** goes up in the same tick, and **High score** updates if it's a new best."
> **Dev:** "And where can new **Food** land after that?"
> **Domain expert:** "Anywhere except a **Forbidden cell** — right now that only means the **Snake**'s own **Body**. It doesn't yet avoid respawning right against the **Border**."
> **Dev:** "What actually triggers **Game over** — is hitting the **Border** the same code path as a **Self-collision**?"
> **Domain expert:** "Same flag, two different checks: a boundary test on the **Head**'s coordinates, plus `hitSelf()`. Either one sets `gameOver`, and only **Restart** clears it."

## Flagged ambiguities

- `STOP` is declared as a **Direction** value but the **Snake** is always constructed with `dir = RIGHT` and no code path ever sets `STOP` — it is currently dead vocabulary (`snake.cpp:9,20`).
- "Border" only exists as a comment (`snake.cpp:112`) and an inline boundary check (`snake.cpp:188`); there is no named constant or method for it. Treated as canonical here because it is the term a player/domain description would use, but the code represents it implicitly.

## Code drift

| Canonical term | Called in code | Location | Note |
| --------------- | --------------- | -------- | ---- |
| **Border**      | *(no identifier — inline `#` cells + boundary condition)* | `snake.cpp:111-114`, `snake.cpp:188` | Concept is drawn and tested but never named in code |
| **Self-collision** | `hitSelf` | `snake.cpp:46` | Minor naming drift only ("hit self" vs "self-collision"); kept as an alias, not flagged as wrong |
