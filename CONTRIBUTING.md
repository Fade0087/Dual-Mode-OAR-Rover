# Contributing to Dual-Mode OAR Rover

Thank you for helping improve the project. Contributions may include documentation, firmware, dashboard work, hardware diagrams, test results, or bug reports.

## Before making a change

1. Read the main [README](README.md) and the relevant document.
2. Check the current firmware before changing pin maps, timings, sensor thresholds, or motor-driver details.
3. Do not copy legacy L298N wiring into the current TB6612FNG documentation.
4. Mark unknown hardware or test values as **TBD / unverified** instead of guessing.
5. Do not claim a feature is tested unless a test has been performed and recorded.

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
git switch -c docs/update-wiring-reference

# Make and review your changes

git status
git diff --check
git diff

git add <changed-files>
git commit -m "docs: update wiring reference for TB6612FNG"
git push -u origin docs/update-wiring-reference
```

If you do not have write access to the original repository, make a fork and push your branch to your fork instead. Then open a pull request from your fork branch to the original repository's `main` branch.

## Pull request checklist

- [ ] The change has one clear purpose.
- [ ] The README links point to files that exist.
- [ ] Pin numbers and component names match the current firmware or are marked as unverified.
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
