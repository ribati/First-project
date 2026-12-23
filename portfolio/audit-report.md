# Arena · Portfolio review

Baseline `f514edd` · 7.3 → 8.2 / 10. These are editorial scores for demo quality, based on workflow coverage, clarity, safety and repeatability. They do not measure production readiness.

## Observations before changes

French-only CLI with separate character and battle classes. The annotated PowerShell harness already covered failed allocations and combat balance. Manual cleanup was duplicated for normal and exceptional exits. The console menu fit both transcript widths. No web UI or asynchronous states apply.

## Priorities and changes

- **P0** No blocking defect observed on the tested local path.
- **P1** Replaced manual dungeon cleanup with unique_ptr and added English prompts, argument validation and automated English interaction checks.
- **P2** Move bilingual strings to a resource catalogue and consider a portable test launcher.

## Verification

Compiled with GCC 14.2 and warnings as errors. PowerShell regression checks passed including four sets of 1,000 seeded runs, EOF, duels and simulated allocation failures. Three English checks also passed separately. Playwright rendered recorded stdout at 1440 × 900 and 390 × 844 and captured full HD excerpts.

Local standard library only. No server, CORS or secrets. Allocation counters cover combatants only. No full heap profiler or latency benchmark was run.

## Evidence

1. [Verified · Choose a mode from the English menu](screenshots/01.png)
2. [Verified · Recover from an invalid menu choice](screenshots/02.png)
3. [Verified · Enter the first dungeon room](screenshots/03.png)
4. [Verified · Follow attacks and damage in a two-player duel](screenshots/04.png)
5. [Verified · Check the winner after the final hit](screenshots/05.png)

[Narrow transcript](screenshots/06-mobile.png) · [Architecture](architecture/README.md) · [Captioned sequence](demo/walkthrough.mp4)

## Release decision

Suitable for a private demonstration. These are excerpts of recorded console output. The narrow view illustrates wrapping. No mobile port or online play. No hosted integration, load test or complete accessibility certification is implied. Useful as a supporting example for C++ maintenance and regression testing.
