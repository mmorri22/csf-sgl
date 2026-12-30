# Building and Publishing the Course Image (Instructor)

Students never build anything: they download the finished image. These steps make that
image. They are written for a Windows laptop with WSL and Docker Desktop. On a Linux
computer, skip the WSL steps and run the rest the same way.

Work through the steps in order. Each step says what it should print. If a step prints
something else, stop and fix it before going on.

| Step | What it does | Time |
|:---|:---|:---|
| 0 | Prepare the laptop | 10 minutes, once |
| 1 | Get this package into WSL | 2 minutes |
| 2 | Check the network | 2 minutes |
| 3 | Build Space Grade Linux for Intel and AMD | several hours |
| 4 | Make the Intel and AMD Docker image | minutes |
| 5 | Test it | 2 minutes |
| 6 | Build for Apple-processor Macs | several hours |
| 7 | Publish both for students | 20 minutes |

---

## Step 0: Prepare the laptop (once)

**Docker Desktop** must be installed and running, with WSL integration turned on
(Settings > Resources > WSL integration).

**Memory.** WSL gives Linux half of the laptop's memory unless told otherwise. In `wsl`:

    free -g

If `total` under `Mem` is less than 12, create the file `C:\Users\<you>\.wslconfig`
with about three quarters of your RAM (24GB for a 32 GB laptop):

    [wsl2]
    memory=24GB

Then, in Command Prompt, run `wsl --shutdown` and restart Docker Desktop.

**For the whole build:** disconnect the Notre Dame VPN, keep the laptop plugged in, turn
off sleep, and leave the terminal window open. The VPN blocks the downloads.

---

## Step 1: Get this package into WSL

Everything goes in your Linux home folder, never under `/mnt/c`.

**From GitHub** (once the repository exists):

    cd ~
    git clone https://github.com/mmorri22/csf-sgl.git csf-sgl-docker
    cd csf-sgl-docker

**From the zip file** instead:

    cd ~
    cp /mnt/c/Users/<you>/Downloads/csf-sgl-docker.zip .
    python3 -m zipfile -e csf-sgl-docker.zip .
    cd csf-sgl-docker
    chmod +x csf-build-docker csf-run-docker image-build/csf-build-image docker/course/bin/csf-check

The `chmod` line is required after unzipping, because Python's unzip does not keep the
scripts executable. Without it you get `Permission denied`. Unzipping a newer zip over
this folder updates the scripts and keeps anything already built.

---

## Step 2: Check the network

The build downloads several thousand files, many over plain `http`. Run this from WSL:

    docker run --rm --entrypoint curl ghcr.io/siemens/kas/kas:5.5 -4 -sS -m 15 -o /dev/null -w "%{http_code}\n" http://downloads.yoctoproject.org/releases/uninative/5.1/x86_64-nativesdk-libc-5.1.tar.xz

It must print `200`. If it prints `000` or times out, disconnect the VPN and try again.

---

## Step 3: Build Space Grade Linux for Intel and AMD

    cd ~/csf-sgl-docker/image-build
    ./csf-build-image rootfs amd64

**Expect:** a line like `Memory: 15 GB. Running 3 tasks at a time`, then several hours of
progress, then

    Done: /home/<you>/csf-sgl-docker/docker/rootfs-amd64.tar.gz

The warning `Host distribution "debian-13" has not been validated` is normal.

If the build stops partway, run the same command again. It continues where it stopped.

---

## Step 4: Make the Intel and AMD Docker image

    ./csf-build-image docker amd64

**Expect:** `Done. Test it with ../csf-run-docker --check`

---

## Step 5: Test it

    ../csf-run-docker --check
    ../csf-run-docker --x86 --check

**Expect** the last line of each to be:

    15 passed, 0 failed

Then try it the way a student will:

    ../csf-run-docker
    cp -r /opt/csf/example .
    cd example
    make test sanitize valgrind p10 clean
    exit

Do not go on to Step 6 until this passes.

> Run `csf-check` only through `csf-run-docker --check`. Run directly on the laptop, it
> tests the laptop's own Linux and reports failures that do not apply.

---

## Step 6: Build for Apple-processor Macs

This runs on the same Intel laptop. It reuses the downloads from Step 3.

    ./csf-build-image rootfs arm64
    ./csf-build-image docker arm64

**Expect:** `Done: .../docker/rootfs-arm64.tar.gz`, then `Done. This computer cannot run the arm64 image; test it on an arm64 computer.`

This image cannot be tested on an Intel laptop. Before publishing, test it on an
Apple-processor Mac. On the laptop:

    ./csf-build-image save arm64

That writes `csf-sgl-sp27-arm64.tar.gz` in `~/csf-sgl-docker`. Copy it and the
`csf-sgl-docker` folder to the Mac (Docker Desktop installed and running), then in the
Mac's Terminal, inside that folder:

    chmod +x csf-build-docker csf-run-docker
    ./csf-build-docker --file csf-sgl-sp27-arm64.tar.gz
    ./csf-run-docker --check

**Expect:** `15 passed, 0 failed`

---

## Step 7: Publish both for students

### 7a. Put this package on GitHub (first time only)

Create an empty repository named `csf-sgl` on github.com, then in WSL:

    cd ~/csf-sgl-docker
    git init
    git add .
    git commit -m "Space Grade Linux course environment"
    git branch -M main
    git remote add origin https://github.com/mmorri22/csf-sgl.git
    git push -u origin main

When asked for a password, use a GitHub personal access token, not your GitHub
password. The `.gitignore` file keeps the large build files and `home/` out of the
repository.

### 7b. Publish the images

You need a classic personal access token with the `write:packages` scope.

    docker login ghcr.io -u mmorri22
    cd ~/csf-sgl-docker/image-build
    ./csf-build-image push

**Expect:** `Done. Students can now run ./csf-build-docker`

### 7c. Make the images public (first time only)

On github.com, open your profile, then **Packages**, then **csf-sgl**, then
**Package settings**. Under **Change visibility**, choose **Public**. Until you do this,
students cannot download the image.

### 7d. Test as a student

Remove your local copy, then download it the way students will:

    docker rm -f csf-sgl-container csf-sgl-x86-container
    docker rmi csf-sgl:latest csf-sgl:x86
    cd ~/csf-sgl-docker
    ./csf-build-docker
    ./csf-run-docker --check
    ./csf-run-docker --x86 --check

**Expect:** `15 passed, 0 failed` from each

---

## Where things are kept

| Folder | What is in it | Safe to delete? |
|:---|:---|:---|
| `~/csf-sgl-work` | The full build: downloads, finished pieces, build folders | Only if you never want to rebuild quickly. Deleting it means hours next time. |
| `~/csf-sgl-docker/docker/rootfs-*.tar.gz` | A copy of the built system, used by Step 4 | Yes. If missing, rerun Step 3 or 6; it finishes in minutes. |

## Each new semester

1. In `csf-config.sh`, change `csf_version` (for example `sp27` to `fa27`).
2. Run Steps 4 to 7. Steps 3 and 6 are needed only if you changed what is installed or
   the Space Grade Linux version (see "What to edit" in the README).

## When something goes wrong

| What you see | What to do |
|:---|:---|
| `Permission denied` running a script | Run the `chmod` line in Step 1. |
| `rootfs-amd64.tar.gz is missing` | Rerun `./csf-build-image rootfs amd64`. It finishes in minutes. |
| Downloads fail or time out | Disconnect the VPN, then repeat Step 2. |
| `Wsl/Service/0x80072747` when starting `wsl` | Windows ran out of network connections. Run `wsl --shutdown`, quit Docker Desktop, and try again. If that fails, restart Windows. |
| The build stops partway | Run the same command again. |
| AddressSanitizer fails only sometimes | Make sure the container was entered with `csf-run-docker`. Starting the image any other way leaves address randomization on, and the GCC 13 sanitizers then crash about half the time. |
| Windows is low on disk space after deleting `~/csf-sgl-work` | WSL does not give the space back by itself. Shut WSL down and compact its virtual disk (search "compact WSL vhdx"). |
