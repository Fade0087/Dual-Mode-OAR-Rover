# Contributing to Dual-Mode OAR Rover

Thank you for helping improve the project. Contributions may include documentation, firmware, dashboard work, hardware diagrams, test results, or bug reports.

## Before making a change

1. Read the main [README](README.md) and the relevant document.
2. Check the current firmware before changing pin maps, timings, sensor thresholds, or motor-driver details.
3. Do not copy legacy L298N wiring into the current TB6612FNG documentation.
4. Mark unknown values as **OWNER REVIEW REQUIRED** with a unique ID (for example, `OR-01`) instead of guessing.
5. If there are several open questions, list all of them in `OWNER_REVIEW_NOTES.txt`; include the affected file/section (and line range for the current branch revision), the exact question, why it matters, and what evidence resolves it.
6. Do not claim a feature is tested unless a test has been performed and recorded.

## Recommended branch names

Use a short prefix that explains the type of work:

- `docs/beginner-friendly-build-guide`
- `docs/update-wiring-reference`
- `fix/dashboard-serial-parser`
- `feat/manual-rc-mode`

## Typical workflow

```bash
git switch main
git pull --ff-only origin main
git switch -c docs/beginner-friendly-build-guide

# Make and review your changes

git status
git diff --check
git diff

git add README.md docs/ CONTRIBUTING.md REVIEW_BEFORE_MERGE.md OWNER_REVIEW_NOTES.txt .github/

git commit -m "docs: make rover guide beginner-friendly" \
  -m "Owner review required before calling the guide build-ready:" \
  -m "docs/wiring.md:9,25,40-53,67-92 — power path, motor grouping, HC-05 voltage, and D1 button questions." \
  -m "docs/bom.md:10-16,41-54 — exact hardware variants, quantities, and historical cost need confirmation." \
  -m "docs/START_HERE.md:5,75,91 — power, Bluetooth-versus-USB telemetry, and D1 behaviour need confirmation." \
  -m "docs/architecture.md:64,138,144-146 — physical motor direction, serial transport, and stop/brake behaviour need confirmation." \
  -m "docs/TESTING.md:21,31-32 — physical test evidence has not yet been recorded." \
  -m "See OWNER_REVIEW_NOTES.txt for OR-01 to OR-09, the exact questions, and the evidence needed to close each item."
git push -u origin docs/beginner-friendly-build-guide
```

If you do not have write access to the original repository, make a fork and push your branch to your fork instead. Then open a pull request from your fork branch to the original repository's `main` branch.

## Pull request checklist

- [ ] The change has one clear purpose.
- [ ] The README links point to files that exist.
- [ ] Pin numbers and component names match the current firmware or are marked for verification.
- [ ] Power wiring is supported by a verified diagram.
- [ ] Old L298N references have not been accidentally reintroduced into current-build instructions.
- [ ] Features are labelled as implemented, planned, or unverified correctly.
- [ ] Images are clear, labelled, and show the current hardware revision.
- [ ] No passwords, Bluetooth pairing secrets, personal data, or private access tokens are included.

## Documentation style

- Explain an unfamiliar term the first time it appears.
- Use short sentences and descriptive headings.
- Put beginner instructions before mathematical detail.
- Keep advanced equations and firmware parameters in the technical architecture page.
- Use tables for pin maps and component roles.
- Add a date, firmware revision, and test setup to measured results.
