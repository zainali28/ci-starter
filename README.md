# CI Starter (learn CI/CD without the firmware pain)

A deliberately tiny C project (a CRC-8 checksum + a test) whose only job is
to teach you how GitHub CI/CD works. Once the green checkmark makes sense
here, the same ideas transfer straight to your real firmware.

## What's in here

| File | What it is |
|------|-----------|
| `src/checksum.c`, `.h` | A real C function, like firmware code |
| `tests/test_checksum.c` | A test that passes/fails via exit code |
| `Makefile` | Builds from the command line (no IDE!) |
| `.github/workflows/ci.yml` | The CI pipeline itself |

## Try it locally first (optional)

If you have `gcc` and `make`:

    make        # builds
    make test   # builds + runs tests

## Get it onto GitHub (the actual goal)

You'll need `git` installed and a GitHub account.

1. **Create an empty repo on GitHub.**
   Go to github.com -> New repository -> name it `ci-starter` ->
   DON'T add a readme/gitignore (we already have them) -> Create.
   GitHub then shows you a URL like `https://github.com/YOU/ci-starter.git`.

2. **In a terminal, inside this folder, run:**

       git init
       git add .
       git commit -m "Initial CI starter"
       git branch -M main
       git remote add origin https://github.com/YOU/ci-starter.git
       git push -u origin main

   (Replace the URL with yours.)

3. **Watch it run.**
   On GitHub, click the **Actions** tab. You'll see your pipeline running.
   Wait ~30 seconds -> green checkmark. That's CI working.

4. **Break it on purpose (great way to learn).**
   Change a test in `test_checksum.c` so it's wrong, commit, and push:

       git add . && git commit -m "break a test" && git push

   Watch Actions turn RED. That red X is CI catching a bug for you.
   Fix it, push again, watch it go green. Now you understand CI.

## What changes for real firmware later

Only ONE thing really changes: the build command. Instead of `make`,
it becomes `west build ...` (nRF/Zephyr) or `idf.py build` (ESP32),
run inside a container that has the toolchain. The rest of the pipeline
- trigger, checkout, run, upload artifact - stays basically identical.
