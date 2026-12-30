SUMMARY = "OpenBLAS optimized BLAS and LAPACK libraries, built without Fortran"
DESCRIPTION = "Provides cblas.h and libopenblas.so.0 for the course (cblas_dgemm, \
cblas_dgemv). LAPACK is included through OpenBLAS's C translation, so no Fortran \
compiler is needed."
HOMEPAGE = "https://www.openmathlib.org/OpenBLAS/"
LICENSE = "BSD-3-Clause"
LIC_FILES_CHKSUM = "file://LICENSE;md5=5adf4792c949a00013ce25d476a2abc0"

# OpenBLAS 0.3.30 (19 June 2025)
SRC_URI = "git://github.com/OpenMathLib/OpenBLAS.git;protocol=https;nobranch=1"
SRCREV = "993fad6aebbce34a97d3f8c34d6d79d35b64cc48"
S = "${WORKDIR}/git"

COMPATIBLE_HOST = "(x86_64|aarch64).*-linux"

# Built once with kernels for several processors; OpenBLAS picks the right one when
# a program starts, so the same image is fast on every student's computer.
# Apple M-series processors use the NEOVERSEN1 kernels.
CSF_BLAS_TARGET:x86-64 = "CORE2"
CSF_BLAS_LIST:x86-64 = "CORE2 NEHALEM SANDYBRIDGE HASWELL ZEN SKYLAKEX COOPERLAKE"
CSF_BLAS_TARGET:aarch64 = "ARMV8"
CSF_BLAS_LIST:aarch64 = "CORTEXA57 NEOVERSEN1"

# As with Cobra, Yocto's linker flags go in through CC.
EXTRA_OEMAKE = " \
    CC='${CC} ${LDFLAGS}' HOSTCC='${BUILD_CC}' CROSS=1 \
    TARGET=${CSF_BLAS_TARGET} DYNAMIC_ARCH=1 DYNAMIC_LIST='${CSF_BLAS_LIST}' \
    BINARY=64 NOFORTRAN=1 USE_OPENMP=0 USE_THREAD=1 NUM_THREADS=64 \
    NO_SVE=1 NO_SME=1 NO_STATIC=1 \
    PREFIX=${prefix} OPENBLAS_LIBRARY_DIR=${libdir} OPENBLAS_INCLUDE_DIR=${includedir} \
    OPENBLAS_BINARY_DIR=${bindir} OPENBLAS_CMAKE_DIR=${libdir}/cmake/openblas \
    OPENBLAS_PKGCONFIG_DIR=${libdir}/pkgconfig \
"

# OpenBLAS runs its own make -j inside each folder. Yocto's outer -j would build
# "libs" and "netlib" at the same time, and both add to the same libopenblas*.a,
# which corrupts it ("member ... in archive is not an object"). So the outer make
# runs one target at a time.
PARALLEL_MAKE = ""

do_compile() {
    # Start clean so a library left by an interrupted build is never reused.
    oe_runmake clean
    oe_runmake libs
    oe_runmake netlib
    oe_runmake shared
}

do_install() {
    oe_runmake DESTDIR=${D} install
    # OpenBLAS names the real file libopenblasp-r0.3.30.so. Name it libopenblas.so.0,
    # the name the course links with (-l:libopenblas.so.0), so Yocto packages it
    # as a runtime library.
    cd ${D}${libdir}
    real=$(readlink -f libopenblas.so.0)
    rm -f libopenblas.so libopenblas.so.0
    mv "$real" libopenblas.so.0
    ln -s libopenblas.so.0 libopenblas.so
    rm -f libopenblas*-r*.so
    # "make install" creates an empty /usr/bin; OpenBLAS installs no programs.
    rmdir ${D}${bindir}
}
