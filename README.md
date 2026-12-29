# Computing in Spaceflight: Space Grade Linux Development Environment

This repository puts [Space Grade Linux](https://spacelinux.org/) (SGL) in a Docker
container with the course C environment: gcc with the course compiler flags,
AddressSanitizer, UndefinedBehaviorSanitizer, valgrind, `gcc -fanalyzer`, and
Cobra with the Power of Ten rules.

## Students: Setting up the Development Environment

These steps assume Docker Desktop is installed and open. On Windows, run them inside
`wsl`. On a Mac, run them in the Terminal.

**1.** Download the environment and go into the new folder:

    git clone https://github.com/mmorri22/csf-sgl-docker.git csf
    cd csf

**2.** Download Space Grade Linux:

    ./csf-build-docker

**3.** Check that every tool works:

    ./csf-run-docker --check

The last line must be `12 passed, 0 failed`. If it is not, send the full output to
your instructor.

**4.** Enter the container:

    ./csf-run-docker

You will see this prompt, which means you are inside Space Grade Linux:

    csf-user@sgl:~$

**5.** Copy the example program, then build and check it:

    cp -r /opt/csf/example .
    cd example
    make test
    make analyze
    make sanitize
    make valgrind
    make p10
    make clean

**6.** Type `exit` to leave. Run `./csf-run-docker` any time you want to come back.

Your files are in the `home` folder on your own computer, so you can open them in any
editor. If the container ever misbehaves, `./csf-run-docker --clean` makes a new one
and keeps your files.

> **There is no `apt` here.** Ubuntu installs programs from the internet. A flight
> system does not: everything on it is chosen, built and tested before launch. If you
> need a program that is missing, ask your instructor to add it to the image.

> **Whose kernel is this?** A container shares the kernel of the computer it runs on.
> `cat /etc/os-release` says Space Grade Linux, but `uname -r` shows Docker's kernel.

## The Compiler Flags

| Make target | Flags or command |
|:---|:---|
| `test` | `gcc -std=c2x -O2 -g -Wall -Wextra -Wconversion -Wshadow -Werror` ... `-lm` |
| `release` | the same, plus `-DNDEBUG` |
| `analyze` | the same, plus `-fanalyzer -c` |
| `sanitize` | the same, plus `-fsanitize=address,undefined` |
| `valgrind` | the same with `-O0`, then `valgrind -q --leak-check=full --error-exitcode=9` |
| `p10` | `p10check *.c` |

The `source .../public/cobra/cobra_env.sh` and `sanitizer_env.sh` lines used on
student13 also work here, so Makefiles from the C programming course run unchanged.

## Instructor: Building the Image

SGL publishes source code, not a ready-made image, so the instructor builds it once and
students download the result. The complete steps, from a new laptop to a published
image, are in [instructor/BUILDING.md](instructor/BUILDING.md). In short:

    cd instructor
    ./csf-build-image rootfs amd64      # several hours
    ./csf-build-image docker amd64      # minutes
    ../csf-run-docker --check           # must say 12 passed, 0 failed
    ./csf-build-image rootfs arm64      # several hours, for Apple-processor Macs
    ./csf-build-image docker arm64      # minutes
    ./csf-build-image push              # after docker login ghcr.io

The build needs an Intel or AMD computer running Linux or WSL, Docker, at least 12 GB of
memory for Linux, and 150 GB free on a local disk.

### What to edit

| To change | Edit | Then rerun |
|:---|:---|:---|
| Semester version, registry name | `csf-config.sh` | `docker`, `push` |
| Flags, `csf-check`, the example | `docker/course/` | `docker`, `push` |
| `cobra_env.sh` (with `p10check`), `sanitizer_env.sh` | `docker/compat/` | `docker`, `push` |
| Installed programs | `instructor/meta-csf/recipes-csf/images/csf-image.bb` | `rootfs`, `docker`, `push` |
| Space Grade Linux version | `commit:` lines in `instructor/kas/` | `rootfs`, `docker`, `push` |

### Known limits

- **Address randomization is off inside the container.** The GCC 13 AddressSanitizer
  in this SGL release crashes about half the time on newer kernels, including WSL's,
  unless it is off. `csf-run-docker` turns it off for every terminal in the container,
  including VS Code terminals, through a few lines it adds to `home/.bashrc`. It does not
  affect the computer the container runs on. Two exceptions: the container must have
  been started by `csf-run-docker`, and programs started by VS Code's Run or Debug
  buttons, rather than in a terminal, keep randomization on. Run programs in the
  terminal with `make`.
- **OpenBLAS is not included.** Neither SGL nor the layers it uses have a recipe for it,
  so code that links `-l:libopenblas.so.0` does not build here yet.
- **No RISC-V image.** In this SGL release, gcc's sanitizers and valgrind do not support
  RISC-V. SGL itself does.
- **Cobra, Rule 8.** Cobra's check for `#define` outside a header stops with
  `expr: syntax error`, so that part of Rule 8 is not reported.

## Acknowledgements

The Docker workflow follows the CSE 20133 environment, a modified version of the setup
used by [Harvard's CS61](https://cs61.seas.harvard.edu/site/2021/) and reused with permission.
