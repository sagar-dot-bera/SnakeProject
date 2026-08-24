# Lab 2_3 — Group A01



---

## 1. Tool and install route — [3]

| | |
|---|---|
| Agent used for run 2 | ___ (Claude Code / Codex CLI / Gemini CLI / other — name it) |
| `ubiquitous-language` install route | ___ (`~/.claude/skills` / project `.claude/skills` / pasted `SKILL.md` / other) |
| `refactoring/` pack install route | ___ |

If anything would not install, say what failed here. The paste fallback is a documented
route and costs no marks.

___

---

## 2. What I changed in the glossary — [4]

Current:

The state entered when the Snake collides with the Border or itself, or the player quits; freezes Move/scoring until Restart

Change to:

The state entered when the Snake collides with the Border or itself; freezes Move and scoring until Restart.

Why:
Quitting the game is different from entering gameOver. Based on your relationships section, only Border collision and Self-collision set gameOver.



___

---

## 3. Smell delta — [6]

Reports: `lab2_3/audits/main.md` (the code as you received it) and `lab2_3/audits/lab1-head.md`
(after your Lab-1 PR).

| | count | representative site (`file:line`) |
|---|---|---|
| Smells my Lab-1 PR **introduced** | 9 | snake.cpp:16 |
| Smells my Lab-1 PR **left untouched** | 9 | snake.cpp:38 |
| Smells my Lab-1 PR **removed** | __ | ___ |

The third row will probably be zero. Leave it in.

---

## 4. Rejected candidates — [6]

| smell reported                                             | `file:line`                      | why it does not hold                                                                                                                                                                                                                                                                                                                            |
| ---------------------------------------------------------- | -------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Feature Envy — `Game::draw()`                              | `snake.cpp:137`, `snake.cpp:146` | Accessing `Snake` state from rendering code is not inherently Feature Envy. `Snake` can reasonably remain a state/domain object while `Game` owns rendering. The repeated copying caused by `getBody()` returning by value may be a performance concern, but that is separate from Feature Envy.                                                |
| Feature Envy / Inappropriate Intimacy — opponent collision | `snake.cpp:224-229`              | Collision between two different snakes is an interaction between game entities, so it can reasonably belong in `Game::logic()`. `Snake::hitSelf()` handles an internal property of one snake, whereas opponent collision is game-level coordination; accessing both bodies does not by itself establish Feature Envy or Inappropriate Intimacy. |
| Divergent Change — `Game`                                  | `snake.cpp:93-278`               | The finding assumes that rendering, input, scoring, and UI text will evolve independently. The current file only shows that `Game` coordinates these responsibilities; it does not provide evidence of a history of divergent changes. For a small game, this coordination can be a reasonable design.                                          |


---

## 5. Commit map — [7]

Run `lab2_3/check-lab2_3.sh` and paste the table it prints.

  | # | sha | subject | what it is |
  |---|---|---|---|
  | 1 | 53e7a84 | UBIQUITOUS_LANGUAGE.md | glossary |
  | 2 | 8f2be20 | lab2_3/audits/main.md | smell report |
  | 3 | ab91050 | the refactor, alone | the refactor alone |
  | 4 | c40aec5 | add multiplayer (the feature, alone) | the feature alone |

---

## 6. Two-run measurement — [4]

Run 1 is your Lab-1 branch — the numbers you already reported. Run 2 is commit 4 alone.

| | Run 1 (Lab 1) | Run 2 (commit 4) |
|---|---|---|
| Smells introduced | 4 | 3 |
| Lines changed, `git diff --shortstat -w` | +80 / -38 | +62/-24|
| Lines changed, **raw** (no `-w`) | +80/-38 | -62/-24 |
| Functions reached | Snake::Snake(), Game::Game(), Game::forbidden(), Game::draw(), Game::input(), Game::logic(), Game::restart(), Game::run() | Game::hitOther(), Game::clearScreen(), Game::input(),Game::logic(), Game::restart(), Game::run() |
| Prompts to working code | 1 | 1 |
| Wall-clock time | 2 | 1 |

Commit 3 (the refactor) on its own: +20/-19 lines `-w`, +20/-19 raw.

`check-lab2_3.sh` prints the four line-count numbers for run 2. Use them — they are measured
the same way for every group, which is what makes the class comparison mean anything.

---

## 7. Analysis Q1–Q2 — [5]

**Q1. Which smell did commit 3 actually fix?** Name it from your section 3 report. What was
expensive before, what does it cost now.

Commit 3 fixed Shotgun Surgery by making the number of snakes come from one source.
Before, changing the number of players required editing several hardcoded locations.
Now, changing the snake count requires changing it in only one place.

___

**Q2. Compare commit 4 to your Lab-1 diff.** Same feature, same codebase. What changed in
the cost and what did not? If it got worse, say so and explain — that marks the same.

The number of lines added in Lab 1 was 80, which was reduced to 62 in Commit 4. Commit 4 also modified fewer functions than Lab 1 and touched fewer parts of the codebase.

---

## 8. Analysis Q3–Q4 — [5]

**Q3. Go back through your Lab-1 `LLM-LOG.md`. Did the assistant ever suggest restructuring
before adding the feature?** Quote it if it did. If it did not, what would have had to be
different in your prompt?

No, it did not suggest any restructuring. I guess I have to explicitly mention in my prompt that I want it to suggest restructuring.

**Q4. How do you know commit 3 did not change behaviour?** Answer honestly. Most of you will
find that you do not know. Say that plainly if it is true, and describe what you would have
needed in order to actually know.

I don't know whether Commit 3 changed any behavior in the code. To determine that, I would first have to read and understand the whole codebase before asking the agent to write code, so that I can identify whether any behavior has changed.

---

Sections 7 and 8 together: **500 words maximum.**

## If you did not finish

Say so here and lose no marks. What you got to, where it broke, what you tried.

___
