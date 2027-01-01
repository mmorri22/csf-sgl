# University of Notre Dame Computing in Spaceflight: Space Grade Linux Environment

<p align="center">
  <img src="images/nd_csf.png?raw=true" alt="Notre Dame Computing in Spaceflight" height="200" />
  <img src="images/Linux.png?raw=true" alt="Space Grade Linux" height="200" />
</p>

Author: [Matthew Morrison](https://engineering.nd.edu/faculty/matthew-morrison/), Associate Teaching Professor, [Computer Science and Engineering](https://cse.nd.edu),  University of Notre Dame - [LinkedIn](https://www.linkedin.com/in/gregariousmatt/)

This repository puts [Space Grade Linux](https://spacelinux.org/) (SGL) in a Docker container on your own computer, with the course C environment already installed:

- gcc with the course compiler flags
- AddressSanitizer, UndefinedBehaviorSanitizer and LeakSanitizer
- valgrind and `gcc -fanalyzer`
- Cobra with the Power of Ten rules, through `p10check`
- OpenBLAS (`cblas.h`, linked with `-l:libopenblas.so.0`)
- gdb, vim, nano and git

You edit your code in VS Code, which connects to the container. Everything you compile
and run happens inside Space Grade Linux.

| Your computer | Follow |
|:---|:---|
| Windows 10 or 11 | Steps 1W, 2, 3, 4 |
| Mac with an Apple processor (M1 or later) | Steps 1M, 2, 3, 4 |
| Mac with an Intel processor | Steps 1M, 2, 3, 4 |
| Linux | Steps 1L, 2, 3, 4 |

---

## Step 1W: Install WSL and Docker Desktop (Windows)

On Windows, every command in this guide runs inside **WSL**, a Linux system built into
Windows. You need Windows 10 version 22H2, or Windows 11 version 23H2 or newer, 64-bit.

### 1W.1 Install WSL with Ubuntu. 

Open **PowerShell** as administrator (right-click it, then **Run as administrator**) and run:

    wsl --install

Restart Windows when it asks. Ubuntu then opens and asks you to make a Linux user name
and password. These are separate from your Windows login. Remember the password: `sudo`
asks for it.

If WSL was already installed, update it instead:

    wsl --update

### 1W.2 Install Docker Desktop. 

Download **Docker Desktop for Windows** from https://www.docker.com/products/docker-desktop/ and run the installer. On the
Configuration page, select **Use WSL 2 instead of Hyper-V**. Docker Desktop is free for
education and personal use.

### 1W.3 Connect Docker to Ubuntu.

Open Docker Desktop. Go to **Settings**, then **Resources**, then **WSL integration**, turn on **Ubuntu**, and click **Apply**.

### 1W.4 Open WSL.

Open **Command Prompt** and type:

    wsl

From here on, type every command at this Linux prompt, not in Command Prompt. Go to your
Linux home folder first:

    cd ~

Continue with Step 2.

## Step 1M: Install Docker Desktop (Mac)

### 1M.1 Install Docker Desktop.

Download **Docker Desktop for Mac** from
https://www.docker.com/products/docker-desktop/. Choose the download for your chip:
**Apple silicon** for M1 or later, **Intel** for older Macs. To check, open the Apple
menu, then **About This Mac**, and look at **Chip** or **Processor**.

Open the downloaded file, drag Docker into **Applications**, then open Docker from
Applications and accept the agreement. Docker Desktop is free for education and personal
use.

**Apple processor (M1 or later):** every student in the course uses the same Intel/AMD
version of Space Grade Linux, so that everyone has the same system, down to the
floating-point hardware. Your Mac runs it by emulating an Intel processor, using Apple's
Rosetta. Leave Docker Desktop's **Use Rosetta for x86_64/amd64 emulation on Apple
Silicon** setting on (in **Settings**, then **General**); it is on when Docker is
installed.

Docker Desktop marks the course image and container with a yellow warning sign and
**AMD64**, and says *Image may have poor performance, or fail, if run via emulation*. That
is Docker's general warning for every Intel image on an Apple processor, and you can
ignore it: `./csf-run-docker --check` (Step 2.3) proves the course tools work.

### 1M.2 Open Terminal.

Open **Terminal** (in Applications, then Utilities). Type every command in this guide
there.

### 1M.3 Install Apple's Command Line Tools.

These provide `git` and other tools that Step 2 needs. Check whether they are installed:

    xcode-select -p

If it prints a folder, such as `/Library/Developer/CommandLineTools`, they are installed.
If it prints an error instead, install them:

    xcode-select --install

Click **Install** in the window that opens and wait for it to finish. This can take
several minutes. You do not need the full Xcode app.

### 1M.4 Check git.

    git --version

It should print a version, such as `git version 2.39.5 (Apple Git-154)`.

Continue with Step 2.

## Step 1L: Install Docker (Linux)

Install Docker Engine for your distribution from https://docs.docker.com/engine/install/,
then let your account use it without `sudo`:

    sudo usermod -aG docker $USER

Log out and back in. Continue with Step 2.

---

## Step 2: Install the course environment

Docker Desktop must be open and running for these steps. Its whale icon appears beside
the clock (Windows) or in the menu bar (Mac).

### 2.1 Download this repository:

    git clone https://github.com/mmorri22/csf-sgl.git
    cd csf-sgl

### 2.2 Download Space Grade Linux.

    ./csf-build-docker

This downloads about 190 MB. It is the same Intel/AMD version of Space Grade Linux on
every computer, including Macs with an Apple processor.

It ends with `Done. Next, run ./csf-run-docker --check`

### 2.3 Check that every tool works.

    ./csf-run-docker --check

The last line must be:

    16 passed, 0 failed

If it is not, send the full output to your instructor.

## Step 3: Set up VS Code

### 3.1 Install VS Code

Go to https://code.visualstudio.com/ and follow the directions for your Operating System.

### 3.2 Install the Dev Containers extension.

In VS Code, click the **Extensions** icon on the left (four squares), search for **Dev Containers** (by Microsoft), and click
**Install**.

### 3.3 Start the container.

Step 2.3 created your course container, **csf-sgl-container**. From now on you start it
from Docker Desktop: open **Containers**, find **csf-sgl-container**, and click its
**Start** button (the triangle). When it is running, the button changes to a square
**Stop** button. After Step 2.3 it may already be running.

### 3.4 Connect VS Code to the container.

In VS Code, press **F1** and run **Dev Containers: Attach to Running Container...**, then choose **/csf-sgl-container**.
A new VS Code window opens. The lower-left corner shows that it is connected to the
container. The first time, VS Code takes a minute to set itself up inside the container.

### 3.5 Open your folder.

In the new window, choose **File**, then **Open Folder**, type `/home/csf-user`, and click **OK**.

### 3.6 Open a terminal.

Choose **Terminal**, then **New Terminal**. This terminal is inside Space Grade Linux.

## Step 4: Build and check the example program

In the VS Code terminal:

    cd example
    make test
    make analyze
    make sanitize
    make valgrind
    make p10
    make clean

The `example` folder is in your home folder. `csf-run-docker` puts it there, and puts a
fresh copy back if you ever delete it.

`make test` prints `Radiator panel mean: -12.15 C`. `make p10` reports one Power of Ten
finding, `P10_5`, which the deviation comment at the top of `thermal.c` explains.

Your environment is ready.

---

## Every time you work

1. Open Docker Desktop and wait for it to start.
2. In **Containers**, click **Start** beside **csf-sgl-container**.
3. In VS Code, attach to `/csf-sgl-container` (Step 3.4). VS Code usually offers it
   under **File**, then **Open Recent**.
4. Run your programs in the VS Code terminal with `make`.

When you are done, click **Stop** beside **csf-sgl-container** in Docker Desktop, or just
quit Docker Desktop. Your files are kept either way.

You only need the `csf-sgl` folder's commands again when the instructor updates the
environment (below), or when something goes wrong.

## Where your files are

Your files are in the `home` folder inside `csf-sgl` on your own computer. They are not
deleted when the container is.

| Computer | Open the folder in |
|:---|:---|
| Windows | File Explorer: `\\wsl.localhost\Ubuntu\home\<your Linux user name>\csf-sgl\home`, or run `explorer.exe home` in WSL from the `csf-sgl` folder |
| Mac | Finder: run `open home` in Terminal from the `csf-sgl` folder |
| Linux | `csf-sgl/home` |

## When the instructor updates the environment

In the `csf-sgl` folder:

    git pull
    ./csf-build-docker
    ./csf-run-docker --check

`csf-run-docker` replaces the old container by itself. Your files are kept.

## Things that are different from Ubuntu

> **There is no `apt` here.** Ubuntu installs programs from the internet. A flight
> system does not: everything on it is chosen, built and tested before launch. If you
> need a program that is missing, ask your instructor to add it to the image.

> **Whose kernel is this?** A container shares the kernel of the computer it runs on.
> `cat /etc/os-release` says Space Grade Linux, but `uname -r` shows Docker's kernel.

> **Address randomization is off in every terminal.** The GCC 13 sanitizers in this
> Space Grade Linux release crash about half the time on newer kernels unless it is off.
> The container turns it off for every terminal, including VS Code terminals, however
> you start it. Programs started with VS Code's **Run** or **Debug** buttons do not get
> this setting, so run your programs in the terminal with `make`.

## When something goes wrong

| What you see | What to do |
|:---|:---|
| `Docker is not running` | Open Docker Desktop and wait until it says it is running, then try again. |
| `the image csf-sgl:latest is not on this computer` | Run `./csf-build-docker` first. |
| `cannot execute: required file not found` | The program was built on another system, for example copied in from elsewhere. Run `make clean`, then `make` again. |
| VS Code does not list `/csf-sgl-container` | Start it in Docker Desktop: **Containers**, then **Start** beside **csf-sgl-container**. |
| Docker Desktop does not list **csf-sgl-container** | In the `csf-sgl` folder, run `./csf-run-docker --check`. It makes the container again. Your files are kept. |
| Mac with an Apple processor: check 15 or 16 fails | Run `./csf-build-docker` to get the newest image, then `./csf-run-docker --check` again. If it still fails, send the output to your instructor. |
| A sanitizer crashes with `nested bug in the same thread` | Run the program in a terminal, not with VS Code's Run or Debug button. |
| `Wsl/Service/0x80072747` when starting `wsl` | Run `wsl --shutdown` in Command Prompt, quit Docker Desktop, and try again. If it still fails, restart Windows. |
| Mac with an Apple processor: Docker Desktop shows a warning sign, **AMD64** and *Image may have poor performance, or fail, if run via emulation* | Expected. It is Docker's general warning for Intel images on Apple processors. If `./csf-run-docker --check` passes, ignore it. |
| Anything strange inside the container | Run `./csf-run-docker --clean` to make a new container. Your files are kept. |

## The compiler flags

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

---

## Instructor: Building the Image

SGL publishes source code, not a ready-made image, so the instructor builds it once and
students download the result. Students never use the `image-build` folder. It holds only the
build recipes, no passwords or keys. The complete steps, from a new laptop to a published
image, are in [image-build/BUILDING.md](image-build/BUILDING.md). In short:

    cd image-build
    ./csf-build-image rootfs amd64      # several hours
    ./csf-build-image docker amd64      # minutes
    ../csf-run-docker --check           # must say 16 passed, 0 failed
    ./csf-build-image push              # after docker login ghcr.io

Every student, Apple-processor Macs included, uses this one amd64 image. The build
files can also make an arm64 image (`rootfs arm64`, `docker arm64`), but students do not
use it.

The build needs an Intel or AMD computer running Linux or WSL, Docker, at least 12 GB of
memory for Linux, and 150 GB free on a local disk.

### What to edit

| To change | Edit | Then rerun |
|:---|:---|:---|
| Semester version, registry name | `csf-config.sh` | `docker`, `push` |
| Flags, `csf-check`, the example | `docker/course/` | `docker`, `push` |
| `cobra_env.sh` (with `p10check`), `sanitizer_env.sh` | `docker/compat/` | `docker`, `push` |
| Installed programs | `image-build/meta-csf/recipes-csf/images/csf-image.bb` | `rootfs`, `docker`, `push` |
| Space Grade Linux version | `commit:` lines in `image-build/kas/` | `rootfs`, `docker`, `push` |

### Known limits

- **Address randomization** is turned off inside the container, as described above.
  The container must have been created by `csf-run-docker`, which sets this up in the
  home folder; after that, starting it from Docker Desktop keeps it.
- **OpenBLAS** is built without Fortran, using OpenBLAS's C version of LAPACK. It
  includes kernels for Intel, AMD and Apple processors and picks one when a program
  starts. `openblas_get_corename()` shows which.
- **Apple-processor Macs** run the amd64 image through Docker's Rosetta emulation, so
  every student gets the same results, x87 unit included. Programs run several times
  slower than on an Intel or AMD computer. Checks 15 and 16 confirm the emulation gives
  the same answers as real Intel hardware.
- **glibc is built for kernel 5.4** (`OLDEST_KERNEL` in `image-build/kas/csf-amd64.yml`),
  not Yocto's default of 5.15. With 5.15, glibc calls the `faccessat2` system call with
  no fallback. Rosetta does not implement `faccessat2`, so bash's `[ -x ]` reported every
  program as not runnable on Apple-processor Macs. Check 16 tests this.
- **Linux on an ARM processor** (not a Mac) needs Docker's Intel emulation installed
  first: `docker run --privileged --rm tonistiigi/binfmt --install amd64`. Docker Desktop
  on Windows and Mac already includes it.
- **No RISC-V image.** In this SGL release, gcc's sanitizers and valgrind do not support
  RISC-V. SGL itself does.
- **Cobra, Rule 8.** Cobra's check for `#define` outside a header stops with
  `expr: syntax error`, so that part of Rule 8 is not reported.
