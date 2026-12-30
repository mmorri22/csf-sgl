SUMMARY = "Space Grade Linux with the Computing in Spaceflight C environment"
LICENSE = "MIT"

inherit core-image extrausers

# There is no apt on Space Grade Linux. A program that is not listed here is
# not in the students' container, so add anything a lab needs to this list.

CSF_BASE = " \
    bash coreutils findutils grep sed gawk diffutils tar gzip bzip2 xz zip unzip \
    file less which tree bc time procps psmisc util-linux shadow tzdata \
    iproute2 iputils-ping \
"

CSF_EDIT = "vim nano dos2unix man-db man-pages"

CSF_NET = "git wget curl ca-certificates openssh-ssh openssh-scp"

CSF_BUILD = "packagegroup-core-buildessential glibc-dev bison flex"

# The -dev packages hold what gcc needs to LINK with -fsanitize
CSF_SANITIZE = "gcc-sanitizers libasan-dev libubsan-dev liblsan-dev libtsan-dev"

# valgrind cannot start without the C library's debug symbols (glibc-dbg)
CSF_ANALYZE = "gdb strace valgrind glibc-dbg cobra"

# BLAS for numerical work: cblas.h and libopenblas.so.0
CSF_MATH = "openblas openblas-dev"

IMAGE_INSTALL = " \
    packagegroup-core-boot \
    ${CSF_BASE} ${CSF_EDIT} ${CSF_NET} ${CSF_BUILD} ${CSF_SANITIZE} ${CSF_ANALYZE} ${CSF_MATH} \
    ${CORE_IMAGE_EXTRA_INSTALL} \
"

IMAGE_LINGUAS = "en-us"

# The account students use inside the container
EXTRA_USERS_PARAMS = "useradd -m -u 1000 -s /bin/bash csf-user;"

# Room to work when the image is booted in QEMU instead of Docker (in KB)
IMAGE_ROOTFS_EXTRA_SPACE:append = " + 1048576"
